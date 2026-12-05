#ifndef ROBOT_HARDWARE__DEVICE_CAN_HPP_
#define ROBOT_HARDWARE__DEVICE_CAN_HPP_

#include <cstdint>
#include <cstring>

#include "interfaces/msg/can_frame.hpp"

namespace robot_hardware
{
inline bool standard_data(const interfaces::msg::CanFrame & frame, uint8_t length)
{
  return !frame.is_extended && !frame.is_rtr && frame.id <= 0x7ff &&
         frame.dlc >= length && frame.dlc <= frame.data.size();
}

template<typename T, bool BigEndian>
T decode(const uint8_t * bytes)
{
  static_assert(sizeof(T) == 2 || sizeof(T) == 4);
  uint32_t bits = 0;
  for (unsigned int i = 0; i < sizeof(T); ++i) {
    const auto index = BigEndian ? i : sizeof(T) - 1 - i;
    bits = (bits << 8) | bytes[index];
  }
  T value;
  if constexpr (sizeof(T) == 2) {
    const auto word = static_cast<uint16_t>(bits);
    std::memcpy(&value, &word, sizeof(value));
  } else {
    std::memcpy(&value, &bits, sizeof(value));
  }
  return value;
}

inline void encode_be16(int16_t value, uint8_t * bytes)
{
  const auto bits = static_cast<uint16_t>(value);
  bytes[0] = static_cast<uint8_t>(bits >> 8);
  bytes[1] = static_cast<uint8_t>(bits);
}
}  // namespace robot_hardware

#endif  // ROBOT_HARDWARE__DEVICE_CAN_HPP_
