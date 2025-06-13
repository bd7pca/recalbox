################################################################################
#
# VECX
#
################################################################################

# Commit of 2025/04/12
LIBRETRO_VECX_VERSION = 841229a6a81a0461d08af6488f252dcec5266c6a
LIBRETRO_VECX_SITE = $(call github,libretro,libretro-vecx,$(LIBRETRO_VECX_VERSION))
LIBRETRO_VECX_LICENSE = GPL-3.0
LIBRETRO_VECX_LICENSE_FILES = LICENSE.md

ifeq ($(BR2_x86_64)$(BR2_i386),y)
LIBRETRO_VECX_GLES = 0
else
LIBRETRO_VECX_GLES = 1
endif

define LIBRETRO_VECX_BUILD_CMDS
	$(SED) "s|-O2|-O3|g" $(@D)/Makefile
	CFLAGS="$(TARGET_CFLAGS) $(COMPILER_COMMONS_CFLAGS_SO)" \
		CXXFLAGS="$(TARGET_CXXFLAGS) $(COMPILER_COMMONS_CXXFLAGS_SO)" \
		LDFLAGS="$(TARGET_LDFLAGS) $(COMPILER_COMMONS_LDFLAGS_SO)" \
		$(MAKE) CXX="$(TARGET_CXX)" CC="$(TARGET_CC)" -C $(@D)/ -f Makefile.libretro platform="unix" HAS_GLES=$(LIBRETRO_VECX_GLES) \
		GIT_VERSION="$(shell echo $(LIBRETRO_VECX_VERSION) | cut -c 1-8)"
endef

define LIBRETRO_VECX_INSTALL_TARGET_CMDS
	$(INSTALL) -D $(@D)/vecx_libretro.so \
		$(TARGET_DIR)/usr/lib/libretro/vecx_libretro.so
endef

$(eval $(generic-package))
