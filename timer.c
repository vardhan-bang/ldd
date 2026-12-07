#include <linux/module.h>
#include <linux/init.h>
#include <linux/jiffies.h>
#include <linux/timer.h>
#include <linux/container_of.h>

struct demo_device {
    int count;
    struct timer_list my_timer;
} my_device;

static void timer_callback(struct timer_list *tim) {
    struct demo_device *dev = container_of(tim, struct demo_device, my_timer);
    dev->count++;
    pr_info("device: %d seconds have passed\n", dev->count);
    mod_timer(tim, jiffies + msecs_to_jiffies(1000));
}

static int __init my_init(void) {
    my_device.count = 0;
    timer_setup(&my_device.my_timer, timer_callback, 0);
    mod_timer(&my_device.my_timer, jiffies + msecs_to_jiffies(1000));
    return 0;
}

static void __exit my_exit(void) {
    del_timer_sync(&my_device.my_timer);
}

module_init(my_init);
module_exit(my_exit);
MODULE_LICENSE("GPL");
