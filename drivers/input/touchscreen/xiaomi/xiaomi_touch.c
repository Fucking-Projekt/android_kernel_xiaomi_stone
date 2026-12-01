#include "xiaomi_touch.h"

static struct xiaomi_touch_pdata *touch_pdata;

static int xiaomi_touch_dev_open(struct inode *inode, struct file *file)
{
	struct xiaomi_touch *dev = NULL;
	int i = MINOR(inode->i_rdev);
	struct xiaomi_touch_pdata *touch_pdata;

	pr_info("%s\n", __func__);
	dev = xiaomi_touch_dev_get(i);
	if (!dev) {
		pr_err("%s cant get dev\n", __func__);
		return -ENOMEM;
	}
	touch_pdata = dev_get_drvdata(dev->dev);

	file->private_data = touch_pdata;
	return 0;
}

static ssize_t xiaomi_touch_dev_read(struct file *file, char __user *buf,
			   size_t count, loff_t *pos)
{
	return 0;
}

static ssize_t xiaomi_touch_dev_write(struct file *file,
		const char __user *buf, size_t count, loff_t *pos)
{
	return 0;
}

#ifdef CONFIG_MIEV
#ifdef CONFIG_BUILD_QGKI
#ifdef CONFIG_TOUCHSCREEN_XIAOMI_TOUCHFEATURE
static ssize_t touch_dfs_test_show(struct device *dev, struct device_attribute *attr, char *buf)
{
	return 0;
}
static ssize_t touch_dfs_test_store(struct device *dev,struct device_attribute *attr, const char *buf, size_t count)
{
	int input;
	struct xiaomi_touch_pdata *pdata = dev_get_drvdata(dev);
	if (sscanf(buf, "%d", &input) < 0)
		return -EINVAL;
	if (pdata->touch_data->touch_dfs_test)
		pdata->touch_data->touch_dfs_test(input);
	else {
		pr_err("%s has not touch_dfs_test\n", __func__);
	}
	pr_info("%s value:%d\n", __func__, input);
	return count;
}
#endif
#endif
#endif

#ifdef CONFIG_MIEV
#ifdef CONFIG_BUILD_QGKI
#ifdef CONFIG_TOUCHSCREEN_XIAOMI_TOUCHFEATURE
void xiaomi_touch_mievent_report_int(unsigned int code, int panel_id, const char *fault_name, const char *vendor_name, long error_code)
{
	struct misight_mievent *event;
#ifdef CONFIG_TOUCH_FACTORY_BUILD
	pr_info("factory build,return\n");
	return;
#endif
	pr_info("code:%d,fault_name:%s,panel_id:%d,vendor_name:%s,error_code:%ld\n", code, fault_name, panel_id, vendor_name, error_code);
	event = cdev_tevent_alloc(code);
	if (!event) {
		pr_err("misight event is error\n");
		return;
	}
	cdev_tevent_add_int(event, "panel_id", panel_id);
	cdev_tevent_add_str(event, "fault_name", fault_name);
	cdev_tevent_add_str(event, "vendor_name", vendor_name);
	cdev_tevent_add_int(event, "error_code", error_code);
	cdev_tevent_write(event);
	cdev_tevent_destroy(event);
}
EXPORT_SYMBOL_GPL(xiaomi_touch_mievent_report_int);
void xiaomi_touch_mievent_report_str(unsigned int code, int panel_id, const char *fault_name, const char *vendor_name)
{
	struct misight_mievent *event;
#ifdef CONFIG_TOUCH_FACTORY_BUILD
	pr_info("factory build,return\n");
	return;
#endif
	pr_info("code:%d,fault_name:%s,panel_id:%d,vendor_name:%s\n", code, fault_name, panel_id, vendor_name);
	event = cdev_tevent_alloc(code);
	if (!event) {
		pr_err("misight event is error\n");
		return;
	}
	cdev_tevent_add_int(event, "panel_id", panel_id);
	cdev_tevent_add_str(event, "fault_name", fault_name);
	cdev_tevent_add_str(event, "vendor_name", vendor_name);
	cdev_tevent_write(event);
	cdev_tevent_destroy(event);
}
EXPORT_SYMBOL_GPL(xiaomi_touch_mievent_report_str);
#endif
#endif
#endif

