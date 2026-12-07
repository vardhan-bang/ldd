#include <linux/module.h>
#include <linux/init.h>
#include <linux/moduleparam.h>
#include <linux/kernel.h>
#include <linux/errno.h>

static int marks[5];
static int count;
static int passing = 40;

static int __init q2_init(void) {
	if(count <= 0) {
		pr_err("q2: enter atleast 1 marks\n");
		return 0;
	}
	pr_info("q2: module init\n");
	pr_info("q2: number of marks = %d\n", count);
	pr_info("q2: passing marks = %d\n", passing);
	pr_info("q2: recieved marks:\n");
	int valid = 1;
	int passed = 0;
	int min = marks[0];
	int max = marks[0];
	int total = 0;
	for(int i = 0; i < count; i++) {
		pr_info("q2: %d\n", marks[i]);
		if(!(marks[i] >= 0 && marks[i] <= 100)) valid = 0;
		if(marks[i] >= passing) passed++;
		if(min > marks[i]) min = marks[i];
		if(max < marks[i]) max = marks[i];
		total += marks[i];
	}
	if(!valid) {
		pr_err("q2: invalid marks. should be between 0 and 100\n");
		return -EINVAL;
	}
	int scaled_total = total*100;
	int avg_whole = total/count;
	int avg_fraction = (scaled_total/count)%100;
	pr_info("q2: number of passing students = %d\n", passed);	
	pr_info("q2: total Marks = %d\n", total);	
	pr_info("q2: max marks = %d\n", max);	
	pr_info("q2: min marks = %d\n", min);	
	pr_info("q2: avg marks = %d.%d\n", avg_whole, avg_fraction);
	return 0;
}

static void __exit q2_exit(void) {
	pr_info("q2: module exit\n");
}

module_param_array(marks, int, &count, 0444);
module_param(passing, int, 0444);
module_init(q2_init);
module_exit(q2_exit);
MODULE_LICENSE("GPL");
MODULE_DESCRIPTION("module that accepts string parameter");
MODULE_AUTHOR("Vardhan and Shreyas");
