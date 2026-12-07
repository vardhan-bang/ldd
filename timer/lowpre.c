#include <linux/init.h>
#include <linux/module.h>
#include <linux/jiffies.h>
#include <linux/timer.h>
#include <linux/kernel.h>

struct my_device {
	int device_id;
	int count;
	struct timer_list device_timer;
};

static struct my_device dev = {
	.device_id = 1,
	.count = 0,
};

static void timer_callback(struct timer_list *t)
{
	struct my_device *mydev = container_of(t, struct my_device, device_timer);

	mydev->count++;
	pr_info("device_id=%d, count=%d (jiffies=%lu)\n",
		mydev->device_id, mydev->count, jiffies);

	mod_timer(&mydev->device_timer, jiffies + msecs_to_jiffies(1000));
}

static int __init my_init(void)
{
	dev.count = 0;
	timer_setup(&dev.device_timer, timer_callback, 0);
	mod_timer(&dev.device_timer, jiffies + msecs_to_jiffies(1000));
	pr_info("timer module loaded (device_id=%d)\n", dev.device_id);
	return 0;
}

static void __exit my_exit(void)
{
	timer_delete_sync(&dev.device_timer);
	pr_info("timer module unloaded at count=%d\n", dev.count);
}

module_init(my_init);
module_exit(my_exit);
MODULE_LICENSE("GPL");
