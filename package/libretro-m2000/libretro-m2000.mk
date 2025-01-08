################################################################################
#
# P2000T
#
################################################################################

#Commit version 2025/07/21
LIBRETRO_M2000_VERSION = a81b74cf210878a4292d39aac15d98fb9a371d79
LIBRETRO_M2000_SITE = $(call github,p2000t,M2000,$(LIBRETRO_M2000_VERSION))
LIBRETRO_M2000_LICENSE = GPL-3.0
LIBRETRO_M2000_LICENSE_FILES = LICENSE

define LIBRETRO_M2000_BUILD_CMDS
	$(SED) "s|-O2|-O3|g" $(@D)/src/libretro/Makefile
		CFLAGS="$(TARGET_CFLAGS) $(COMPILER_COMMONS_CFLAGS_SO)" \
		CXXFLAGS="$(TARGET_CXXFLAGS) $(COMPILER_COMMONS_CXXFLAGS_SO)" \
		LDFLAGS="$(TARGET_LDFLAGS) $(COMPILER_COMMONS_LDFLAGS_SO)" \
		$(MAKE) CXX="$(TARGET_CXX)" CC="$(TARGET_CC)" -C $(@D)/src/libretro -f Makefile platform="$(RETROARCH_LIBRETRO_PLATFORM)"
endef

define LIBRETRO_M2000_INSTALL_TARGET_CMDS
	$(INSTALL) -D $(@D)/src/libretro/m2000_libretro.so \
		$(TARGET_DIR)/usr/lib/libretro/m2000_libretro.so
endef

$(eval $(generic-package))