static unsigned int xiaomi_touch_dev_poll(struct file *file,
		poll_table *wait)
{
	return 0;
}

static long xiaomi_touch_dev_ioctl(struct file *file, unsigned int cmd,
		unsigned long arg)
{
	int ret = -EINVAL;
	int buf[MAX_BUF_SIZE] = {0,};
	struct xiaomi_touch_pdata *pdata = file->private_data;
	void __user *argp = (void __user *) arg;
	struct xiaomi_touch_interface *touch_data = NULL;
	struct xiaomi_touch *dev = NULL;
	int user_cmd = _IOC_NR(cmd);
	if (IS_ERR_OR_NULL(pdata)) {
		return -ENOMEM;
	}
	touch_data = pdata->touch_data;
	dev = pdata->device;
	if (!pdata || !touch_data || !dev) {
		pr_err("%s invalid memory\n", __func__);
		return -ENOMEM;
	}

	mutex_lock(&dev->mutex);
	ret = copy_from_user(&buf, (int __user *)argp, sizeof(buf));

	pr_info("%s cmd:%d, mode:%d, value:%d\n", __func__, user_cmd, buf[0], buf[1]);

	switch (user_cmd) {
	case SET_CUR_VALUE:
		if (touch_data->setModeValue)
			/*sunstone-T code for HQ-260430 by zenghui at 2022/11/06  start */
			/*sunstone-T code for HQ-260430 by zenghui at 2022/11/05  start */
			//buf[1]++;
			/*sunstone-T code for HQ-260430 by zenghui at 2022/11/05  end */
			/*sunstone-T code for HQ-260430 by zenghui at 2022/11/06  end */
			buf[0] = touch_data->setModeValue(buf[0], buf[1]);
		break;
	case GET_CUR_VALUE:
	    if (touch_data->getModeCurValue)
			buf[0] = touch_data->getModeCurValue(buf[0]);
		break;
	case GET_DEF_VALUE:
		if (touch_data->getModeValue)
			buf[0] = touch_data->getModeValue(buf[0], user_cmd);
		break;
	case GET_MIN_VALUE:
		if (touch_data->getModeValue)
			buf[0] = touch_data->getModeValue(buf[0], user_cmd);
		break;
	case GET_MAX_VALUE:
		if (touch_data->getModeValue)
			buf[0] = touch_data->getModeValue(buf[0], user_cmd);
		break;
	case RESET_MODE:
		if (touch_data->resetMode)
			buf[0] = touch_data->resetMode(buf[0]);
		break;
	case GET_MODE_VALUE:
		if (touch_data->getModeValue)
			ret = touch_data->getModeAll(buf[0], buf);
		break;
	case SET_LONG_VALUE:
		if (touch_data->setModeLongValue)
			ret = touch_data->setModeLongValue(buf[0], buf[1], &buf[2]);
		break;
	default:
		pr_err("%s don't support mode\n", __func__);
		ret = -EINVAL;
		break;
	}

	if (ret >= 0)
		ret = copy_to_user((int __user *)argp, &buf, sizeof(buf));
	else
		pr_err("%s can't get data from touch driver\n", __func__);

	mutex_unlock(&dev->mutex);

	return ret;
}

static int xiaomi_touch_dev_release(struct inode *inode, struct file *file)
{
	return 0;
}

static const struct file_operations xiaomitouch_dev_fops = {
	.owner = THIS_MODULE,
	.open = xiaomi_touch_dev_open,
	.read = xiaomi_touch_dev_read,
	.write = xiaomi_touch_dev_write,
	.poll = xiaomi_touch_dev_poll,
	.unlocked_ioctl = xiaomi_touch_dev_ioctl,
	.compat_ioctl = xiaomi_touch_dev_ioctl,
	.release = xiaomi_touch_dev_release,
	.llseek	= no_llseek,
};

