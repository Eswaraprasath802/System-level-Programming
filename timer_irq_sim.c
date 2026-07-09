#include <linux/module.h>
#include <linux/kernel.h>
#include <linux/init.h>
#include <linux/timer.h>
#include <linux/jiffies.h>

static struct timer_list irq_timer;
static int irq_count = 0;

#define TIMER_INTERVAL_MS 1000

static void fake_irq_handler(struct timer_list *t)
{
    irq_count++;

    pr_info("fake_irq: simulated interrupt occurred, count=%d\n", irq_count);

    /*
     * Re-arm the timer.
     * This makes the fake interrupt happen repeatedly.
     */
    mod_timer(&irq_timer,
              jiffies + msecs_to_jiffies(TIMER_INTERVAL_MS));
}

static int __init timer_irq_init(void)
{
    pr_info("fake_irq: module loaded\n");

    /*
     * Initialize timer and assign callback function.
     */
    timer_setup(&irq_timer, fake_irq_handler, 0);

    /*
     * Start timer after 1 second.
     */
    mod_timer(&irq_timer,
              jiffies + msecs_to_jiffies(TIMER_INTERVAL_MS));

    return 0;
}

static void __exit timer_irq_exit(void)
{
    /*
     * Delete timer safely before removing module.
     */
    timer_delete_sync(&irq_timer);

    pr_info("fake_irq: module unloaded\n");
}

module_init(timer_irq_init);
module_exit(timer_irq_exit);

MODULE_LICENSE("GPL");
MODULE_AUTHOR("Eswaraprasath");
MODULE_DESCRIPTION("Simulate hardware interrupts using kernel timer");