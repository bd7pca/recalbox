################################################################################
#
# libretro-holani
#
################################################################################

LIBRETRO_HOLANI_VERSION = 61114880081cc518b54c898708ad1d162d9077ec
LIBRETRO_HOLANI_SITE = $(call github,lleny,holani-retro,$(LIBRETRO_HOLANI_VERSION))
LIBRETRO_HOLANI_LICENSE = GPL-3
LIBRETRO_HOLANI_LICENSE_FILES = LICENSE
LIBRETRO_HOLANI_DEPENDANCES = clang retroarch

define LIBRETRO_HOLANI_INSTALL_TARGET_CMDS
	cp $(@D)/target/$(ARCH)-unknown-linux-gnu/release/libholani.so \
		$(TARGET_DIR)/usr/lib/libretro/holani_libretro.so
endef

$(eval $(cargo-package))
