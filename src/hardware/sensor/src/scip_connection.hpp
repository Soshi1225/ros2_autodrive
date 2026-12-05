#ifndef SENSOR__SCIP_CONNECTION_HPP_
#define SENSOR__SCIP_CONNECTION_HPP_

#include <termios.h>

#include <chrono>
#include <string>
#include <vector>

namespace sensor
{
class ScipConnection
{
public:
  ScipConnection() = default;
  ScipConnection(const ScipConnection &) = delete;
  ScipConnection & operator=(const ScipConnection &) = delete;

  ~ScipConnection();

  void open_serial(const std::string & path, speed_t baud);

  void open_tcp(const std::string & host, int port);

  std::vector<std::string> command(const std::string & command);

private:
  using Clock = std::chrono::steady_clock;

  void wait(short events, Clock::time_point deadline);

  std::string line(Clock::time_point deadline);

  std::string checked_line(Clock::time_point deadline);

  int fd_{-1};
  bool tcp_{false};
  std::string pending_;
};

}  // namespace sensor

#endif  // SENSOR__SCIP_CONNECTION_HPP_