static struct xiaomi_touch xiaomi_touch_dev = {
	.misc_dev = {
		.minor = MISC_DYNAMIC_MINOR,
		.name = "xiaomi-touch",
		.fops = &xiaomitouch_dev_fops,
		.parent = NULL,
	},
	.mutex = __MUTEX_INITIALIZER(xiaomi_touch_dev.mutex),
	.palm_mutex = __MUTEX_INITIALIZER(xiaomi_touch_dev.palm_mutex),
	.psensor_mutex = __MUTEX_INITIALIZER(xiaomi_touch_dev.psensor_mutex),
	.wait_queue = __WAIT_QUEUE_HEAD_INITIALIZER(xiaomi_touch_dev.wait_queue),
};

struct xiaomi_touch *xiaomi_touch_dev_get(int minor)
{
	if (xiaomi_touch_dev.misc_dev.minor == minor)
		return &xiaomi_touch_dev;
	else
		return NULL;
}

struct class *get_xiaomi_touch_class(void)
{
	return xiaomi_touch_dev.class;
}

struct device *get_xiaomi_touch_dev(void)
{
	return xiaomi_touch_dev.dev;
}

int xiaomitouch_register_modedata(struct xiaomi_touch_interface *data)
{
	struct xiaomi_touch_interface *touch_data = NULL;

	if (IS_ERR_OR_NULL(touch_pdata))
		return -ENOMEM;

	touch_data = touch_pdata->touch_data;
	pr_info("%s\n", __func__);

	mutex_lock(&xiaomi_touch_dev.mutex);

	touch_data->setModeValue = data->setModeValue;
	touch_data->getModeValue = data->getModeValue;
	touch_data->resetMode = data->resetMode;
	touch_data->getModeAll = data->getModeAll;
	touch_data->palm_sensor_read = data->palm_sensor_read;
	touch_data->palm_sensor_write = data->palm_sensor_write;
	touch_data->p_sensor_read = data->p_sensor_read;
	touch_data->p_sensor_write = data->p_sensor_write;
	touch_data->panel_vendor_read = data->panel_vendor_read;
	touch_data->panel_color_read = data->panel_color_read;
	touch_data->panel_display_read = data->panel_display_read;
	touch_data->touch_vendor_read = data->touch_vendor_read;
	touch_data->setModeLongValue = data->setModeLongValue;
#ifdef CONFIG_MIEV
#ifdef CONFIG_BUILD_QGKI
#ifdef CONFIG_TOUCHSCREEN_XIAOMI_TOUCHFEATURE
	if (data->touch_dfs_test)
		touch_data->touch_dfs_test = data->touch_dfs_test;
#endif
#endif
#endif
	/* Enable bump_sample_rate by default */
	touch_pdata->bump_sample_rate = true;
	touch_pdata->set_update = true;
	if (touch_data->setModeValue) {
		touch_data->setModeValue(0, 1);
		touch_data->setModeValue(1, 1);
		touch_data->setModeValue(3, 34);
		touch_data->setModeValue(2, 99);
		touch_data->setModeValue(7, 0);
	}

	mutex_unlock(&xiaomi_touch_dev.mutex);
	return 0;
}
EXPORT_SYMBOL(xiaomitouch_register_modedata);

int update_palm_sensor_value(int value)
{
	struct xiaomi_touch *dev = NULL;

	mutex_lock(&xiaomi_touch_dev.palm_mutex);

	if (!touch_pdata) {
		mutex_unlock(&xiaomi_touch_dev.palm_mutex);
		return -ENODEV;
	}

	dev = touch_pdata->device;

	if (value != touch_pdata->palm_value) {
		pr_info("%s value:%d\n", __func__, value);
		touch_pdata->palm_value = value;
		touch_pdata->palm_changed = true;
		sysfs_notify(&xiaomi_touch_dev.dev->kobj, NULL,
		     "palm_sensor");
	}

	mutex_unlock(&xiaomi_touch_dev.palm_mutex);
	return 0;
}
EXPORT_SYMBOL(update_palm_sensor_value);
static ssize_t palm_sensor_show(struct device *dev,
struct device_attribute *attr, char *buf)
{
	struct xiaomi_touch_pdata *pdata = dev_get_drvdata(dev);

