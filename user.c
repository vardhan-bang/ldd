#include <stdio.h>
#include <fcntl.h>
#include <unistd.h>
#include <string.h>
#include <sys/ioctl.h>
#include "ioctl.h"

int main() {
    int ret;
    char read_buf[64];
    char *write_buf = "hello from user\n";
    
    int fd = open("/dev/beginner", O_RDWR);

    lseek(fd,0,SEEK_SET);
    ret = read(fd, read_buf, sizeof(read_buf));
    if(ret <= 0) {
        printf("\nno bytes read\n");
        return 0;
    }
    printf("\n%d bytes read\n", ret);
    printf("%s", read_buf);
    memset(read_buf, 0, sizeof(read_buf));
  
    ret = write(fd, write_buf, strlen(write_buf));
    if(ret <= 0) {
        printf("\nno bytes written\n");
        return 0;
    }
    printf("\n%d bytes write\n", ret);
    lseek(fd,-ret,SEEK_CUR);

    ret = read(fd, read_buf, sizeof(read_buf));
    if(ret <= 0) {
        printf("\nno bytes read\n");
        return 0;
    }
    printf("\n%d bytes read\n", ret);
    printf("%s", read_buf);
    memset(read_buf, 0, sizeof(read_buf));
    
    lseek(fd,0,SEEK_SET);
    ret = read(fd, read_buf, sizeof(read_buf));
    if(ret <= 0) {
        printf("\nno bytes read\n");
        return 0;
    }
    printf("\n%d bytes read\n", ret);
    printf("%s", read_buf);
    memset(read_buf, 0, sizeof(read_buf));
    
    unsigned int length;
    ioctl(fd, BEGINNER_GET_LENGTH, &length);
    printf("length = %u\n", length);

    close(fd);
    return 0;
}
