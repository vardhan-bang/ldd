#ifndef _IOCTL_H
#define _IOCTL_H


#define MOTOR_GET_SPEED _IOR('M', 1, int)
#define MOTOR_SET_SPEED _IOW('M', 2, int)
#define MOTOR_RESET_SPEED _IO('M', 3)

#endif