	pdata->palm_changed = false;

	return snprintf(buf, PAGE_SIZE, "%d\n", pdata->palm_value);
}

static ssize_t palm_sensor_store(struct device *dev,
struct device_attribute *attr, const char *buf, size_t count)
{
	unsigned int input;
	struct xiaomi_touch_pdata *pdata = dev_get_drvdata(dev);

	if (sscanf(buf, "%d", &input) < 0)
			return -EINVAL;

	if (pdata->touch_data->palm_sensor_write)
		pdata->touch_data->palm_sensor_write(!!input);
	else {
		pr_err("%s has not implement\n", __func__);
	}
	pr_info("%s value:%d\n", __func__, !!input);

	return count;
}

int update_p_sensor_value(int value)
{
	struct xiaomi_touch *dev = NULL;

	mutex_lock(&xiaomi_touch_dev.psensor_mutex);

	if (!touch_pdata) {
		mutex_unlock(&xiaomi_touch_dev.psensor_mutex);
		return -ENODEV;
	}

	dev = touch_pdata->device;

	if (value != touch_pdata->psensor_value) {
		pr_info("%s value:%d\n", __func__, value);
		touch_pdata->psensor_value = value;
		touch_pdata->psensor_changed = true;
		wake_up(&dev->wait_queue);
	}

	mutex_unlock(&xiaomi_touch_dev.psensor_mutex);
	return 0;
}

static ssize_t p_sensor_show(struct device *dev,
struct device_attribute *attr, char *buf)
{
	struct xiaomi_touch_pdata *pdata = dev_get_drvdata(dev);
	struct xiaomi_touch *touch_dev = pdata->device;

	wait_event_interruptible(touch_dev->wait_queue, pdata->psensor_changed);
	pdata->psensor_changed = false;

	return snprintf(buf, PAGE_SIZE, "%d\n", pdata->psensor_value);
}

static ssize_t p_sensor_store(struct device *dev,
struct device_attribute *attr, const char *buf, size_t count)
{
	unsigned int input;
	struct xiaomi_touch_pdata *pdata = dev_get_drvdata(dev);

	if (sscanf(buf, "%d", &input) < 0)
			return -EINVAL;

	if (pdata->touch_data->p_sensor_write)
		pdata->touch_data->p_sensor_write(!!input);
	else {
		pr_err("%s has not implement\n", __func__);
	}
	pr_info("%s value:%d\n", __func__, !!input);

	return count;
}

static ssize_t panel_vendor_show(struct device *dev,
struct device_attribute *attr, char *buf)
{
	struct xiaomi_touch_pdata *pdata = dev_get_drvdata(dev);

	if (pdata->touch_data->panel_vendor_read)
		return snprintf(buf, PAGE_SIZE, "%c", pdata->touch_data->panel_vendor_read());
	else
		return 0;
}

static ssize_t panel_color_show(struct device *dev,
struct device_attribute *attr, char *buf)
{
	struct xiaomi_touch_pdata *pdata = dev_get_drvdata(dev);

	if (pdata->touch_data->panel_color_read)
		return snprintf(buf, PAGE_SIZE, "%c", pdata->touch_data->panel_color_read());
	else
		return 0;
}

static ssize_t panel_display_show(struct device *dev,
struct device_attribute *attr, char *buf)
{
	struct xiaomi_touch_pdata *pdata = dev_get_drvdata(dev);

	if (pdata->touch_data->panel_display_read)
		return snprintf(buf, PAGE_SIZE, "%c", pdata->touch_data->panel_display_read());
	else
		return 0;
}

static ssize_t touch_vendor_show(struct device *dev,
struct device_attribute *attr, char *buf)
{
	struct xiaomi_touch_pdata *pdata = dev_get_drvdata(dev);

