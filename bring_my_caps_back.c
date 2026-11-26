// SPDX-License-Identifier: GPL-2.0
#include <linux/module.h>
#include <linux/kernel.h>
#include <linux/init.h>
#include <linux/input.h>
#include <linux/slab.h>
#include <linux/dmi.h>
#include <linux/string.h>

MODULE_LICENSE("GPL");
MODULE_AUTHOR("bring_my_caps_back contributors");
MODULE_DESCRIPTION("Driver per ripristinare Caps Lock e tasti speciali Chromebook su Linux");
MODULE_VERSION("1.0.0");

static struct input_dev *v_kbd;
static bool alt_pressed = false;

/*
 * Mappa i tasti funzione della fila superiore sui tasti multimediali Chromebook.
 * Se Alt è premuto, lascia passare i veri tasti F1-F10.
 */
static unsigned int map_special_key(unsigned int code)
{
	if (alt_pressed)
		return 0;

	switch (code) {
	case KEY_F1:  return KEY_BACK;
	case KEY_F2:  return KEY_FORWARD;
	case KEY_F3:  return KEY_REFRESH;
	case KEY_F4:  return KEY_FULL_SCREEN;
	case KEY_F5:  return KEY_SCALE;
	case KEY_F6:  return KEY_BRIGHTNESSDOWN;
	case KEY_F7:  return KEY_BRIGHTNESSUP;
	case KEY_F8:  return KEY_MUTE;
	case KEY_F9:  return KEY_VOLUMEDOWN;
	case KEY_F10: return KEY_VOLUMEUP;
	default:      return 0;
	}
}

static bool bmcb_filter(struct input_handle *handle, unsigned int type,
			unsigned int code, int value)
{
	unsigned int mapped;

	if (type != EV_KEY)
		return false;

	/* Traccia Alt sinistro per permettere Alt+F1..F10 e Alt+Backspace=Canc */
	if (code == KEY_LEFTALT) {
		alt_pressed = (value != 0);
		return false;
	}

	/* Ripristina il tasto Cerca (LeftMeta) come vero Caps Lock */
	if (code == KEY_LEFTMETA) {
		input_report_key(v_kbd, KEY_CAPSLOCK, value);
		input_sync(v_kbd);
		return true;
	}

	/* Alt + Backspace = Canc (Delete) */
	if (alt_pressed && code == KEY_BACKSPACE) {
		input_report_key(v_kbd, KEY_DELETE, value);
		input_sync(v_kbd);
		return true;
	}

	mapped = map_special_key(code);
	if (mapped != 0) {
		input_report_key(v_kbd, mapped, value);
		input_sync(v_kbd);
		return true;
	}

	return false;
}

static int bmcb_connect(struct input_handler *handler, struct input_dev *dev,
			const struct input_device_id *id)
{
	struct input_handle *handle;
	int error;

	/* Ignora la nostra tastiera virtuale e le tastiere USB esterne */
	if (dev == v_kbd)
		return -ENODEV;

	if (dev->id.bustype != BUS_I8042 &&
	    (!dev->name || !strstr(dev->name, "cros_ec")))
		return -ENODEV;

	handle = kzalloc(sizeof(*handle), GFP_KERNEL);
	if (!handle)
		return -ENOMEM;

	handle->dev = dev;
	handle->handler = handler;
	handle->name = "bring_my_caps_back_handle";

	error = input_register_handle(handle);
	if (error)
		goto err_free;

	error = input_open_device(handle);
	if (error)
		goto err_unregister;

	pr_info("bring_my_caps_back: collegato alla tastiera interna '%s'\n", dev->name);
	return 0;

err_unregister:
	input_unregister_handle(handle);
err_free:
	kfree(handle);
	return error;
}

static void bmcb_disconnect(struct input_handle *handle)
{
	input_close_device(handle);
	input_unregister_handle(handle);
	kfree(handle);
}

static const struct input_device_id bmcb_ids[] = {
	{
		.flags = INPUT_DEVICE_ID_MATCH_EVBIT | INPUT_DEVICE_ID_MATCH_KEYBIT,
		.evbit = { BIT_MASK(EV_KEY) },
		.keybit = { [BIT_WORD(KEY_F1)] = BIT_MASK(KEY_F1) },
	},
	{ },
};
MODULE_DEVICE_TABLE(input, bmcb_ids);

static struct input_handler bmcb_handler = {
	.filter     = bmcb_filter,
	.connect    = bmcb_connect,
	.disconnect = bmcb_disconnect,
	.name       = "bring_my_caps_back_handler",
	.id_table   = bmcb_ids,
};

static int __init bmcb_init(void)
{
	int err;

	/* Verifica che il sistema sia un Chromebook (Google o firmware coreboot) */
	if (!dmi_match(DMI_SYS_VENDOR, "Google") &&
	    !dmi_match(DMI_BIOS_VENDOR, "coreboot")) {
		pr_info("bring_my_caps_back: hardware Chromebook non rilevato.\n");
		return -ENODEV;
	}

	v_kbd = input_allocate_device();
	if (!v_kbd)
		return -ENOMEM;

	v_kbd->name = "Bring My Caps Back Virtual Keyboard";
	v_kbd->id.bustype = BUS_VIRTUAL;
	set_bit(EV_KEY, v_kbd->evbit);

	/* Registra tutti i tasti emessi dal driver */
	set_bit(KEY_CAPSLOCK, v_kbd->keybit);
	set_bit(KEY_DELETE, v_kbd->keybit);
	set_bit(KEY_BACK, v_kbd->keybit);
	set_bit(KEY_FORWARD, v_kbd->keybit);
	set_bit(KEY_REFRESH, v_kbd->keybit);
	set_bit(KEY_FULL_SCREEN, v_kbd->keybit);
	set_bit(KEY_SCALE, v_kbd->keybit);
	set_bit(KEY_BRIGHTNESSDOWN, v_kbd->keybit);
	set_bit(KEY_BRIGHTNESSUP, v_kbd->keybit);
	set_bit(KEY_MUTE, v_kbd->keybit);
	set_bit(KEY_VOLUMEDOWN, v_kbd->keybit);
	set_bit(KEY_VOLUMEUP, v_kbd->keybit);

	err = input_register_device(v_kbd);
	if (err) {
		input_free_device(v_kbd);
		return err;
	}

	err = input_register_handler(&bmcb_handler);
	if (err) {
		input_unregister_device(v_kbd);
		return err;
	}

	pr_info("bring_my_caps_back: driver caricato con successo.\n");
	return 0;
}

static void __exit bmcb_exit(void)
{
	input_unregister_handler(&bmcb_handler);
	input_unregister_device(v_kbd);
	pr_info("bring_my_caps_back: driver scaricato.\n");
}

module_init(bmcb_init);
module_exit(bmcb_exit);

