#include <algorithm>
#include <arpa/inet.h>
#include <fcntl.h>
#include <poll.h>
#include <sys/socket.h>
#include <termios.h>
#include <unistd.h>

#include <atomic>
#include <cerrno>
#include <chrono>
#include <iomanip>
#include <limits>
#include <map>
#include <sstream>
#include <stdexcept>
#include <string>
#include <system_error>
#include <thread>
#include <vector>

#include "rclcpp/rclcpp.hpp"
#include "rclcpp_components/register_node_macro.hpp"
#include "sensor_msgs/msg/laser_scan.hpp"

namespace sensor
{
namespace
{
using Clock = std::chrono::steady_clock;
using namespace std::chrono_literals;

[[noreturn]] void io_error(const char * operation)
{
  throw std::system_error(errno, std::generic_category(), operation);
}

class ScipConnection
{
public:
  ScipConnection() = default;
  ScipConnection(const ScipConnection &) = delete;
  ScipConnection & operator=(const ScipConnection &) = delete;

  ~ScipConnection()
  {
    if (fd_ >= 0) {
      close(fd_);
    }
  }

  void open_serial(const std::string & path, speed_t baud)
  {
    fd_ = open(path.c_str(), O_RDWR | O_NOCTTY | O_NONBLOCK | O_CLOEXEC);
    if (fd_ < 0) {
      io_error("open LiDAR serial port");
    }
    termios settings{};
    if (tcgetattr(fd_, &settings) < 0) {
      io_error("read LiDAR serial settings");
    }
    cfmakeraw(&settings);
    settings.c_cflag |= CLOCAL | CREAD;
    settings.c_cflag &= ~CRTSCTS;
    if (cfsetspeed(&settings, baud) < 0 || tcsetattr(fd_, TCSANOW, &settings) < 0 ||
      tcflush(fd_, TCIOFLUSH) < 0)
    {
      io_error("configure LiDAR serial port");
    }
  }

  void open_tcp(const std::string & host, int port)
  {
    sockaddr_in peer{};
    peer.sin_family = AF_INET;
    peer.sin_port = htons(port);
    if (inet_pton(AF_INET, host.c_str(), &peer.sin_addr) != 1) {
      throw std::invalid_argument("host must be a numeric IPv4 address");
    }
    tcp_ = true;
    fd_ = socket(AF_INET, SOCK_STREAM | SOCK_NONBLOCK | SOCK_CLOEXEC, 0);
    if (fd_ < 0) {
      io_error("create LiDAR socket");
    }
    if (connect(fd_, reinterpret_cast<sockaddr *>(&peer), sizeof(peer)) == 0) {
      return;
    }
    if (errno != EINPROGRESS) {
      io_error("connect to LiDAR");
    }
    wait(POLLOUT, Clock::now() + 1s);
    int error = 0;
    socklen_t size = sizeof(error);
    if (getsockopt(fd_, SOL_SOCKET, SO_ERROR, &error, &size) < 0) {
      io_error("read LiDAR socket status");
    }
    if (error != 0) {
      throw std::system_error(error, std::generic_category(), "connect to LiDAR");
    }
  }

  std::vector<std::string> command(const std::string & command)
  {
    const auto deadline = Clock::now() + 1s;
    const auto request = command + '\n';
    std::size_t sent = 0;
    while (sent < request.size()) {
      wait(POLLOUT, deadline);
      const auto * data = request.data() + sent;
      const auto size = request.size() - sent;
      const auto n = tcp_ ? send(fd_, data, size, MSG_NOSIGNAL) : write(fd_, data, size);
      if (n < 0) {
        if (errno == EINTR || errno == EAGAIN) {
          continue;
        }
        io_error("send LiDAR command");
      }
      sent += static_cast<std::size_t>(n);
    }

    // A previous session may have left streamed frames in the input.
    while (line(deadline) != command) {}
    const auto status = checked_line(deadline);
    std::vector<std::string> result;
    for (auto data = checked_line(deadline); !data.empty(); data = checked_line(deadline)) {
      if (result.size() >= 512) {
        throw std::runtime_error("SCIP response is too long");
      }
      result.push_back(std::move(data));
    }
    if (status != "00") {
      throw std::runtime_error(command + " returned SCIP status " + status);
    }
    return result;
  }

private:
  void wait(short events, Clock::time_point deadline)
  {
    const auto remaining = std::chrono::ceil<std::chrono::milliseconds>(deadline - Clock::now());
    if (remaining <= 0ms) {
      throw std::runtime_error("SCIP communication timeout");
    }
    pollfd descriptor{fd_, events, 0};
    const int ready = poll(&descriptor, 1, static_cast<int>(remaining.count()));
    if (ready < 0 && errno == EINTR) {
      return;
    }
    if (ready < 0) {
      io_error("poll LiDAR");
    }
    if (ready == 0) {
      throw std::runtime_error("SCIP communication timeout");
    }
    if (!(descriptor.revents & events)) {
      throw std::runtime_error("LiDAR disconnected");
    }
  }

