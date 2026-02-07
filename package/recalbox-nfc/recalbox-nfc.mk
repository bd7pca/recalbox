################################################################################
#
# RECALBOX_NFC
#
################################################################################

RECALBOX_NFC_VERSION = custom
RECALBOX_NFC_SITE = $(BR2_EXTERNAL_RECALBOX_PATH)/projects/recalnfc
RECALBOX_NFC_SITE_METHOD = local
RECALBOX_NFC_DEPENDENCIES = pcsc-lite ccid 
RECALBOX_NFC_LICENSE = MIT

RECALBOX_NFC_BUILD_GO = NO

define RECALBOX_NFC_BUILD_CMDS
	cd $(@D) && \
	$(HOST_GO_TARGET_ENV) \
	$(GO_BIN) build \
		-trimpath \
		-buildvcs=false \
		-mod=readonly \
		-o bin/recalbox-nfc \
		.
endef

define RECALBOX_NFC_INSTALL_TARGET_CMDS
	$(INSTALL) -D -m 0755 $(@D)/bin/recalbox-nfc $(TARGET_DIR)/usr/bin/recalbox-nfc
	$(INSTALL) -D -m 0755 $(@D)/S98pcscd $(TARGET_DIR)/etc/init.d/S98pcscd
	$(INSTALL) -D -m 0755 $(@D)/S99recalnfc $(TARGET_DIR)/etc/init.d/S99recalnfc
endef

$(eval $(golang-package))
