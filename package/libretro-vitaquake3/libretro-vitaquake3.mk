################################################################################
#
# VITAQUAKE3
#
################################################################################

# Commit of 2025/12/01
LIBRETRO_VITAQUAKE3_VERSION = 198e9959e2d5b692a592aa6fd7537e9a00869c42
LIBRETRO_VITAQUAKE3_SITE = $(call github,libretro,vitaquake3,$(LIBRETRO_VITAQUAKE3_VERSION))
LIBRETRO_VITAQUAKE3_LICENSE = GPL-2.0
LIBRETRO_VITAQUAKE3_LICENSE_FILES = COPYING.txt

# Required from GCC14
LIBRETRO_VITAQUAKE3_GCC14_OPTIONS = -Wno-implicit-function-declaration -Wno-incompatible-pointer-types -Wno-implicit-int

define LIBRETRO_VITAQUAKE3_BUILD_CMDS
	$(SED) "s|-O2|-O3|g" $(@D)/Makefile
	CFLAGS="$(TARGET_CFLAGS) $(COMPILER_COMMONS_CFLAGS_SO) $(LIBRETRO_VITAQUAKE3_GCC14_OPTIONS)" \
		CXXFLAGS="$(TARGET_CXXFLAGS) $(COMPILER_COMMONS_CXXFLAGS_SO) $(LIBRETRO_VITAQUAKE3_GCC14_OPTIONS)" \
		LDFLAGS="$(TARGET_LDFLAGS) $(COMPILER_COMMONS_LDFLAGS_SO)" \
		$(MAKE) CXX="$(TARGET_CXX)" CC="$(TARGET_CC)" -C $(@D) -f Makefile platform="$(RETROARCH_LIBRETRO_PLATFORM)" \
		GIT_VERSION=" $(shell echo $(LIBRETRO_VITAQUAKE3_VERSION) | cut -c 1-8)"
endef

define LIBRETRO_VITAQUAKE3_INSTALL_TARGET_CMDS
	$(INSTALL) -D $(@D)/vitaquake3_libretro.so \
		$(TARGET_DIR)/usr/lib/libretro/vitaquake3_libretro.so
endef

$(eval $(generic-package))
