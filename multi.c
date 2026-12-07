#include <linux/module.h>
#include <linux/init.h>
#include <linux/kernel.h>
#include <linux/fs.h>
#include <linux/kdev_t.h>

#define DEVICE_COUNT 4
#define BASE_MINOR 5
#define DEVICE_NAME "multi"

static dev_t first_device;

static int __init my_init(void) {
	int ret = alloc_chrdev_region(&first_device, BASE_MINOR, DEVICE_COUNT, DEVICE_NAME);
	if(ret < 0) return ret;
	int i;
	for(i = 0; i < DEVICE_COUNT; i++) {
		pr_info("multi: Device created, Major = %u, Minor = %u\n", MAJOR(first_device), MINOR(first_device)+i);
	}
	return 0;
}

static void __exit my_exit(void) {
	unregister_chrdev_region(first_device, DEVICE_COUNT);
	pr_info("multi: all devices released\n");
}

module_init(my_init);
module_exit(my_exit);
MODULE_LICENSE("GPL");