  std::string line(Clock::time_point deadline)
  {
    while (true) {
      if (Clock::now() >= deadline) {
        throw std::runtime_error("SCIP response timeout");
      }
      const auto end = pending_.find('\n');
      if (end != std::string::npos) {
        auto value = pending_.substr(0, end);
        pending_.erase(0, end + 1);
        return value;
      }
      if (pending_.size() > 1024) {
        throw std::runtime_error("SCIP response line is too long");
      }
      wait(POLLIN, deadline);
      char bytes[1024];
      const auto n = read(fd_, bytes, sizeof(bytes));
      if (n < 0 && (errno == EINTR || errno == EAGAIN)) {
        continue;
      }
      if (n < 0) {
        io_error("read LiDAR response");
      }
      if (n == 0) {
        throw std::runtime_error("LiDAR disconnected");
      }
      pending_.append(bytes, static_cast<std::size_t>(n));
    }
  }

  std::string checked_line(Clock::time_point deadline)
  {
    auto data = line(deadline);
    if (!data.empty()) {
      const char checksum = data.back();
      data.pop_back();
      unsigned int sum = 0;
      for (unsigned char byte : data) {
        sum += byte;
      }
      if (data.empty() || checksum != static_cast<char>((sum & 0x3f) + 0x30)) {
        throw std::runtime_error("invalid SCIP checksum");
      }
    }
    return data;
  }

  int fd_{-1};
  bool tcp_{false};
  std::string pending_;
};

int decode(const char * data, std::size_t size)
{
  int value = 0;
  for (std::size_t i = 0; i < size; ++i) {
    if (data[i] < 0x30 || data[i] > 0x6f) {
      throw std::runtime_error("invalid SCIP encoded value");
    }
    value = (value << 6) | (data[i] - 0x30);
  }
  return value;
}

speed_t serial_speed(int baud)
{
  switch (baud) {
    case 19200: return B19200;
    case 38400: return B38400;
    case 57600: return B57600;
    case 115200: return B115200;
    case 230400: return B230400;
    case 460800: return B460800;
    case 500000: return B500000;
    case 1000000: return B1000000;
    default: throw std::invalid_argument("unsupported LiDAR serial baud rate");
  }
}
}  // namespace

class HokuyoScan final : public rclcpp::Node
{
public:
  explicit HokuyoScan(const rclcpp::NodeOptions & options)
  : Node("hokuyo_scan", options),
    device_(declare_parameter<std::string>("device", "/dev/ttyACM0")),
    host_(declare_parameter<std::string>("host", "")),
    port_(declare_parameter("port", 10940)),
    baud_(serial_speed(declare_parameter("baud", 115200))),
    frame_(declare_parameter<std::string>("frame_id", "lidar_link"))
  {
    if (port_ < 1 || port_ > 65535 || frame_.empty() || (host_.empty() && device_.empty())) {
      throw std::invalid_argument("invalid Hokuyo connection parameters");
    }
    if (!host_.empty()) {
      in_addr address{};
      if (inet_pton(AF_INET, host_.c_str(), &address) != 1) {
        throw std::invalid_argument("LiDAR host must be a numeric IPv4 address");
      }
    }
    scan_ = create_publisher<sensor_msgs::msg::LaserScan>("scan", rclcpp::SensorDataQoS());
    worker_ = std::thread([this]() {run();});
  }

