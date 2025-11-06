################################################################################
#
# steamlink
#
################################################################################

STEAMLINK_VERSION = 1.3.18.291
STEAMLINK_SITE = $(STEAMLINK_PKGDIR)/src
STEAMLINK_SITE_METHOD=file
STEAMLINK_LICENSE = Commercial

define STEAMLINK_COPY_CMDS
	$(INSTALL) -D -m 0755 $(@D)/bin/shell $(TARGET_DIR)/usr/bin/steamlink
	mkdir -p $(TARGET_DIR)/usr/share/steamlink
	cp -r $(@D)/libs $(TARGET_DIR)/usr/share/steamlink
	cp -r $(@D)/Qt-5.14.1 $(TARGET_DIR)/usr/share/steamlink
endef

STEAMLINK_INSTALL_TARGET_CMDS += $(STEAMLINK_COPY_CMDS)

$(eval $(generic-package))
