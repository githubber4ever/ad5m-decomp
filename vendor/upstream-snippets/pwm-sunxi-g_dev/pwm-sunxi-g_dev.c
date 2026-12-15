/*
 * drivers/pwm/pwm-sunxi-dev.c
 *
 * Allwinnertech pulse-width-modulation controller driver
 *
 * Copyright (C) 2019 AllWinner
 *
 *
 * This file is licensed under the terms of the GNU General Public
 * License version 2. This program is licensed "as is" without any
 * warranty of any kind, whether express or implied.
 */
#include <linux/module.h>
#include <linux/init.h>
#include <linux/kernel.h>
#include <linux/fs.h>
#include <linux/cdev.h>
#include <linux/uaccess.h>
#include <linux/slab.h>
#include <linux/clk.h>
#include <linux/gpio.h>
#include <linux/device.h>
#include <linux/pinctrl/consumer.h>
#include <asm/io.h>
#include <linux/pwm.h>

#define PWM_ERR(fmt, arg...) pr_err("%s()%d - "fmt, __func__, __LINE__, ##arg)

#define PWM_IOCTL_BASE 'P'
#define GROUP_PWM_CONFIG	_IOW(PWM_IOCTL_BASE, 4, struct pwm_config_group)
#define GROUP_PWM_DISABLE   _IOW(PWM_IOCTL_BASE, 5, struct pwm_config_group)

/* pwm[] below holds 4 channels per group; bound user group to it. */
#define SUNXI_PWM_MAX_GROUP	2	/* 2 groups * 4 channels = pwm[8] */

struct pwm_config_group {
	int group_channel;
	int group_run_count;
	int pwm_polarity;
	int pwm_period;
};

struct sunxi_pwm_dev {
	struct device *dev;
	struct cdev cdev;
	dev_t chrdev;
};

static struct sunxi_pwm_dev    *sunxi_pwm_dev;
static struct class            *sunxi_pwm_class;

static int sunxi_pwm_open(struct inode *inode, struct file *filp)
{
	filp->private_data = sunxi_pwm_dev;
	return 0;
}

static int sunxi_pwm_release(struct inode *inode, struct file *filp)
{
	return 0;
}

/* Release channels [first, last] of pwm[] (chip_data copy, disable, free). */
static void sunxi_pwm_release_range(struct pwm_device **pwm,
		unsigned int first, unsigned int last)
{
	unsigned int j;

	/* Empty range: callers pass i-1 with i==first, so last==first-1
	 * (wrapping to UINT_MAX when first==0); no-op, not a full sweep. */
	if (last == first - 1)
		return;
	for (j = first; ; j++) {
		if (pwm[j]) {
			kfree(pwm[j]->chip_data);
			pwm[j]->chip_data = NULL;
			pwm_disable(pwm[j]);
			pwm_free(pwm[j]);
			pwm[j] = NULL;
		}
		if (j == last)
			break;
	}
}

static long  sunxi_pwm_unlocked_ioctl(struct file *filp, unsigned int cmd,
		unsigned long arg)
{
	unsigned int size;
	struct pwm_config_group *code_group;
	int ret;
	unsigned int i, group;
	unsigned char name[30];

	static struct pwm_device *pwm[8] = {NULL};
	switch (cmd) {
	case GROUP_PWM_CONFIG:
		size = _IOC_SIZE(cmd);
		/* Only the fixed struct is ever read below; a larger
		 * _IOC_SIZE would over-read user memory into the tail. */
		if (size != sizeof(*code_group)) {
			PWM_ERR("config size err\n");
			return -EINVAL;
		}

		code_group = (struct pwm_config_group *)kzalloc(size, GFP_KERNEL);
		if (IS_ERR_OR_NULL(code_group)) {
			PWM_ERR("not enough memory\n");
			return -ENOMEM;
		}

		if (copy_from_user(code_group, (void __user *)arg, size)) {
			PWM_ERR("copy buffer err\n");
			kfree(code_group);
			return -EFAULT;
		}

		group = code_group->group_channel;

		if (group < 1 || group > SUNXI_PWM_MAX_GROUP) {
			PWM_ERR("group para err\n");
			kfree(code_group);
			return -EINVAL;
		}

		for (i = 4*(group-1); i < 4*group; i++) {
			snprintf(name, sizeof(name), "sunxi_pwm%d", i);
			if (pwm[i] == NULL) {
				pwm[i] = pwm_request(i, name);

				if (IS_ERR_OR_NULL(pwm[i])) {
					PWM_ERR("pwm err\n");
					pwm[i] = NULL;
					/* unwind channels configured earlier in this ioctl */
					sunxi_pwm_release_range(pwm, 4*(group-1), i - 1);
					kfree(code_group);
					return -ENODEV;
				}
			}

			/* chip_data must outlive this ioctl; keep a
			 * per-channel copy instead of pointing into the
			 * code_group freed below. Fixed-size copy: the
			 * pwm_config_group fields are 4 ints. */
			{
				struct pwm_config_group *cfg =
					(struct pwm_config_group *)kzalloc(sizeof(*cfg), GFP_KERNEL);
				if (!cfg) {
					PWM_ERR("not enough memory\n");
					/* include i: pwm[i] was already requested above */
					sunxi_pwm_release_range(pwm, 4*(group-1), i);
					kfree(code_group);
					return -ENOMEM;
				}
				*cfg = *code_group;
				kfree(pwm[i]->chip_data);
				pwm[i]->chip_data = cfg;
			}

//			pwm_disable(pwm[i]);  /* first disabled then enable */

			ret = pwm_config(pwm[i], 0, 1); /* the argument cannot be same as the first */
			if (ret < 0) {
				PWM_ERR("pwm ioctl err0\n");
				sunxi_pwm_release_range(pwm, 4*(group-1), i);
				kfree(code_group);
				return -EINVAL;
			}
			ret = pwm_config(pwm[i], 0x2ee, 0x7cf);
			if (ret < 0) {
				PWM_ERR("pwm ioctl err\n");
				sunxi_pwm_release_range(pwm, 4*(group-1), i);
				kfree(code_group);
				return -EINVAL;
			}

			ret = pwm_enable(pwm[i]);
			if (ret < 0) {
				PWM_ERR("pwm enable err\n");
				sunxi_pwm_release_range(pwm, 4*(group-1), i);
				kfree(code_group);
				return -EINVAL;
			}
			/*pwm_free(pwm);*/
		}

		kfree(code_group);
		break;
	case GROUP_PWM_DISABLE:
		size = _IOC_SIZE(cmd);
		if (size != sizeof(*code_group)) {
			PWM_ERR("config size err\n");
			return -EINVAL;
		}

		code_group = (struct pwm_config_group *)kzalloc(size, GFP_KERNEL);
		if (IS_ERR_OR_NULL(code_group)) {
			PWM_ERR("not enough memory\n");
			return -ENOMEM;
		}

		if (copy_from_user(code_group, (void __user *)arg, size)) {
			PWM_ERR("copy buffer err\n");
			kfree(code_group);
			return -EFAULT;
		}

		group = code_group->group_channel;

		if (group < 1 || group > SUNXI_PWM_MAX_GROUP) {
			PWM_ERR("group para err\n");
			kfree(code_group);
			return -EINVAL;
		}

		for (i = 4*(group-1); i < 4*group; i++) {
			if (pwm[i]) {
				kfree(pwm[i]->chip_data);
				pwm[i]->chip_data = NULL;
				pwm_disable(pwm[i]);
				pwm_free(pwm[i]);
				pwm[i] = NULL;
			}
		}


		kfree(code_group);
		break;
	default:
		PWM_ERR("a err cmd");
		return -ENOTTY;
	}
	return 0;
}

