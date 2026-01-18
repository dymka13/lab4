// SPDX-License-Identifier: BSD-2-Clause
#include <linux/init.h>
#include <linux/module.h>
#include <linux/printk.h>
#include <linux/slab.h>
#include <linux/ktime.h>
#include <linux/list.h>

MODULE_AUTHOR("Serhii Popovych <serhii.popovych@globallogic.com>");
MODULE_DESCRIPTION("Hello, world in Linux Kernel Training");
MODULE_LICENSE("Dual BSD/GPL");

struct time_node {
	struct list_head list;
	ktime_t timestamp;
};

static unsigned int hello_count = 1;
static LIST_HEAD(time_list);

static void append_time(void)
{
	struct time_node *node;

	node = kmalloc(sizeof(*node), GFP_KERNEL);
	if (!node) {
		pr_err("Memory allocation failed\n");
		return;
	}

	node->timestamp = ktime_get();
	list_add_tail(&node->list, &time_list);
}

static void delete_list(void)
{
	struct time_node *node, *tmp;

	list_for_each_entry_safe(node, tmp, &time_list, list) {
		pr_info("Timestamp: %lld ns\n",
			ktime_to_ns(node->timestamp));
		list_del(&node->list);
		kfree(node);
	}
}

static int __init hello_init(void)
{
	int i;

	if (hello_count > 10) {
		pr_err("hello_count too large\n");
		return -EINVAL;
	}

	if (hello_count == 0 ||
	    (hello_count >= 5 && hello_count <= 10))
		pr_warn("hello_count = %u\n", hello_count);

	for (i = 0; i < hello_count; i++) {
		append_time();
		pr_info("Hello, world!\n");
	}

	return 0;
}

static void __exit hello_exit(void)
{
	delete_list();
}

module_param(hello_count, uint, 0444);
MODULE_PARM_DESC(hello_count,
		 "Number of times to print 'Hello, world!'");

module_init(hello_init);
module_exit(hello_exit);