	if (pdata->touch_data->touch_vendor_read)
		return snprintf(buf, PAGE_SIZE, "%c", pdata->touch_data->touch_vendor_read());
	else
		return 0;
}

static ssize_t set_update_show(struct device *dev,
struct device_attribute *attr, char *buf)
{
	struct xiaomi_touch_pdata *pdata = dev_get_drvdata(dev);

	return snprintf(buf, PAGE_SIZE, "%d\n", pdata->set_update);
}

static ssize_t set_update_store(struct device *dev,
struct device_attribute *attr, const char *buf, size_t count)
{
	struct xiaomi_touch_pdata *pdata = dev_get_drvdata(dev);
	int input;
	int ret;

	ret = sscanf(buf, "%d", &input);

	if (ret < 0)
		return -EINVAL;

	pdata->set_update = !!input;

	return count;
}

static ssize_t bump_sample_rate_show(struct device *dev,
struct device_attribute *attr, char *buf)
{
	struct xiaomi_touch_pdata *pdata = dev_get_drvdata(dev);

	return snprintf(buf, PAGE_SIZE, "%d\n", pdata->bump_sample_rate);
}

static ssize_t bump_sample_rate_store(struct device *dev,
struct device_attribute *attr, const char *buf, size_t count)
{
	struct xiaomi_touch_pdata *pdata = dev_get_drvdata(dev);
	struct xiaomi_touch_interface *touch_data = pdata->touch_data;
	int input;
	int ret;

	ret = sscanf(buf, "%d", &input);

	if (ret < 0)
		return -EINVAL;

	if (input) {
		pdata->bump_sample_rate = true;
		pdata->set_update = true;
		if (touch_data && touch_data->setModeValue) {
			int sens = touch_data->touch_mode[Touch_UP_THRESHOLD][SET_CUR_VALUE];
			int tol = touch_data->touch_mode[Touch_Tolerance][SET_CUR_VALUE];
			int edge = touch_data->touch_mode[Touch_Edge_Filter][SET_CUR_VALUE];

			touch_data->setModeValue(Touch_Game_Mode, 1);
			touch_data->setModeValue(Touch_Active_MODE, 1);
			touch_data->setModeValue(Touch_UP_THRESHOLD, sens);
			touch_data->setModeValue(Touch_Tolerance, tol);
			touch_data->setModeValue(Touch_Edge_Filter, edge);
		}
	} else {
		pdata->bump_sample_rate = false;
		pdata->set_update = false;
		if (touch_data && touch_data->resetMode) {
			touch_data->resetMode(0);
		}
	}

	return count;
}

static ssize_t touch_mode_show(struct device *dev,
struct device_attribute *attr, char *buf)
{
	struct xiaomi_touch_pdata *pdata = dev_get_drvdata(dev);
	struct xiaomi_touch_interface *touch_data;
	int game = -1, sens = -1, tol = -1, edge = -1;

	if (!pdata || !pdata->touch_data || !pdata->device)
		return -ENODEV;

	touch_data = pdata->touch_data;
	mutex_lock(&pdata->device->mutex);
	if (touch_data->getModeCurValue) {
		game = touch_data->getModeCurValue(Touch_Game_Mode);
		sens = touch_data->getModeCurValue(Touch_UP_THRESHOLD);
		tol = touch_data->getModeCurValue(Touch_Tolerance);
		edge = touch_data->getModeCurValue(Touch_Edge_Filter);
	} else if (touch_data->getModeValue) {
		game = touch_data->getModeValue(Touch_Game_Mode, GET_CUR_VALUE);
		sens = touch_data->getModeValue(Touch_UP_THRESHOLD, GET_CUR_VALUE);
		tol = touch_data->getModeValue(Touch_Tolerance, GET_CUR_VALUE);
		edge = touch_data->getModeValue(Touch_Edge_Filter, GET_CUR_VALUE);
	}
	mutex_unlock(&pdata->device->mutex);

	return snprintf(buf, PAGE_SIZE, "%d:%d %d:%d %d:%d %d:%d\n",
			Touch_Game_Mode, game,
			Touch_UP_THRESHOLD, sens,
			Touch_Tolerance, tol,
			Touch_Edge_Filter, edge);
}

