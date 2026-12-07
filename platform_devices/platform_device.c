#include <linux/module.h>
#include <linux/platform_device.h>
#include "platform.h"

/*
 * Create two platform devices
 */

static void p_release(struct device *dev) {
    pr_info("device release\n");
}

struct platform_data pdata[2] = {
    [0] = {.size = 512, .perm = RDWR, .serial_number = "ABCD12345"},
    [1] = {.size = 1024, .perm = RDWR, .serial_number = "ABCD12436"}
};

struct platform_device pltdevice_1 = {
    .name = "pseudo-char-device",
    .id = 0,
    .dev = {
        .platform_data = &pdata[0],
        .release = p_release
    }
};

struct platform_device pltdevice_2 = {
    .name = "pseudo-char-device",
    .id = 1,
    .dev = {
        .platform_data = &pdata[1],
        .release = p_release
    }
};

static int __init platform_device_init(void) {
    platform_device_register(&pltdevice_1);
    platform_device_register(&pltdevice_2);
    pr_info("module inserted\n");
    return 0;
}

static void __exit platform_device_exit(void) {
    platform_device_unregister(&pltdevice_1);
    platform_device_unregister(&pltdevice_2);
    pr_info("module released\n");
}

module_init(platform_device_init);
module_exit(platform_device_exit);
MODULE_LICENSE("GPL");
