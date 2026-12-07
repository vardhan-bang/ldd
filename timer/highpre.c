#include<linux/init.h>
#include<linux/module.h>
#include<linux/kernel.h>
#include<linux/hrtimer.h>
#include<linux/ktime.h>

struct my_device
{
	int device_id;
	int count;
	struct hrtimer hrt;
	ktime_t interval;
}dev;



static enum hrtimer_restart timer_callback(struct hrtimer *mytimer)

{
	struct my_device *dev;
	dev=container_of(mytimer,struct my_device,hrt);
	dev->count++;
	pr_info("Device :%d Count :%d\n",dev->my_device,dev->count);

	hrtimer_forward_now(mytimer,dev->interval);
	return HRTIMER_RESTART;
}
static int __init my_init(void)
{
	dev.my_device=1;
	dev.count=0;
	dev.interval=ktime_set(1,0);
	hrtimer_setup(&dev.hrt,timer_callback,CLOCK_MONOTONIC,HRTIMER_MODE_REL);
        hrtimer_start(&dev.hrt,dev.interval,HRTIMER_MODE_REL);

	return 0;
}

static void __exit my_exit(void)
{
  hrtimer_cancel(&dev.hrt);

}

module_init(my_init);
module_exit(my_exit);

MODULE_LICENSE("GPL");




