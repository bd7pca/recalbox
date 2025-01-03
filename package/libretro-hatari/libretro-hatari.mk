################################################################################
#
# HATARI
#
################################################################################

LIBRETRO_HATARI_VERSION = e8187a7be75ff1c547cdcef214a8da26847561c1
LIBRETRO_HATARI_SITE = https://github.com/bbbradsmith/hatariB.git
LIBRETRO_HATARI_LICENSE = GPL-2.0
# Non commercial because of libcapsimage dependency
LIBRETRO_HATARI_NON_COMMERCIAL = y
LIBRETRO_HATARI_SITE_METHOD = git
LIBRETRO_HATARI_DEPENDENCIES = libcapsimage sdl2 libzlib host-cmake

LIBRETRO_HATARI_BUILD_OPTS += CMAKE=$(HOST_DIR)/bin/cmake

LIBRETRO_HATARI_CONF_ENV += SDL2_INCLUDE="$(STAGING_DIR)/usr/include/SDL2" \
	SDL2_LIB="$(STAGING_DIR)/usr/lib" \
	SDL2_LINK="$(STAGING_DIR)/usr/lib/libSDL2.so" \
	ZLIB_INCLUDE="$(STAGING_DIR)/usr/include" \
	ZLIB_LIB="$(STAGING_DIR)/usr/lib" \
	ZLIB_LINK="$(STAGING_DIR)/usr/lib/libz.so"

define LIBRETRO_HATARI_BUILD_CMDS
	CFLAGS="$(TARGET_CFLAGS) $(LIBRETRO_HATARI_COMPILER_COMMONS_CFLAGS) $(LIBRETRO_HATARI_CAPSIMAGE_FLAGS)" \
		CXXFLAGS="$(TARGET_CXXFLAGS) $(LIBRETRO_HATARI_COMPILER_COMMONS_CXXFLAGS) $(LIBRETRO_HATARI_CAPSIMAGE_FLAGS)" \
		LDFLAGS="$(TARGET_LDFLAGS) $(LIBRETRO_HATARI_COMPILER_COMMONS_LDFLAGS) $(LIBRETRO_HATARI_CAPSIMAGE_FLAGS)" \
		ASFLAGS="$(TARGET_ASFLAGS)" PLATFLAGS="$(TARGET_PLATFLAGS)" SHARED="$(TARGET_SHARED)" \
		$(MAKE) CXX="$(TARGET_CXX)" CC="$(TARGET_CC)" -C $(@D)/ -f makefile platform="$(RETROARCH_LIBRETRO_PLATFORM)" $(LIBRETRO_HATARI_BUILD_OPTS) $(LIBRETRO_HATARI_CONF_ENV)
endef

define LIBRETRO_HATARI_INSTALL_TARGET_CMDS
	$(INSTALL) -D $(@D)/build/hatarib.so \
		$(TARGET_DIR)/usr/lib/libretro/hatari_libretro.so
endef

$(eval $(generic-package))
