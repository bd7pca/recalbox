#include <linux/module.h>
#include <linux/init.h>
#include <linux/of.h>
#include <linux/dev_printk.h>
#include <linux/i2c.h>
#include <linux/proc_fs.h>
#include <linux/delay.h>
#include "./firmware.h"
#include "./firmware-proto.h"

static struct proc_dir_entry * proc_file;
static struct i2c_client *card_client;



enum DataType {
    Byte,
    Word,
};

// Command Lists
#define VERSION_COMMAND             (0x01)
#define PLUGGED_COMMAND             (0x10)
#define SEAZON_COMMAND              (0x11)
#define ID_COMMAND                  (0x12)
#define REVERSED_COMMAND            (0x13)
#define SPECIFIC_COMMAND            (0x14)
#define OPENCARDPOWER_COMMAND       (0x20)
#define REBOOT_BOOTMODE             (0x15)
#define UPGRADE_COMMAND             (0x16)
#define UPGRADE_DONE                (0x17)
#define FIRMWARE_VERSION_COMMAND    (0x18)
#define REBOOT_ON_MISSING_COMMANDS  (0x19)

static int cardreader_read(int command, enum DataType dtype)
{
  int res;
  for(int loop = 3; --loop >= 0;){
    if (dtype == Byte)
      res = i2c_smbus_read_byte_data(card_client, command);
    else
      res = i2c_smbus_read_word_data(card_client, command);
    if(res < 0) {
      printk(KERN_INFO "recalbox-card-reader: Unable to communicate with card reader, retrying: %d\n", loop);
      usleep_range(20000, 40000);
    } else {
      break;
    }
  }
  return res;
}

static ssize_t cardreader_read_and_show(char *buf, char * name, int command, enum DataType dtype, bool booleanize)
{
  int res = cardreader_read(command, dtype);
  if(booleanize)
    return sysfs_emit(buf, "%s", res <= 0 ? "false" : "true");
  return sysfs_emit(buf, "%d", res);
}

static ssize_t cardreader_available_show(struct kobject *kobj, struct kobj_attribute *attr, char *buf)
{
  return cardreader_read_and_show(buf, "cardreader_available_show", 0x01, Byte, true);
}

static ssize_t cardreader_plugged_show(struct kobject *kobj, struct kobj_attribute *attr, char *buf)
{
  return cardreader_read_and_show(buf, "cardreader_plugged_show", 0x10, Byte, true);
}

static ssize_t cardreader_seazon_show(struct kobject *kobj, struct kobj_attribute *attr, char *buf)
{
  return cardreader_read_and_show(buf, "cardreader_seazon_show", 0x11, Byte, false);
}
static ssize_t cardreader_id_show(struct kobject *kobj, struct kobj_attribute *attr, char *buf)
{
  return cardreader_read_and_show(buf, "cardreader_id_show", 0x12, Word, false);
}

static ssize_t cardreader_reversed_show(struct kobject *kobj, struct kobj_attribute *attr, char *buf)
{
  return cardreader_read_and_show(buf, "cardreader_reversed_show", 0x13, Byte, false);
}

static ssize_t cardreader_specific_show(struct kobject *kobj, struct kobj_attribute *attr, char *buf)
{
  return cardreader_read_and_show(buf, "cardreader_specific_show", 0x14, Byte, false);
}

static ssize_t cardreader_uuid_show(struct kobject *kobj, struct kobj_attribute *attr, char *buf)
{
  int seazon = cardreader_read(0x11, Byte);
  int id = cardreader_read(0x12, Word);
  if(id < 0 || seazon < 0) {
      printk(KERN_INFO "recalbox-card-reader: cardreader_uuid_show: Unable to communicate with card reader, error %d %d\n", id, seazon);
      return sysfs_emit(buf, "%d", -1);
  }
  id = (id & 0xFFF) | seazon << 16;
  return sysfs_emit(buf, "%d", id);
}