#ifdef CONFIG_COMPAT
static long  sunxi_pwm_compat_ioctl(struct file *filp, unsigned int cmd,
		unsigned long arg)
{
	unsigned long translated_arg = (unsigned long)compat_ptr(arg);

	return sunxi_pwm_unlocked_ioctl(filp, cmd, translated_arg);
}
#endif

static const struct file_operations sunxi_pwm_fops = {
	.owner		= THIS_MODULE,
	.unlocked_ioctl	= sunxi_pwm_unlocked_ioctl,
#ifdef CONFIG_COMPAT
	.compat_ioctl   = sunxi_pwm_compat_ioctl,
#endif
	.open		= sunxi_pwm_open,
	.release	= sunxi_pwm_release,
};

static int __init sunxi_pwm_init(void)
{
	int err = 0;
	struct device *dev;

	sunxi_pwm_dev = kzalloc(sizeof(struct sunxi_pwm_dev), GFP_KERNEL);
	if (sunxi_pwm_dev == NULL) {
		PWM_ERR("kzalloc failed!\n");
		return -ENOMEM;
	}

	err = alloc_chrdev_region(&sunxi_pwm_dev->chrdev, 0, 1, "sunxi-pwm-dev");

	if (err) {
		PWM_ERR("alloc_chrdev_region failed!\n");
		goto alloc_chrdev_err;
	}

	cdev_init(&(sunxi_pwm_dev->cdev), &sunxi_pwm_fops);
	sunxi_pwm_dev->cdev.owner = THIS_MODULE;
	err = cdev_add(&(sunxi_pwm_dev->cdev), sunxi_pwm_dev->chrdev, 1);
	if (err) {
		PWM_ERR("cdev_add failed!\n");
		goto cdev_add_err;
	}

	sunxi_pwm_class = class_create(THIS_MODULE, "sunxi_pwm_char_class");
	/* class_create returns NULL on failure in some kernel versions
	 * and ERR_PTR in others; both must be treated as failure. */
	if (!sunxi_pwm_class || IS_ERR(sunxi_pwm_class)) {
		err = sunxi_pwm_class ? PTR_ERR(sunxi_pwm_class) : -ENOMEM;
		PWM_ERR("class_create failed!\n");
		goto class_err;
	}

	dev = device_create(sunxi_pwm_class, NULL, sunxi_pwm_dev->chrdev, NULL,
			"sunxi_pwm%d", 0);
	if (IS_ERR(dev)) {
		err = PTR_ERR(dev);
		PWM_ERR("device_create failed!\n");
		goto device_err;
	}

	return 0;

device_err:
	/* device_create failed: no device exists to destroy. The class
	 * was created successfully, so it must be destroyed here;
	 * falling through to class_err without it leaks the class. */
	class_destroy(sunxi_pwm_class);
class_err:
	cdev_del(&(sunxi_pwm_dev->cdev));
cdev_add_err:
	unregister_chrdev_region(sunxi_pwm_dev->chrdev, 1);
alloc_chrdev_err:
	kfree(sunxi_pwm_dev);

	return err;
}

static void __exit sunxi_pwm_exit(void)
{
	device_destroy(sunxi_pwm_class, sunxi_pwm_dev->chrdev);
	cdev_del(&(sunxi_pwm_dev->cdev));
	unregister_chrdev_region(sunxi_pwm_dev->chrdev, 1);
	class_destroy(sunxi_pwm_class);
	kfree(sunxi_pwm_dev);
}

module_init(sunxi_pwm_init);
module_exit(sunxi_pwm_exit);
MODULE_AUTHOR("Li huaxing");
MODULE_LICENSE("GPL");
MODULE_DESCRIPTION("SUNXI_PWM char");
