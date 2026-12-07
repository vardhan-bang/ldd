#include <fcntl.h>
#include <stdio.h>
#include <unistd.h>
#include <sys/ioctl.h>
#include "ioctl.h"

#define PATH "/dev/motor0"

int main() {
    int fd = open(PATH, O_RDWR);
    if(fd < 0) {
        printf("open failed\n");
        return 1;
    }
    int l;
    int x = 20;
    
    ioctl(fd, MOTOR_GET_SPEED, &l);
    printf("motor default speed = %d\n", l);
    
    ioctl(fd, MOTOR_SET_SPEED, &x);
    ioctl(fd, MOTOR_GET_SPEED, &l);
    printf("motor speed = %d\n", l);
    
    x = 100;
    ioctl(fd, MOTOR_SET_SPEED, &x);
    ioctl(fd, MOTOR_GET_SPEED, &l);
    printf("motor speed = %d\n", l);

    ioctl(fd, MOTOR_RESET_SPEED);
    ioctl(fd, MOTOR_GET_SPEED, &l);
    printf("motor speed = %d\n", l);

    close(fd);
}
