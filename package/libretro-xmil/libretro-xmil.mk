################################################################################
#
# XMIL
#
################################################################################

# Commit of 2024/10/21
LIBRETRO_XMIL_VERSION = 6a52dc21a5ff106137670bb600ab2ce3fcebeb1b
LIBRETRO_XMIL_SITE = $(call github,libretro,xmil-libretro,$(LIBRETRO_XMIL_VERSION))
LIBRETRO_XMIL_LICENSE = BSD-3-Clause
LIBRETRO_XMIL_LICENSE_FILES = LICENSE

define LIBRETRO_XMIL_BUILD_CMDS
	$(SED) "s|--export-all-symbols||g" $(@D)/libretro/Makefile.libretro
	$(SED) "s|-O2|-O3|g" $(@D)/libretro/Makefile.libretro
	CFLAGS="$(TARGET_CFLAGS) $(COMPILER_COMMONS_CFLAGS_SO)" \
		CXXFLAGS="$(TARGET_CXXFLAGS) $(COMPILER_COMMONS_CXXFLAGS_SO)" \
		LDFLAGS="$(TARGET_LDFLAGS) $(COMPILER_COMMONS_LDFLAGS_SO)" \
		$(MAKE) CXX="$(TARGET_CXX)" CC="$(TARGET_CC)" -C $(@D)/libretro/ -f Makefile.libretro platform="unix" \
		GIT_VERSION="$(shell echo $(LIBRETRO_XMIL_VERSION) | cut -c 1-8)"
endef

define LIBRETRO_XMIL_INSTALL_TARGET_CMDS
	$(INSTALL) -D $(@D)/libretro/x1_libretro.so \
		$(TARGET_DIR)/usr/lib/libretro/x1_libretro.so
	mkdir -p $(TARGET_DIR)/recalbox/share_upgrade/bios/xmil
endef

$(eval $(generic-package))
