################################################################################
#
# GEARLYNX
#
################################################################################

# Commit of 2025/10/05
LIBRETRO_GEARLYNX_VERSION = c823860d571d50bf5c01f1120d88b2cfab977cc4
LIBRETRO_GEARLYNX_SITE = $(call github,drhelius,Gearlynx,$(LIBRETRO_GEARLYNX_VERSION))
LIBRETRO_GEARLYNX_LICENSE = GPL-3.0
LIBRETRO_GEARLYNX_LICENSE_FILES = LICENSE
LIBRETRO_GEARLYNX_NON_COMMERCIAL = NO

define LIBRETRO_GEARLYNX_BUILD_CMDS
	$(SED) "s|-O2|-O3|g" $(@D)/platforms/libretro/Makefile
	CFLAGS="$(TARGET_CFLAGS) $(COMPILER_COMMONS_CFLAGS_SO)" \
		CXXFLAGS="$(TARGET_CXXFLAGS) $(COMPILER_COMMONS_CXXFLAGS_SO)" \
		LDFLAGS="$(TARGET_LDFLAGS) $(COMPILER_COMMONS_LDFLAGS_SO)" \
		$(MAKE) CXX="$(TARGET_CXX)" CC="$(TARGET_CC)" -C $(@D)/platforms/libretro -f Makefile platform="unix"
endef

define LIBRETRO_GEARLYNX_INSTALL_TARGET_CMDS
	$(INSTALL) -D $(@D)/platforms/libretro/gearlynx_libretro.so \
		$(TARGET_DIR)/usr/lib/libretro/gearlynx_libretro.so
endef

$(eval $(generic-package))