static ssize_t touch_mode_store(struct device *dev,
struct device_attribute *attr, const char *buf, size_t count)
{
	struct xiaomi_touch_pdata *pdata = dev_get_drvdata(dev);
	struct xiaomi_touch_interface *touch_data;
	int mode, value;
	int ret = 0;

	if (!pdata || !pdata->touch_data || !pdata->device)
		return -ENODEV;

	touch_data = pdata->touch_data;

	if (sscanf(buf, "reset %d", &mode) == 1) {
		if (mode < 0 || mode >= Touch_Mode_NUM)
			return -EINVAL;
		mutex_lock(&pdata->device->mutex);
		if (touch_data->resetMode)
			ret = touch_data->resetMode(mode);
		mutex_unlock(&pdata->device->mutex);
		return ret < 0 ? ret : count;
	}

	if (sscanf(buf, "%d %d", &mode, &value) != 2)
		return -EINVAL;

	if (mode < 0 || mode >= Touch_Mode_NUM)
		return -EINVAL;

	mutex_lock(&pdata->device->mutex);
	if (touch_data->setModeValue)
		ret = touch_data->setModeValue(mode, value);
	mutex_unlock(&pdata->device->mutex);

	return ret < 0 ? ret : count;
}

static DEVICE_ATTR(set_update, (S_IRUGO | S_IWUSR | S_IWGRP),
		   set_update_show, set_update_store);

static DEVICE_ATTR(bump_sample_rate, (S_IRUGO | S_IWUSR | S_IWGRP),
		   bump_sample_rate_show, bump_sample_rate_store);

static DEVICE_ATTR(touch_mode, (S_IRUGO | S_IWUSR | S_IWGRP),
		   touch_mode_show, touch_mode_store);

static DEVICE_ATTR(palm_sensor, (S_IRUGO | S_IWUSR | S_IWGRP),
		   palm_sensor_show, palm_sensor_store);

static DEVICE_ATTR(p_sensor, (S_IRUGO | S_IWUSR | S_IWGRP),
		   p_sensor_show, p_sensor_store);

static DEVICE_ATTR(panel_vendor, (S_IRUGO),
		   panel_vendor_show, NULL);

static DEVICE_ATTR(panel_color, (S_IRUGO),
		   panel_color_show, NULL);

static DEVICE_ATTR(panel_display, (S_IRUGO),
		   panel_display_show, NULL);

static DEVICE_ATTR(touch_vendor, (S_IRUGO),
		   touch_vendor_show, NULL);

#ifdef CONFIG_MIEV
#ifdef CONFIG_BUILD_QGKI
#ifdef CONFIG_TOUCHSCREEN_XIAOMI_TOUCHFEATURE
static DEVICE_ATTR(touch_dfs_test, (0664),
		   touch_dfs_test_show, touch_dfs_test_store);
#endif
#endif
#endif

static struct attribute *touch_attr_group[] = {
	&dev_attr_palm_sensor.attr,
	&dev_attr_p_sensor.attr,
	&dev_attr_set_update.attr,
	&dev_attr_bump_sample_rate.attr,
	&dev_attr_touch_mode.attr,
	&dev_attr_panel_vendor.attr,
	&dev_attr_panel_color.attr,
	&dev_attr_panel_display.attr,
	&dev_attr_touch_vendor.attr,
#ifdef CONFIG_MIEV
#ifdef CONFIG_BUILD_QGKI
#ifdef CONFIG_TOUCHSCREEN_XIAOMI_TOUCHFEATURE
	&dev_attr_touch_dfs_test.attr,
#endif
#endif
#endif
	NULL,
};

static const struct of_device_id xiaomi_touch_of_match[] = {
	{ .compatible = "xiaomi-touch", },
	{ },
};

static int xiaomi_touch_parse_dt(struct device *dev, struct xiaomi_touch_pdata *data)
{
	int ret;
	struct device_node *np;

	np = dev->of_node;
	if (!np)
		return -ENODEV;

	ret = of_property_read_string(np, "touch,name", &data->name);
	if (ret)
		return ret;

	pr_info("%s touch,name:%s\n", __func__, data->name);

	return 0;
}

