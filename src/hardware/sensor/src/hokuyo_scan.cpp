#include <algorithm>
#include <arpa/inet.h>

#include <atomic>
#include <chrono>
#include <iomanip>
#include <limits>
#include <map>
#include <sstream>
#include <stdexcept>
#include <string>
#include <thread>
#include <vector>

#include "rclcpp/rclcpp.hpp"
#include "rclcpp_components/register_node_macro.hpp"
#include "sensor_msgs/msg/laser_scan.hpp"

#include "scip_connection.hpp"

namespace sensor
{
namespace
{
using Clock = std::chrono::steady_clock;
using namespace std::chrono_literals;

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
struct ScanGeometry
{
  int first_step;
  int last_step;
  int forward_step;
  int steps_per_turn;
  int rpm;
  int min_mm;
  int max_mm;

  std::string request() const
  {
    std::ostringstream command;
    command << "GD" << std::setfill('0') << std::setw(4) << first_step <<
      std::setw(4) << last_step << "01";
    return command.str();
  }
};

ScanGeometry read_scan_geometry(ScipConnection & connection)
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
  return {first, last, front, steps, rpm, min_mm, max_mm};
}

void decode_ranges(
  const std::vector<std::string> & response, const ScanGeometry & limits,
  std::vector<float> & ranges)
{
  std::string samples;
  for (std::size_t i = 1; i < response.size(); ++i) {
    samples += response[i];
  }
  if (samples.size() != 3 * ranges.size()) {
    throw std::runtime_error("incorrect SCIP scan sample count");
  }
  for (std::size_t i = 0; i < ranges.size(); ++i) {
    const int mm = decode(samples.data() + 3 * i, 3);
    ranges[i] = mm >= limits.min_mm && mm <= limits.max_mm ?
      mm / 1000.0f : std::numeric_limits<float>::quiet_NaN();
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
    const auto limits = read_scan_geometry(connection);

    sensor_msgs::msg::LaserScan scan;
    scan.header.frame_id = frame_;
    scan.angle_increment = 6.283185307179586 / limits.steps_per_turn;
    scan.angle_min = (limits.first_step - limits.forward_step) * scan.angle_increment;
    scan.angle_max = (limits.last_step - limits.forward_step) * scan.angle_increment;
    scan.scan_time = 60.0 / limits.rpm;
    scan.time_increment = scan.scan_time / limits.steps_per_turn;
    scan.range_min = limits.min_mm / 1000.0;
    scan.range_max = limits.max_mm / 1000.0;
    scan.ranges.resize(limits.last_step - limits.first_step + 1);

    const auto request = limits.request();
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
        decode_ranges(response, limits, scan.ranges);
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
