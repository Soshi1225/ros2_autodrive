uint8 RPM_PID=0
uint8 POSITION_PID=1
uint8 RESET_POSITION=2
uint8 MOTOR_TYPE=3
uint8 motor_id
uint8 operation
# Signed fixed-point gains (gain multiplied by 1000).
int16 kp
int16 ki
int16 kd
# 0 for M2006, 1 for M3508.
uint8 motor_type
