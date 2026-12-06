// SPDX-License-Identifier: GPL-3.0
#include <linux/init.h>
#include <linux/module.h>
#include <linux/kernel.h>

static int __init sysmon_init(void)
{
	pr_info("sysmon: loaded\n");
	return 0;
}

static void __exit sysmon_exit(void)
{
	pr_info("sysmon: unloaded\n");
}

module_init(sysmon_init);
module_exit(sysmon_exit);

MODULE_LICENSE("GPL");
MODULE_AUTHOR("VaradPWR");
MODULE_DESCRIPTION("Expose live kernel/system info via /proc and /sys");
MODULE_VERSION("0.1");
