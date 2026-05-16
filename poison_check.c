#include <linux/init.h>
#include <linux/kernel.h>
#include <linux/module.h>
#include <linux/types.h>

#define POISON_PATTERN 0xAA

struct my_object {
    int x;
    int y;
};

static void check_poison(struct my_object *obj2)
{
    u8 *p;
    size_t i;

    p = (u8 *)obj2;

    for (i = 0; i < sizeof(*obj2); i++) {

        if (p[i] != POISON_PATTERN) {

            pr_err(
                "[POISON] corruption detected "
                "offset=%zu expected=0x%x got=0x%x\n",
                i,
                POISON_PATTERN,
                p[i]);
        }
    }
}

static int __init poison_init(void)
{
    struct my_object obj;
    size_t i;

    pr_info("Poison module loaded\n");

    /* Fill object memory */
    for (i = 0; i < sizeof(obj); i++) {
        ((u8 *)&obj)[i] = POISON_PATTERN;
    }

    /* Simulate corruption */
    ((u8 *)&obj)[3] = 0x55;

    check_poison(&obj);

    return 0;
}

static void __exit poison_exit(void)
{
    pr_info("Poison module unloaded\n");
}

module_init(poison_init);
module_exit(poison_exit);

MODULE_LICENSE("GPL");
MODULE_AUTHOR("Example");
MODULE_DESCRIPTION("Poison pattern checker");
