################################################################################
#
# VITAVOYAGER
#
################################################################################

# Commit of 2020/01/02
LIBRETRO_VITAVOYAGER_VERSION = 58b70dd7ea891c2e8ddc37d03a5d58116b0ea118
LIBRETRO_VITAVOYAGER_SITE = $(call github,libretro,vitaVoyager,$(LIBRETRO_VITAVOYAGER_VERSION))
LIBRETRO_VITAVOYAGER_LICENSE = GPL-2.0
LIBRETRO_VITAVOYAGER_LICENSE_FILES = COPYING.txt

# Required from GCC14
LIBRETRO_VITAVOYAGER_GCC14_OPTIONS = -Wno-implicit-int -Wno-implicit-function-declaration -Wno-incompatible-pointer-types -Wl,--allow-multiple-definition

define LIBRETRO_VITAVOYAGER_BUILD_CMDS
	$(SED) "s|-O2|-O3|g" $(@D)/Makefile
	CFLAGS="$(TARGET_CFLAGS) $(COMPILER_COMMONS_CFLAGS_SO) $(LIBRETRO_VITAVOYAGER_GCC14_OPTIONS)" \
		CXXFLAGS="$(TARGET_CXXFLAGS) $(COMPILER_COMMONS_CXXFLAGS_SO) $(LIBRETRO_VITAVOYAGER_GCC14_OPTIONS)" \
		LDFLAGS="$(TARGET_LDFLAGS) $(COMPILER_COMMONS_LDFLAGS_SO) $(LIBRETRO_VITAVOYAGER_GCC14_OPTIONS)" \
		$(MAKE) CXX="$(TARGET_CXX)" CC="$(TARGET_CC)" -C $(@D) -f Makefile platform="$(RETROARCH_LIBRETRO_PLATFORM)" \
		GIT_VERSION=" $(shell echo $(LIBRETRO_VITAVOYAGER_VERSION) | cut -c 1-8)"
endef

define LIBRETRO_VITAVOYAGER_INSTALL_TARGET_CMDS
	$(INSTALL) -D $(@D)/vitavoyager_libretro.so \
		$(TARGET_DIR)/usr/lib/libretro/vitavoyager_libretro.so
	mkdir -p "$(TARGET_DIR)/recalbox/share_upgrade/roms/ports/Star Trek Voyager"
	cp -R $(@D)/data/voyager/baseEF "$(TARGET_DIR)/recalbox/share_upgrade/roms/ports/Star Trek Voyager"
	mkdir -p "$(TARGET_DIR)/recalbox/share_upgrade/roms/ports/Star Trek Voyager/baseEF/scripts"
endef

$(eval $(generic-package))