  ~HokuyoScan() override
  {
    stop_ = true;
    worker_.join();
  }

private:
  void run()
  {
    while (!stop_) {
      try {
        ScipConnection connection;
        if (host_.empty()) {
          connection.open_serial(device_, baud_);
        } else {
          connection.open_tcp(host_, port_);
        }
        connection.command("QT");
        acquire(connection);
        connection.command("QT");
      } catch (const std::exception & error) {
        if (!stop_) {
          RCLCPP_WARN(get_logger(), "Hokuyo: %s. Reconnecting.", error.what());
          for (int i = 0; i < 10 && !stop_; ++i) {
            std::this_thread::sleep_for(100ms);
          }
        }
      }
    }
  }

  void acquire(ScipConnection & connection)
  {
    std::map<std::string, int> parameters;
    for (const auto & field : connection.command("PP")) {
      const auto key = field.substr(0, 4);
      if (field.size() > 5 && field[4] == ':' && key != "MODL") {
        // SCIP permits additional device-specific fields.
        if (key == "AMIN" || key == "AMAX" || key == "AFRT" || key == "ARES" ||
          key == "DMIN" || key == "DMAX" || key == "SCAN")
        {
          parameters[key] = std::stoi(field.substr(5));
        }
      }
    }
    const int first = parameters.at("AMIN");
    const int last = parameters.at("AMAX");
    const int front = parameters.at("AFRT");
    const int steps = parameters.at("ARES");
    const int rpm = parameters.at("SCAN");
    const int min_mm = parameters.at("DMIN");
    const int max_mm = parameters.at("DMAX");
    if (first < 0 || last < first || last > 9999 || steps <= last ||
      front < 0 || front >= steps || rpm <= 0 || min_mm <= 0 || max_mm <= min_mm)
    {
      throw std::runtime_error("invalid SCIP scan geometry");
    }

    sensor_msgs::msg::LaserScan scan;
    scan.header.frame_id = frame_;
    scan.angle_increment = 6.283185307179586 / steps;
    scan.angle_min = (first - front) * scan.angle_increment;
    scan.angle_max = (last - front) * scan.angle_increment;
    scan.scan_time = 60.0 / rpm;
    scan.time_increment = scan.scan_time / steps;
    scan.range_min = min_mm / 1000.0;
    scan.range_max = max_mm / 1000.0;
    scan.ranges.resize(last - first + 1);

    std::ostringstream command;
    command << "GD" << std::setfill('0') << std::setw(4) << first << std::setw(4) << last << "01";
    const auto request = command.str();
    connection.command("BM");

    int previous_stamp = -1;
    const auto period = std::chrono::duration_cast<Clock::duration>(
      std::chrono::duration<double>(scan.scan_time));
    auto next = Clock::now();
    while (!stop_) {
      const auto request_time = now();
      const auto response = connection.command(request);
      if (response.empty() || response.front().size() != 4) {
        throw std::runtime_error("missing SCIP scan timestamp");
      }
      const int sensor_stamp = decode(response.front().data(), 4);
      if (previous_stamp != sensor_stamp) {
        std::string samples;
        for (std::size_t i = 1; i < response.size(); ++i) {
          samples += response[i];
        }
        if (samples.size() != 3 * scan.ranges.size()) {
          throw std::runtime_error("incorrect SCIP scan sample count");
        }
        for (std::size_t i = 0; i < scan.ranges.size(); ++i) {
          const int mm = decode(samples.data() + 3 * i, 3);
          scan.ranges[i] = mm >= min_mm && mm <= max_mm ?
            mm / 1000.0f : std::numeric_limits<float>::quiet_NaN();
        }
        // GD returns a completed scan. Use host request time and one sweep duration
        // to approximate the first ray in the ROS clock domain.
        const auto sweep = rclcpp::Duration::from_seconds(scan.scan_time);
        scan.header.stamp = request_time.nanoseconds() >= sweep.nanoseconds() ?
          request_time - sweep : request_time;
        scan_->publish(scan);
        previous_stamp = sensor_stamp;
      }
      next = std::max(next + period, Clock::now());
      while (!stop_ && Clock::now() < next) {
        std::this_thread::sleep_until(std::min(next, Clock::now() + 100ms));
      }
    }
  }

  const std::string device_;
  const std::string host_;
  const int port_;
  const speed_t baud_;
  const std::string frame_;
  rclcpp::Publisher<sensor_msgs::msg::LaserScan>::SharedPtr scan_;
  std::atomic<bool> stop_{false};
  std::thread worker_;
};
}  // namespace sensor

RCLCPP_COMPONENTS_REGISTER_NODE(sensor::HokuyoScan)
