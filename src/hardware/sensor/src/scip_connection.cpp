#include "scip_connection.hpp"

#include <arpa/inet.h>
#include <fcntl.h>
#include <poll.h>
#include <sys/socket.h>
#include <termios.h>
#include <unistd.h>

#include <cerrno>
#include <stdexcept>
#include <system_error>
#include <utility>

namespace sensor
{
namespace
{
using namespace std::chrono_literals;

[[noreturn]] void io_error(const char * operation)
{
  throw std::system_error(errno, std::generic_category(), operation);
}
}  // namespace

ScipConnection::~ScipConnection()
{
  if (fd_ >= 0) {
    close(fd_);
  }
}

void ScipConnection::open_serial(const std::string & path, speed_t baud)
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

void ScipConnection::open_tcp(const std::string & host, int port)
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

std::vector<std::string> ScipConnection::command(const std::string & command)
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

void ScipConnection::wait(short events, Clock::time_point deadline)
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

std::string ScipConnection::line(Clock::time_point deadline)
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

std::string ScipConnection::checked_line(Clock::time_point deadline)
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
}  // namespace sensor
