################################################################################
#
# rpi-eeprom
#
################################################################################

# Commit version 27/11/2024
RPI_EEPROM_VERSION = 9621ef6a92ac3d6fd447b67b543e82587f5e0d16
RPI_EEPROM_SITE = $(call github,raspberrypi,rpi-eeprom,$(RPI_EEPROM_VERSION))
RPI_EEPROM_LICENSE = BSD-3-Clause
RPI_EEPROM_LICENSE_FILES = LICENCE
RPI_EEPROM_INSTALL_STAGING = YES

define RPI_EEPROM_INSTALL_TARGET_CMDS
	$(INSTALL) -D -m 0544 $(@D)/rpi-eeprom-update-default $(TARGET_DIR)/etc/default/rpi-eeprom-update
	$(INSTALL) -D -m 0755 $(@D)/rpi-eeprom-config $(TARGET_DIR)/usr/bin
	$(INSTALL) -D -m 0755 $(@D)/rpi-eeprom-digest $(TARGET_DIR)/usr/bin
	$(INSTALL) -D -m 0755 $(@D)/rpi-eeprom-update $(TARGET_DIR)/usr/bin
	$(INSTALL) -D -m 0744 $(RPI_EEPROM_PKGDIR)/S01rpieeprom $(TARGET_DIR)/etc/init.d/
endef

ifeq ($(BR2_PACKAGE_RECALBOX_TARGET_RPI5_64),y)
RPI_EEPROM_INSTALL_TARGET_CMDS += && $(INSTALL) -d $(TARGET_DIR)/lib/firmware/raspberrypi/bootloader/ && cp -r $(@D)/firmware-2712/* $(TARGET_DIR)/lib/firmware/raspberrypi/bootloader/
# Specific firmware untill eeprom version > 2024-12-07 is set to default
RPI_EEPROM_INSTALL_TARGET_CMDS += && $(INSTALL) -d $(TARGET_DIR)/lib/firmware/raspberrypi/bootloader/ && cp $(@D)/firmware-2712/latest/pieeprom-2024-11-27.bin $(TARGET_DIR)/lib/firmware/raspberrypi/bootloader/default/pieeprom-2024-11-27.bin
endif

ifeq ($(BR2_PACKAGE_RECALBOX_TARGET_RPI4_64),y)
RPI_EEPROM_INSTALL_TARGET_CMDS += && $(INSTALL) -d $(TARGET_DIR)/lib/firmware/raspberrypi/bootloader/ && cp -r $(@D)/firmware-2711/* $(TARGET_DIR)/lib/firmware/raspberrypi/bootloader/
endif

$(eval $(generic-package))
