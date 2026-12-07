#include <linux/module.h>
#include <linux/fs.h>
#include <linux/cdev.h>
#include <linux/device.h>
#include <linux/kdev_t.h>
#include <linux/uaccess.h>
#include <linux/platform_device.h>
#include <linux/slab.h>
#include "platform.h"

struct pcdev_private_data {
    struct platform_data pdata;
    char *buffer;
    dev_t dev_num;
    struct cdev cdev;
};

struct pcdrv_private_data {
    int total_devices;
    dev_t device_number;
    struct class *classes;
    struct device *device;
};

static int my_open(struct inode *inode, struct file *file) {
    return 0;
}

static int my_release(struct inode *inode, struct file *file) {
    return 0;
}

static struct file_operations p_fops = {
    .open = my_open,
    .release = my_release,
    .owner = THIS_MODULE
};

struct pcdrv_private_data plt_private_data;

static int my_platform_driver_probe(struct platform_device *pdev) {

    int ret;
    struct pcdev_private_data *dev_data;
    struct platform_data *pdata;
    pr_info("device detected\n");
    pdata = (struct platform_data *) dev_get_platdata(&pdev->dev);
    if(!pdata) {
        pr_info("no platform data\n");
        ret = -EINVAL;
        goto out;
    }
    dev_data = kzalloc(sizeof(*dev_data), GFP_KERNEL);
    if(!dev_data) {
        pr_info("cannot allocate memory\n");
        ret = -ENOMEM;
        goto out;
    }
    dev_set_drvdata(&pdev->dev, dev_data);
    dev_data->pdata.size = pdata->size;
    dev_data->pdata.perm = pdata->perm;
    dev_data->pdata.serial_number = pdata->serial_number;

    pr_info("device serial number = %s\n", dev_data->pdata.serial_number);
    pr_info("device size = %d\n", dev_data->pdata.size);
    pr_info("device perm = %X\n", dev_data->pdata.perm);
    dev_data->buffer = kzalloc(dev_data->pdata.size, GFP_KERNEL);
    if(!dev_data->buffer) {
        pr_info("cannot allocate memory\n");
        ret = -ENOMEM;
        goto dev_data_free;
    }

    dev_data->dev_num = plt_private_data.device_number+pdev->id;
    cdev_init(&dev_data->cdev, &p_fops);
    ret = cdev_add(&dev_data->cdev, dev_data->dev_num, 1);
    if(ret < 0) {
        pr_err("cdev_add failed\n");
        goto buffer_free;
    }
    plt_private_data.device = device_create(plt_private_data.classes, NULL, dev_data->dev_num, NULL, "pcdev-%d", pdev->id);
    if(IS_ERR(plt_private_data.device)) {
        pr_err("device create failed\n");
                ret = PTR_ERR(plt_private_data.device);
                goto cdev_del;
    }
    plt_private_data.total_devices++;
    pr_info("probe was successfull\n");
   
    return 0;
cdev_del:
    cdev_del(&dev_data->cdev);
buffer_free:
    kfree(dev_data->buffer);
dev_data_free:
    kfree(dev_data);
out:
    pr_info("device probe failed\n");
    return ret;
}

static void my_platform_driver_remove(struct platform_device *pdev) {
    struct pcdev_private_data *dev_data = dev_get_drvdata(&pdev->dev);
    device_destroy(plt_private_data.classes, dev_data->dev_num);
    cdev_del(&dev_data->cdev);
    kfree(dev_data->buffer);
    kfree(dev_data);
    plt_private_data.total_devices--;
    pr_info("device is removed\n");
}

struct platform_driver pltdriver = {
    .probe = my_platform_driver_probe,
    .remove = my_platform_driver_remove,
    .driver = {
        .name = "pseudo-char-device"
    }
};

#define MAX_DEVICES 5
static int __init platform_driver_init(void) {
    int ret;
    ret = alloc_chrdev_region(&plt_private_data.device_number, 0, MAX_DEVICES, "pltdevs");
    if(ret < 0) {
        pr_err("alloc_chrdev_region failed\n");
        return ret;
    }
    plt_private_data.classes = class_create("pltclass");
    if(IS_ERR(plt_private_data.classes)) {
        pr_err("class creation failed\n");
        ret = PTR_ERR(plt_private_data.classes);
        unregister_chrdev_region(plt_private_data.device_number, MAX_DEVICES);
        return ret;
    }
    platform_driver_register(&pltdriver);
    pr_info("driver initialised\n");
    return 0;
}

static void __exit platform_driver_exit(void) {
    platform_driver_unregister(&pltdriver);
    class_destroy(plt_private_data.classes);
    unregister_chrdev_region(plt_private_data.device_number, MAX_DEVICES);
    pr_info("driver uninitialized\n");
}

module_init(platform_driver_init);
module_exit(platform_driver_exit);
MODULE_LICENSE("GPL");

