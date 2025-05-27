################################################################################
#
# MESEN_S
#
################################################################################

# Commit of 2024/10/21
LIBRETRO_MESEN_S_VERSION = d4fca31a6004041d99b02199688f84c009c55967
LIBRETRO_MESEN_S_SITE = $(call github,libretro,Mesen-S,$(LIBRETRO_MESEN_S_VERSION))
LIBRETRO_MESEN_S_LICENSE = GPL-3.0
LIBRETRO_MESEN_S_LICENSE_FILES = LICENSE

define LIBRETRO_MESEN_S_BUILD_CMDS
	$(SED) "s|-O2|-O3|g" $(@D)/Libretro/Makefile
	CFLAGS="$(TARGET_CFLAGS) $(COMPILER_COMMONS_CFLAGS_SO)" \
		CXXFLAGS="$(TARGET_CXXFLAGS) $(COMPILER_COMMONS_CXXFLAGS_SO)" \
		LDFLAGS="$(TARGET_LDFLAGS) $(COMPILER_COMMONS_LDFLAGS_SO)" \
		$(MAKE) CXX="$(TARGET_CXX)" CC="$(TARGET_CC)" -C $(@D)/Libretro -f Makefile platform="unix" \
		GIT_VERSION="$(shell echo $(LIBRETRO_MESEN_S_VERSION) | cut -c 1-8)"
endef

define LIBRETRO_MESEN_S_INSTALL_TARGET_CMDS
	$(INSTALL) -D $(@D)/Libretro/mesen-s_libretro.so \
		$(TARGET_DIR)/usr/lib/libretro/mesen_s_libretro.so
	mkdir -p $(TARGET_DIR)/recalbox/share_upgrade/bios/gb
	mkdir -p $(TARGET_DIR)/recalbox/share_upgrade/bios/gbc
	mkdir -p $(TARGET_DIR)/recalbox/share_upgrade/bios/sgb
	mkdir -p $(TARGET_DIR)/recalbox/share_upgrade/bios/satellaview
	mkdir -p $(TARGET_DIR)/recalbox/share_upgrade/bios/sufami
endef

$(eval $(generic-package))
