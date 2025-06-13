################################################################################
#
# OPERA
#
################################################################################

# Commit of 2024/10/17
LIBRETRO_OPERA_VERSION = 67a29e60a4d194b675c9272b21b61eaa022f3ba3
LIBRETRO_OPERA_SITE = $(call github,libretro,opera-libretro,$(LIBRETRO_OPERA_VERSION))
LIBRETRO_OPERA_LICENSE = COPYRIGHT
LIBRETRO_OPERA_NON_COMMERCIAL = y

ifeq ($(BR2_PACKAGE_RECALBOX_TARGET_RPI3)$(BR2_PACKAGE_RECALBOX_TARGET_RPIZERO2LEGACY)$(BR2_PACKAGE_RECALBOX_TARGET_RPIZERO2),y)
LIBRETRO_OPERA_PLATFORM=rpi3
LIBRETRO_OPERA_PLATFORM_CPU=cortex-a53
LIBRETRO_OPERA_PLATFORM_OPT=-mfpu=neon-vfpv4 -fdata-sections -ffunction-sections -Wl,--gc-sections -fno-unroll-loops -fmerge-all-constants
else ifeq ($(BR2_PACKAGE_RECALBOX_TARGET_RPI4)$(BR2_PACKAGE_RECALBOX_TARGET_RPI4_64),y)
LIBRETRO_OPERA_PLATFORM=rpi4
LIBRETRO_OPERA_PLATFORM_CPU=cortex-a72
LIBRETRO_OPERA_PLATFORM_OPT=-mfpu=neon-vfpv4 -fdata-sections -ffunction-sections -Wl,--gc-sections -fno-unroll-loops -fmerge-all-constants
else ifeq ($(BR2_PACKAGE_RECALBOX_TARGET_RPI5_64),y)
LIBRETRO_OPERA_PLATFORM=rpi4
LIBRETRO_OPERA_PLATFORM_CPU=cortex-a76
LIBRETRO_OPERA_PLATFORM_OPT=-mfpu=neon-vfpv4 -fdata-sections -ffunction-sections -Wl,--gc-sections -fno-unroll-loops -fmerge-all-constants
else ifeq ($(BR2_PACKAGE_RECALBOX_TARGET_ODROIDXU4),y)
LIBRETRO_OPERA_PLATFORM=odroidxu4
LIBRETRO_OPERA_PLATFORM_CPU=cortex-a5
LIBRETRO_OPERA_PLATFORM_OPT=-mfpu=neon-vfpv4 -fdata-sections -ffunction-sections -Wl,--gc-sections -fno-unroll-loops -fmerge-all-constants
endif

define LIBRETRO_OPERA_MAKEFILE_PATCHING
	$(SED) "s|-O2|-O3|g" $(@D)/Makefile
endef
#-fno-stack-protector -fno-ident -fno-unwind-tables -fno-asynchronous-unwind-tables
LIBRETRO_OPERA_PRE_CONFIGURE_HOOKS += LIBRETRO_OPERA_MAKEFILE_PATCHING

define LIBRETRO_OPERA_BUILD_CMDS
	CFLAGS="$(TARGET_CFLAGS) $(COMPILER_COMMONS_CFLAGS_SO) -DARM" \
		CXXFLAGS="$(TARGET_CXXFLAGS) $(COMPILER_COMMONS_CXXFLAGS_SO) -DARM" \
		LDFLAGS="$(TARGET_LDFLAGS) $(COMPILER_COMMONS_LDFLAGS_SO)" \
		$(MAKE) CXX="$(TARGET_CXX)" CC="$(TARGET_CC)" -C $(@D) -f Makefile platform="unix" \
		GIT_VERSION="$(shell echo $(LIBRETRO_OPERA_VERSION) | cut -c 1-8)"
endef

define LIBRETRO_OPERA_INSTALL_TARGET_CMDS
	$(INSTALL) -D $(@D)/opera_libretro.so \
		$(TARGET_DIR)/usr/lib/libretro/opera_libretro.so
	mkdir -p $(TARGET_DIR)/recalbox/share_upgrade/bios/3do
endef

$(eval $(generic-package))
