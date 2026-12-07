#include <linux/module.h>
#include <linux/kernel.h>
#include <linux/init.h>
#include <linux/workqueue.h>
#include <linux/delay.h>
#include <linux/sched.h>
#include <linux/smp.h>

static struct work_struct my_work;

static void work_handler(struct work_struct *work) {
    pr_info("work handler started\n");
    pr_info("Current_PID %d, Name %s, CPU %d\n", current->pid, current->comm, raw_smp_processor_id());
    msleep(3000);
    pr_info("Current_PID %d, Name %s, CPU %d\n", current->pid, current->comm, raw_smp_processor_id());
    pr_info("Work handler completed\n");
}

static int __init my_init(void) {
    pr_info("Initialization process has started\n");
    pr_info("Current_PID %d, Name %s, CPU %d\n", current->pid, current->comm, raw_smp_processor_id());
    INIT_WORK(&my_work, work_handler);
    //schedule_work(&my_work);
    schedule_work_on(2, &my_work);
    msleep(1);
    pr_info("Initialization has ended\n");
    return 0;
}

static void __exit my_exit(void) {
    pr_info("Exit process initiated\n");
    cancel_work_sync(&my_work);
    pr_info("Exit process complete\n");
}

module_init(my_init);
module_exit(my_exit);
MODULE_LICENSE("GPL");
