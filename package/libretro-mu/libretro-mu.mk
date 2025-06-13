################################################################################
#
# MU
#
################################################################################

# Commit of 2025/08/15
LIBRETRO_MU_VERSION = d9766f139ece646703b5785097374a3a68dd07ad
LIBRETRO_MU_SITE = $(call github,libretro,Mu,$(LIBRETRO_MU_VERSION))
LIBRETRO_MU_LICENSE = CC-BY-NC-3.0
LIBRETRO_MU_NON_COMMERCIAL = y

define LIBRETRO_MU_BUILD_CMDS
	$(SED) "s|-O2|-O3|g" $(@D)/libretroBuildSystem/Makefile.libretro
	CFLAGS="$(TARGET_CFLAGS) $(COMPILER_COMMONS_CFLAGS_SO)" \
		CXXFLAGS="$(TARGET_CXXFLAGS) $(COMPILER_COMMONS_CXXFLAGS_SO)" \
		LDFLAGS="$(TARGET_LDFLAGS) $(COMPILER_COMMONS_LDFLAGS_SO)" \
		$(MAKE) CXX="$(TARGET_CXX)" CC="$(TARGET_CC)" LD="$(TARGET_LD)" AR="$(TARGET_AR)" \
		RANLIB="$(TARGET_RANLIB)" -C $(@D)/libretroBuildSystem -f \
		Makefile.libretro platform="$(RETROARCH_LIBRETRO_PLATFORM)" \
		GIT_VERSION="$(shell echo $(LIBRETRO_MU_VERSION) | cut -c 1-8)"
endef

define LIBRETRO_MU_INSTALL_TARGET_CMDS
	$(INSTALL) -D $(@D)/libretroBuildSystem/mu_libretro.so \
		$(TARGET_DIR)/usr/lib/libretro/mu_libretro.so
	mkdir -p $(TARGET_DIR)/recalbox/share_upgrade/bios/palm
endef

$(eval $(generic-package))
