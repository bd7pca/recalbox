################################################################################
#
# FMSX
#
################################################################################

# Commit of 2025/07/31
LIBRETRO_FMSX_VERSION = fbe4dfc4c3e3f7eb27089def3d663a905b181845
LIBRETRO_FMSX_SITE = $(call github,libretro,fmsx-libretro,$(LIBRETRO_FMSX_VERSION))
LIBRETRO_FMSX_LICENSE = COPYRIGHT
LIBRETRO_FMSX_LICENSE_FILES = LICENSE
LIBRETRO_FMSX_NON_COMMERCIAL = y

define LIBRETRO_FMSX_BUILD_CMDS
	$(SED) "s|-O2|-O3|g" $(@D)/Makefile
	CFLAGS="$(TARGET_CFLAGS) $(COMPILER_COMMONS_CFLAGS_SO)" \
		CXXFLAGS="$(TARGET_CXXFLAGS) $(COMPILER_COMMONS_CXXFLAGS_SO)" \
		LDFLAGS="$(TARGET_LDFLAGS) $(COMPILER_COMMONS_LDFLAGS_SO)" \
		$(MAKE) CXX="$(TARGET_CXX)" CC="$(TARGET_CC)" -C $(@D) platform="$(RETROARCH_LIBRETRO_PLATFORM)" PLATFORM_DEFINES="$(TARGET_CFLAGS) $(COMPILER_COMMONS_CFLAGS_SO)" \
		GIT_VERSION="$(shell echo $(LIBRETRO_FMSX_VERSION) | cut -c 1-8)"
endef

define LIBRETRO_FMSX_INSTALL_TARGET_CMDS
	$(INSTALL) -D $(@D)/fmsx_libretro.so \
		$(TARGET_DIR)/usr/lib/libretro/fmsx_libretro.so
	# Copy required ROM images
	mkdir -p $(TARGET_DIR)/recalbox/share_upgrade/bios/msx
	cp -R $(@D)/fMSX/ROMs/* $(TARGET_DIR)/recalbox/share_upgrade/bios/msx
endef

$(eval $(generic-package))
