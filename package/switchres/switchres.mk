################################################################################
#
# switchres
#
################################################################################

SWITCHRES_VERSION = 2.2.1
SWITCHRES_SITE = $(call github,antonioginer,switchres,v$(SWITCHRES_VERSION))
SWITCHRES_LICENSE = GPL2
SWITCHRES_DEPENDENCIES = libdrm host-dos2unix
SWITCHRES_INSTALL_STAGING = YES

define SWITCHRES_BUILD_CMDS
	# Cross-compile standalone and libswitchres
	cd $(@D) && \
	PATH="$(HOST_DIR)/bin:$$PATH" \
	CC="$(TARGET_CC)" \
	CXX="$(TARGET_CXX)" \
	PREFIX="$(STAGING_DIR)/usr" \
	PKG_CONFIG_PATH="$(STAGING_DIR)/usr/lib/pkgconfig" \
	CPPFLAGS="-I$(STAGING_DIR)/usr/include -I$(STAGING_DIR)/usr/include/libdrm" \
	$(MAKE) all grid
endef

define SWITCHRES_INSTALL_STAGING_CMDS
	cd $(@D) && \
	PATH="$(HOST_DIR)/bin:$$PATH" \
	CC="$(TARGET_CC)" \
	CXX="$(TARGET_CXX)" \
	BASE_DIR="" \
	PREFIX="$(STAGING_DIR)/usr" \
	PKG_CONFIG_PATH="$(STAGING_DIR)/usr/lib/pkgconfig" \
	$(MAKE) install
endef

define SWITCHRES_INSTALL_TARGET_CMDS
	$(INSTALL) -D -m 0644 $(@D)/libswitchres.so.$(SWITCHRES_VERSION) \
	    $(TARGET_DIR)/usr/lib/libswitchres.so.$(SWITCHRES_VERSION)
	ln -sf $(TARGET_DIR)/usr/lib/libswitchres.so.$(SWITCHRES_VERSION) \
	    $(TARGET_DIR)/usr/lib/libswitchres.so.2
	ln -sf $(TARGET_DIR)/usr/lib/libswitchres.so.2 \
	    $(TARGET_DIR)/usr/lib/libswitchres.so
endef

$(eval $(generic-package))
