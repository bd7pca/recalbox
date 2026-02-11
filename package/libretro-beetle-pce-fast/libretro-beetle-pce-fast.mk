################################################################################
#
# BEETLE_PCE_FAST
#
################################################################################

# Commit of 2025/11/14
LIBRETRO_BEETLE_PCE_FAST_VERSION = 7e9b257b8a591cb7e00f9e55371edba19db9799c
LIBRETRO_BEETLE_PCE_FAST_SITE = $(call github,libretro,beetle-pce-fast-libretro,$(LIBRETRO_BEETLE_PCE_FAST_VERSION))
LIBRETRO_BEETLE_PCE_FAST_LICENSE = GPL-2.0
LIBRETRO_BEETLE_PCE_FAST_LICENSE_FILES = COPYING

define LIBRETRO_BEETLE_PCE_FAST_BUILD_CMDS
	$(SED) "s|-O2|-O3|g" $(@D)/Makefile
	CFLAGS="$(TARGET_CFLAGS) $(COMPILER_COMMONS_CFLAGS_SO)" \
		CXXFLAGS="$(TARGET_CXXFLAGS) $(COMPILER_COMMONS_CXXFLAGS_SO)" \
		LDFLAGS="$(TARGET_LDFLAGS) $(COMPILER_COMMONS_LDFLAGS_SO)" \
		$(MAKE) CXX="$(TARGET_CXX)" CC="$(TARGET_CC)" -C $(@D) platform="$(RETROARCH_LIBRETRO_BOARD)" \
		GIT_VERSION="$(shell echo $(LIBRETRO_BEETLE_PCE_FAST_VERSION) | cut -c 1-8)"
endef

define LIBRETRO_BEETLE_PCE_FAST_INSTALL_TARGET_CMDS
	$(INSTALL) -D $(@D)/mednafen_pce_fast_libretro.so \
		$(TARGET_DIR)/usr/lib/libretro/mednafen_pce_fast_libretro.so
	mkdir -p $(TARGET_DIR)/recalbox/share_upgrade/bios/pcengine
	mkdir -p $(TARGET_DIR)/recalbox/share_upgrade/bios/pcenginecd
endef

$(eval $(generic-package))
