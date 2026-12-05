# Classic CAN arbitration identifier (11-bit standard or 29-bit extended).
uint32 id
bool is_extended
bool is_rtr
# Payload length for a data frame, requested length for a remote frame.
uint8 dlc
# Only the first dlc bytes are used. Remote frames carry no payload.
uint8[8] data