static int xiaomi_touch_probe(struct platform_device *pdev)
{
	int ret = 0;
	struct device *dev = &pdev->dev;
	struct xiaomi_touch_pdata *pdata;

	pdata = devm_kzalloc(dev, sizeof(struct xiaomi_touch_pdata), GFP_KERNEL);
	if (!pdata)
		return -ENOMEM;

	pr_info("%s enter\n", __func__);

	ret = xiaomi_touch_parse_dt(dev, pdata);
	if (ret < 0) {
		pr_err("%s parse dt error:%d\n", __func__, ret);
		goto parse_dt_err;
	}

	ret = misc_register(&xiaomi_touch_dev.misc_dev);
	if (ret) {
		pr_err("%s create misc device err:%d\n", __func__, ret);
		goto parse_dt_err;
	}

	if (!xiaomi_touch_dev.class)
		xiaomi_touch_dev.class = class_create(THIS_MODULE, "touch");

	if (!xiaomi_touch_dev.class) {
		pr_err("%s create device class err\n", __func__);
		goto class_create_err;
	}

	xiaomi_touch_dev.dev = device_create(xiaomi_touch_dev.class, NULL, 'T', NULL, "touch_dev");
	if (!xiaomi_touch_dev.dev) {
		pr_err("%s create device dev err\n", __func__);
		goto device_create_err;
	}

	pdata->touch_data = (struct xiaomi_touch_interface *)kzalloc(sizeof(struct xiaomi_touch_interface), GFP_KERNEL);
	if (pdata->touch_data == NULL) {
		ret = -ENOMEM;
		pr_err("%s alloc mem for touch_data\n", __func__);
		goto data_mem_err;
	}

	pdata->device = &xiaomi_touch_dev;
	dev_set_drvdata(xiaomi_touch_dev.dev, pdata);

	touch_pdata = pdata;

	xiaomi_touch_dev.attrs.attrs = touch_attr_group;
	ret = sysfs_create_group(&xiaomi_touch_dev.dev->kobj, &xiaomi_touch_dev.attrs);
	if (ret) {
		pr_err("%s ERROR: Cannot create sysfs structure!:%d\n", __func__, ret);
		ret = -ENODEV;
		goto sys_group_err;
	}

	pr_info("%s over\n", __func__);

	return ret;

sys_group_err:
	if (pdata->touch_data) {
		kfree(pdata->touch_data);
		pdata->touch_data = NULL;
	}
data_mem_err:
	device_destroy(xiaomi_touch_dev.class, 0);
device_create_err:
	class_destroy(xiaomi_touch_dev.class);
class_create_err:
	misc_deregister(&xiaomi_touch_dev.misc_dev);
parse_dt_err:
	pr_err("%s fail!\n", __func__);
	return ret;
}

static int xiaomi_touch_remove(struct platform_device *pdev)
{
	device_destroy(xiaomi_touch_dev.class, 0);
	class_destroy(xiaomi_touch_dev.class);
	misc_deregister(&xiaomi_touch_dev.misc_dev);
	if (touch_pdata->touch_data) {
		kfree(touch_pdata->touch_data);
		touch_pdata->touch_data = NULL;
	}

	return 0;
}

static struct platform_driver xiaomi_touch_device_driver = {
	.probe		= xiaomi_touch_probe,
	.remove		= xiaomi_touch_remove,
	.driver		= {
		.name	= "xiaomi-touch",
		.of_match_table = of_match_ptr(xiaomi_touch_of_match),
	}
};

static int __init xiaomi_touch_init(void)
{
	return platform_driver_register(&xiaomi_touch_device_driver);

}

static void __exit xiaomi_touch_exit(void)
{
	platform_driver_unregister(&xiaomi_touch_device_driver);
}

subsys_initcall(xiaomi_touch_init);
module_exit(xiaomi_touch_exit);