static struct kobj_attribute available_attr = __ATTR(available, 0444, cardreader_available_show, NULL);
static struct kobj_attribute plugged_attr = __ATTR(plugged, 0444, cardreader_plugged_show, NULL);
static struct kobj_attribute seazon_attr = __ATTR(season, 0444, cardreader_seazon_show, NULL);
static struct kobj_attribute id_attr = __ATTR(id, 0444, cardreader_id_show, NULL);
static struct kobj_attribute reversed_attr = __ATTR(reversed, 0444, cardreader_reversed_show, NULL);
static struct kobj_attribute specific_attr = __ATTR(specific, 0444, cardreader_specific_show, NULL);
static struct kobj_attribute uuid_attr = __ATTR(uuid, 0444, cardreader_uuid_show, NULL);
static struct kobject *cardreader_kobj;

#define CHUNK_SIZE 4096
static int cardreader_update_firmware(void *idx) {
  unsigned char buf[CHUNK_SIZE + 2] = {};
  int err = 0;

  int hw_version = i2c_smbus_read_byte_data(card_client, VERSION_COMMAND);
  if(hw_version < 0) {
    dev_warn(&card_client->dev, "Unable to get hardware version on card reader reader. Must be a proto.\n");
    return 0;
  }
  unsigned int firmware_len = hw_version == 1 ? recalbox_card_reader_proto_bin_len : recalbox_card_reader_bin_len;
  unsigned char * firmware_bin = hw_version == 1 ? recalbox_card_reader_proto_bin : recalbox_card_reader_bin;

  int chunks = firmware_len / CHUNK_SIZE + 1;
  dev_err(&card_client->dev, "Will send new firmware of %d bytes over %d chunks.\n", firmware_len, chunks );
  for(int chunk = 0; chunk < chunks; chunk++){
    int to_copy = firmware_len - chunk * CHUNK_SIZE > CHUNK_SIZE ? CHUNK_SIZE : firmware_len - chunk * CHUNK_SIZE;
    buf[0] = UPGRADE_COMMAND;
    buf[1] = chunk;
    memcpy(buf +2, firmware_bin + chunk * CHUNK_SIZE, CHUNK_SIZE);
    err = i2c_master_send(card_client, buf, to_copy+2);
    if(err < 0) {
      dev_err(&card_client->dev, "Unable to upgrade card reader.\n");
      break;
    }
    usleep_range(50000, 80000);
  }
  dev_err(&card_client->dev, "New firmware sent, sending UPGRADE_DONE command.\n");
  buf[0] = UPGRADE_DONE;
  err = i2c_master_send(card_client, buf, 1);
  if(err < 0) {
    dev_err(&card_client->dev, "Unable to finish upgrade on card reader.\n");
  }
  return 0;
}

struct task_struct *update_t;


