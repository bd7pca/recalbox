################################################################################
#
# NESTOPIA
#
################################################################################

# Commit of 2025/11/08
LIBRETRO_NESTOPIA_VERSION = 5deada54077fae87e2873f5ad9ef77e3ab7af5e1
LIBRETRO_NESTOPIA_SITE = $(call github,libretro,nestopia,$(LIBRETRO_NESTOPIA_VERSION))
LIBRETRO_NESTOPIA_LICENSE = GPL-2.0
LIBRETRO_NESTOPIA_LICENSE_FILES = COPYING

ifeq ($(BR2_PACKAGE_RECALBOX_TARGET_RPI4_64),y)
LIBRETRO_NESTOPIA_BOARD = unix
else
LIBRETRO_NESTOPIA_BOARD = $(RETROARCH_LIBRETRO_BOARD)
endif

define LIBRETRO_NESTOPIA_BUILD_CMDS
	$(SED) "s|-O2|-O3|g" $(@D)/libretro/Makefile
	CFLAGS="$(TARGET_CFLAGS) $(COMPILER_COMMONS_CFLAGS_SO)" \
		CXXFLAGS="$(TARGET_CXXFLAGS) $(COMPILER_COMMONS_CXXFLAGS_SO)" \
		LDFLAGS="$(TARGET_LDFLAGS) $(COMPILER_COMMONS_LDFLAGS_SO)" \
		$(MAKE) CXX="$(TARGET_CXX)" CC="$(TARGET_CC)" -C $(@D)/libretro/ platform="$(LIBRETRO_NESTOPIA_BOARD)" \
		GIT_VERSION="$(shell echo $(LIBRETRO_NESTOPIA_VERSION) | cut -c 1-8)"
endef

define LIBRETRO_NESTOPIA_INSTALL_TARGET_CMDS
	$(INSTALL) -D $(@D)/libretro/nestopia_libretro.so \
		$(TARGET_DIR)/usr/lib/libretro/nestopia_libretro.so
	# NstDatabase needed for proper emulation (backed into the core)
	# cp $(@D)/NstDatabase.xml $(TARGET_DIR)/recalbox/share_upgrade/bios
	mkdir -p $(TARGET_DIR)/recalbox/share_upgrade/bios/fds
endef

$(eval $(generic-package))
