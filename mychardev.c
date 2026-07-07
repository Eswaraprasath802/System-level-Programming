#include <linux/module.h>
#include <linux/init.h>
#include <linux/fs.h>
#include <linux/cdev.h>
#include <linux/device.h>
#include <linux/uaccess.h>
#include <linux/mutex.h>

#define DEVICE_NAME "mychardev"
#define CLASS_NAME  "mychar"
#define BUF_SIZE    256

static dev_t dev_number;
static struct cdev my_cdev;
static struct class *my_class;

static char kernel_buffer[BUF_SIZE];
static size_t data_length;
static DEFINE_MUTEX(my_lock);

/* Called when a process opens /dev/mychardev */
static int mydev_open(struct inode *inode, struct file *file)
{
    pr_info("mychardev: device opened\n");
    return 0;
}

/* Called when a process closes /dev/mychardev */
static int mydev_release(struct inode *inode, struct file *file)
{
    pr_info("mychardev: device closed\n");
    return 0;
}

/* Kernel → userspace */
static ssize_t mydev_read(struct file *file,
                          char __user *user_buffer,
                          size_t count,
                          loff_t *ppos)
{
    size_t bytes_to_copy;

    mutex_lock(&my_lock);

    /* No more data left: tell cat/read() that EOF has arrived */
    if (*ppos >= data_length) {
        mutex_unlock(&my_lock);
        return 0;
    }

    bytes_to_copy = min(count, data_length - (size_t)*ppos);

    if (copy_to_user(user_buffer,
                     kernel_buffer + *ppos,
                     bytes_to_copy)) {
        mutex_unlock(&my_lock);
        return -EFAULT;
    }

    *ppos += bytes_to_copy;

    mutex_unlock(&my_lock);

    pr_info("mychardev: read %zu bytes\n", bytes_to_copy);
    return bytes_to_copy;
}

/* Userspace → kernel */
static ssize_t mydev_write(struct file *file,
                           const char __user *user_buffer,
                           size_t count,
                           loff_t *ppos)
{
    size_t bytes_to_copy;

    if (count >= BUF_SIZE)
        return -EINVAL;

    mutex_lock(&my_lock);

    bytes_to_copy = count;

    if (copy_from_user(kernel_buffer, user_buffer, bytes_to_copy)) {
        mutex_unlock(&my_lock);
        return -EFAULT;
    }

    data_length = bytes_to_copy;

    /*
     * Reset this open file's position so a later read begins
     * from the first byte of the newly written data.
     */
    *ppos = 0;

    mutex_unlock(&my_lock);

    pr_info("mychardev: wrote %zu bytes\n", bytes_to_copy);
    return bytes_to_copy;
}

static const struct file_operations mydev_fops = {
    .owner   = THIS_MODULE,
    .open    = mydev_open,
    .read    = mydev_read,
    .write   = mydev_write,
    .release = mydev_release,
   .llseek = noop_llseek,
};

static int __init mydev_init(void)
{
    int ret;

    /* Step 1: Ask Linux for one major:minor number */
    ret = alloc_chrdev_region(&dev_number, 0, 1, DEVICE_NAME);
    if (ret < 0) {
        pr_err("mychardev: failed to allocate device number\n");
        return ret;
    }

    pr_info("mychardev: major=%d minor=%d\n",
            MAJOR(dev_number), MINOR(dev_number));

    /* Step 2: Connect cdev to file_operations */
    cdev_init(&my_cdev, &mydev_fops);
    my_cdev.owner = THIS_MODULE;

    /* Step 3: Register the character device with Linux */
    ret = cdev_add(&my_cdev, dev_number, 1);
    if (ret < 0) {
        unregister_chrdev_region(dev_number, 1);
        return ret;
    }

    /* Step 4: Create /sys/class/mychar */
    my_class = class_create(CLASS_NAME);
    if (IS_ERR(my_class)) {
        cdev_del(&my_cdev);
        unregister_chrdev_region(dev_number, 1);
        return PTR_ERR(my_class);
    }

    /*
     * Step 5: Let udev create /dev/mychardev automatically.
     * No manual mknod is needed.
     */
    if (IS_ERR(device_create(my_class, NULL, dev_number,
                             NULL, DEVICE_NAME))) {
        class_destroy(my_class);
        cdev_del(&my_cdev);
        unregister_chrdev_region(dev_number, 1);
        return -EINVAL;
    }

    pr_info("mychardev: module loaded\n");
    return 0;
}

static void __exit mydev_exit(void)
{
    device_destroy(my_class, dev_number);
    class_destroy(my_class);

    cdev_del(&my_cdev);
    unregister_chrdev_region(dev_number, 1);

    pr_info("mychardev: module removed\n");
}

module_init(mydev_init);
module_exit(mydev_exit);

MODULE_LICENSE("GPL");
MODULE_AUTHOR("Eswaraprasath D");
MODULE_DESCRIPTION("Basic Linux character device driver");