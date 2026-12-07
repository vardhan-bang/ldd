#include<linux/module.h>
#include<linux/kernel.h>
#include<linux/jiffies.h>
#include<linux/timer.h>
#include<linux/init.h>
struct demo_device{
	int count;
	struct timer_list my_timer;
};
struct demo_device my_dev;
static void timer_callback(struct timer_list *tim){
	struct demo_device *dev=cointaner_of(tim,struct demo_device,my_timer);
	dev->count++;
	pr_info("device: %d seconds have passed\n",dev->count);
	mod_timer(tim,jiffies+msecs_to_jiffies(1000));
}
static int __init my_int
