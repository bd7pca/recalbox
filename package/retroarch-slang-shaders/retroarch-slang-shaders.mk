################################################################################
#
# retroarch-slang-shaders
#
################################################################################

RETROARCH_SLANG_SHADERS_VERSION = 82d91f7daf81a41ece49644d2a26b2a40228be61
RETROARCH_SLANG_SHADERS_SITE = $(call github,libretro,slang-shaders,$(RETROARCH_SLANG_SHADERS_VERSION))
RETROARCH_SLANG_SHADERS_LICENSE = GPL

define RETROARCH_SLANG_SHADERS_BUILD_CMDS
	CFLAGS="$(TARGET_CFLAGS)" \
	CXXFLAGS="$(TARGET_CXXFLAGS)" \
	$(MAKE) CXX="$(TARGET_CXX)" \
	    CC="$(TARGET_CC)" -C $(@D)/ -f Makefile
endef

define RETROARCH_SLANG_SHADERS_INSTALL_TARGET_CMDS
	mkdir -p $(BR2_EXTERNAL_RECALBOX_PATH)/board/recalbox/fsoverlay/recalbox/share_init/shaders/slang
	$(MAKE) CXX="$(TARGET_CXX)" -C $(@D) \
	    INSTALLDIR=$(BR2_EXTERNAL_RECALBOX_PATH)/board/recalbox/fsoverlay/recalbox/share_init/shaders/slang install
endef

$(eval $(generic-package))
