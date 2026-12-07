#include <linux/module.h>
#include <linux/fs.h>
#include <linux/kernel.h>
#include <linux/device.h>
#include <linux/cdev.h>
#include <linux/err.h>
#include <linux/slab.h>
#include <linux/uaccess.h>
#include "ioctl.h"

#define CLASS_NAME "motor"
#define DEVICE_NAME "motor0"
#define DEFAULT_SPEED 50
static struct device_data {
    dev_t device_number;
    struct class *class;
    struct device *device;
    struct cdev cdev;
} motor;

struct session {
    struct device_data *owner;
    int speed;
};

static int motor_open(struct inode *inode, struct file *file) {
    struct session *s;
    struct device_data *d = container_of(inode->i_cdev, struct device_data, cdev);
    s = kzalloc(sizeof(*s), GFP_KERNEL);
    if(!s) {
        return -ENOMEM;
    }
    s->owner = d;
    s->speed = DEFAULT_SPEED;
    file->private_data = s;
    return 0;
}

static int motor_release(struct inode *inode, struct file *file) {
    kfree(file->private_data);
    file->private_data = NULL;
    return 0;
}

static long int motor_ioctl(struct file *file, unsigned int cmd, long unsigned arg) {
    struct session *s = file->private_data;
    int ret = 0;
    switch(cmd) {
        case MOTOR_GET_SPEED:
            ret = copy_to_user((void*)arg, &s->speed, sizeof(int));
            break;
        case MOTOR_SET_SPEED:
            ret = copy_from_user(&s->speed, (void*)arg, sizeof(int));
            break;
        case MOTOR_RESET_SPEED:
            s->speed = DEFAULT_SPEED;
            break;
        default:
            return -EINVAL;
    }
    if(ret) return -EFAULT;
    return 0;
}

struct file_operations f_ops = {
    .owner = THIS_MODULE,
    .open = motor_open,
    .release = motor_release,
    .unlocked_ioctl = motor_ioctl
};


static int __init motor_init(void) {
    int ret;
    ret = alloc_chrdev_region(&motor.device_number, 0, 1, DEVICE_NAME);
    if(ret < 0) return ret;
    cdev_init(&motor.cdev, &f_ops);
    ret = cdev_add(&motor.cdev, motor.device_number, 1);
    if(ret < 0) {
        goto destroy_device_number;
    }
    motor.class = class_create(CLASS_NAME);
    if(IS_ERR(motor.class)) {
        ret = PTR_ERR(motor.class);
        goto destroy_cdev;
    }
    motor.device = device_create(motor.class, NULL, motor.device_number, NULL, DEVICE_NAME);
    if(IS_ERR(motor.device)) {
        ret = PTR_ERR(motor.device);
        goto destroy_class;
    }
    pr_info("motor0: device created, MAJOR = %d, MINOR = %d\n", MAJOR(motor.device_number), MINOR(motor.device_number));
    return 0;
destroy_class:
    class_destroy(motor.class);
destroy_cdev:
    cdev_del(&motor.cdev);
destroy_device_number:
    unregister_chrdev_region(motor.device_number, 1);
    return ret;
}

static void __exit motor_exit(void) {
    device_destroy(motor.class, motor.device_number);
    class_destroy(motor.class);
    cdev_del(&motor.cdev);
    unregister_chrdev_region(motor.device_number, 1);
    pr_info("motor0: exit\n");

}

module_init(motor_init);
module_exit(motor_exit);
MODULE_LICENSE("GPL");
