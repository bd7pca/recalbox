################################################################################
#
# KRONOS
#
################################################################################

# Commit of 2023/12/29
LIBRETRO_KRONOS_VERSION = 8e0eade50b51e12529395b54b80b86e8c074d9ec
LIBRETRO_KRONOS_SITE = $(call github,FCare,Kronos,$(LIBRETRO_KRONOS_VERSION))
LIBRETRO_KRONOS_LICENSE = GPL-2.0

ifeq ($(BR2_PACKAGE_RECALBOX_TARGET_RPI5_64),y)
LIBRETRO_KRONOS_PLATFORM = rpi5
LIBRETRO_KRONOS_EXTRA_ARGS += FORCE_GLES=1
LIBRETRO_KRONOS_EXTRA_ARGS += HAVE_SSE=0
LIBRETRO_KRONOS_EXTRA_ARGS += ARCH_IS_LINUX=1
else
LIBRETRO_KRONOS_PLATFORM=unix-$(RETROARCH_LIBRETRO_PLATFORM)
endif

define LIBRETRO_KRONOS_BUILD_CMDS
	$(SED) "s|-O2|-O3|g" $(@D)/yabause/src/libretro/Makefile
	$(MAKE) -C $(@D)/yabause/src/libretro -f Makefile generate-files && \
	$(TARGET_CONFIGURE_OPTS) $(MAKE) CXX="$(TARGET_CXX)" CC="$(TARGET_CC)" -C \
	    $(@D)/yabause/src/libretro -f Makefile \
		platform="$(LIBRETRO_KRONOS_PLATFORM)" $(LIBRETRO_KRONOS_EXTRA_ARGS)
endef

define LIBRETRO_KRONOS_INSTALL_TARGET_CMDS
	$(INSTALL) -D $(@D)/yabause/src/libretro/kronos_libretro.so \
		$(TARGET_DIR)/usr/lib/libretro/kronos_libretro.so
	mkdir -p $(TARGET_DIR)/recalbox/share_upgrade/bios/saturn
endef

$(eval $(generic-package))
