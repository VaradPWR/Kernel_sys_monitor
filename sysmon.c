// SPDX-License-Identifier: GPL-3.0
#include <linux/init.h>
#include <linux/module.h>
#include <linux/kernel.h>
#include <linux/proc_fs.h>
#include <linux/seq_file.h>
#include <linux/utsname.h>
#include <linux/jiffies.h>
#include <linux/timekeeping.h>
#include <linux/sched/loadavg.h>
#include <linux/sched/signal.h>
#include <linux/mm.h>
#include <linux/cpumask.h>
#include <linux/rcupdate.h>

#define PROC_NAME "sysmon"

static struct proc_dir_entry *sysmon_entry;

static unsigned int count_processes(void)
{
	struct task_struct *p;
	unsigned int n = 0;

	rcu_read_lock();
	for_each_process(p)
		n++;
	rcu_read_unlock();

	return n;
}

static int sysmon_show(struct seq_file *m, void *v)
{
	struct sysinfo si;
	time64_t up = ktime_get_boottime_seconds();
	unsigned long kb = PAGE_SIZE / 1024;

	si_meminfo(&si);

	seq_printf(m, "kernel:      %s %s\n", utsname()->sysname, utsname()->release);
	seq_printf(m, "cpus_online: %u\n", num_online_cpus());
	seq_printf(m, "uptime:      %lld s\n", (long long)up);
	seq_printf(m, "jiffies:     %lu (HZ=%d)\n", jiffies, HZ);
	seq_printf(m, "loadavg:     %lu.%02lu %lu.%02lu %lu.%02lu\n",
		   LOAD_INT(avenrun[0]), LOAD_FRAC(avenrun[0]),
		   LOAD_INT(avenrun[1]), LOAD_FRAC(avenrun[1]),
		   LOAD_INT(avenrun[2]), LOAD_FRAC(avenrun[2]));
	seq_printf(m, "mem_total:   %lu kB\n", si.totalram * kb);
	seq_printf(m, "mem_free:    %lu kB\n", si.freeram * kb);
	seq_printf(m, "processes:   %u\n", count_processes());

	return 0;
}

static int sysmon_open(struct inode *inode, struct file *file)
{
	return single_open(file, sysmon_show, NULL);
}

static const struct proc_ops sysmon_proc_ops = {
	.proc_open    = sysmon_open,
	.proc_read    = seq_read,
	.proc_lseek   = seq_lseek,
	.proc_release = single_release,
};

static int __init sysmon_init(void)
{
	sysmon_entry = proc_create(PROC_NAME, 0444, NULL, &sysmon_proc_ops);
	if (!sysmon_entry)
		return -ENOMEM;

	pr_info("sysmon: loaded, /proc/%s created\n", PROC_NAME);
	return 0;
}

static void __exit sysmon_exit(void)
{
	proc_remove(sysmon_entry);
	pr_info("sysmon: unloaded\n");
}

module_init(sysmon_init);
module_exit(sysmon_exit);

MODULE_LICENSE("GPL");
MODULE_AUTHOR("VaradPWR");
MODULE_DESCRIPTION("Expose live kernel/system info via /proc and /sys");
MODULE_VERSION("0.2");