static int cardreader_probe(struct i2c_client *client) {
  dev_info(&client->dev, "Welcome to Recalbox card Reader.\n");
  int err = 0;
  cardreader_kobj = kobject_create_and_add("recalbox-card-reader", kernel_kobj);
  if(!cardreader_kobj) {
    dev_err(&client->dev, "unable to create /sys/kernel/recalbox-card-reader\n");
  } else {
    if(sysfs_create_file(cardreader_kobj, &available_attr.attr)) {
      dev_err(&client->dev, "unable to create /sys/kernel/recalbox-card-reader/available\n");
      kobject_put(cardreader_kobj);
      return 1;
    }
    if(sysfs_create_file(cardreader_kobj, &plugged_attr.attr)) {
      dev_err(&client->dev, "unable to create /sys/kernel/recalbox-card-reader/plugged\n");
      kobject_put(cardreader_kobj);
      return 1;
    }
    if(sysfs_create_file(cardreader_kobj, &seazon_attr.attr)) {
      dev_err(&client->dev, "unable to create /sys/kernel/recalbox-card-reader/season\n");
      kobject_put(cardreader_kobj);
      return 1;
    }
    if(sysfs_create_file(cardreader_kobj, &id_attr.attr)) {
      dev_err(&client->dev, "unable to create /sys/kernel/recalbox-card-reader/id\n");
      kobject_put(cardreader_kobj);
      return 1;
    }
    if(sysfs_create_file(cardreader_kobj, &reversed_attr.attr)) {
      dev_err(&client->dev, "unable to create /sys/kernel/recalbox-card-reader/reversed\n");
      kobject_put(cardreader_kobj);
      return 1;
    }
    if(sysfs_create_file(cardreader_kobj, &specific_attr.attr)) {
      dev_err(&client->dev, "unable to create /sys/kernel/recalbox-card-reader/specific\n");
      kobject_put(cardreader_kobj);
      return 1;
    }
    if(sysfs_create_file(cardreader_kobj, &uuid_attr.attr)) {
      dev_err(&client->dev, "unable to create /sys/kernel/recalbox-card-reader/uuid\n");
      kobject_put(cardreader_kobj);
      return 1;
    }
  }
  dev_info(&client->dev, "Card Reader is ready.\n");

  card_client = client;

  int hw_version = i2c_smbus_read_byte_data(card_client, VERSION_COMMAND);
  if(hw_version < 0) {
    dev_info(&client->dev, "Unable to get hardware version on card reader reader.\n");
    return 0;
  }
  dev_info(&client->dev, "Card Reader hardware version: %d%s\n", hw_version, hw_version == 1 ? " - Proto" : "");

  int firmware_to_check = hw_version == 1 ? recalbox_card_reader_proto_bin_version : recalbox_card_reader_bin_version;

  int firmare_version = i2c_smbus_read_byte_data(card_client, FIRMWARE_VERSION_COMMAND);
  if(firmare_version < 0) {
    dev_info(&client->dev, "Unable to get firmware version on card reader reader. Must be a proto.\n");
    return 0;
  }

  int idx = 0;
  dev_info(&client->dev, "card reader version: %d, module version: %u\n", firmare_version, firmware_to_check);
  if(firmare_version < firmware_to_check){
    update_t = kthread_create(cardreader_update_firmware, &idx, "kthread_cardreader_update_firmware");
    if (update_t != NULL) {
      wake_up_process(update_t);
      dev_info(&client->dev, "starting update thread!\n");
    } else {
      dev_warn(&client->dev, "unable to start update thread!\n");
    }
  } else {
    dev_info(&client->dev, "switching card reader mode to reboot on broken link\n");
    i2c_smbus_read_byte_data(card_client, REBOOT_ON_MISSING_COMMANDS);
  }

  return 0;
}

static void cardreader_remove(struct i2c_client *client) {
  printk(KERN_INFO "recalbox-card-reader: Removing card Reader\n");
  if(cardreader_kobj){
    sysfs_remove_file(cardreader_kobj, &plugged_attr.attr);
    kobject_put(cardreader_kobj);
  }
}

static const struct of_device_id cardreader_match[] = {
  {.compatible = "recalbox,card-reader"},
  {},
};

MODULE_DEVICE_TABLE(of, cardreader_match);

static const struct i2c_device_id cardreader_id[] = {
  {"recalbox-card-reader", 0},
  {}};

MODULE_DEVICE_TABLE(i2c, cardreader_id);

static struct i2c_driver cardreader_driver = {
  .probe  = cardreader_probe,
  .remove = cardreader_remove,
  .id_table = cardreader_id,
  .driver = {
    .name        = "recalbox-card-reader",
    .of_match_table    = cardreader_match,
  },
};

module_i2c_driver(cardreader_driver);

MODULE_LICENSE("GPL");
MODULE_DESCRIPTION("RECALBOX CARD READER Driver");
MODULE_AUTHOR("digitalLumberjack@recalbox.com");
