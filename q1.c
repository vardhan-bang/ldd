#include <linux/module.h>
#include <linux/init.h>
#include <linux/moduleparam.h>
#include <linux/kernel.h>
#include <linux/errno.h>

static char str[100] = "World";

static int __init q1_init(void) {
	pr_info("q1: module init\n");
	pr_info("q1: Hello %s\n", str);
	return 0;
}

static void __exit q1_exit(void) {
	pr_info("q1: module exit\n");
}

module_param_string(name, str, sizeof(str), 0444);
module_init(q1_init);
module_exit(q1_exit);
MODULE_LICENSE("GPL");
MODULE_DESCRIPTION("module that accepts string parameter");
MODULE_AUTHOR("Vardhan and Shreyas");
