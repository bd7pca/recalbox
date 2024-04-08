################################################################################
#
# vpinball
#
################################################################################

VPINBALL_VERSION = bee8834ea050b347f7dc91aeb1f2a0d43ad04d10
VPINBALL_SITE = $(call github,vpinball,vpinball,$(VPINBALL_VERSION))
VPINBALL_LICENSE = GPLv3+
VPINBALL_LICENSE_FILES = LICENSE
VPINBALL_DEPENDENCIES = libfreeimage libpinmame libaltsound libdmdutil libdof sdl2 sdl2_image sdl2_ttf ffmpeg
VPINBALL_SUPPORTS_IN_SOURCE_BUILD = NO
VPINBALL_EXTRA_DOWNLOADS = https://www.un4seen.com/files/bass24-linux.zip

ifeq ($(BR2_PACKAGE_RECALBOX_TARGET_X86_64),y)
    SOURCE = CMakeLists_gl-linux-x64.txt
    SOURCE_DIR = linux-x64
    ARCH = x86_64
endif

ifeq ($(BR2_PACKAGE_RECALBOX_TARGET_RPI5_64),y)
    SOURCE = CMakeLists_gl-linux-aarch64.txt
    SOURCE_DIR = linux-aarch64
    ARCH = aarch64
    VPINBALL_CONF_OPTS += "-DBUILD_RPI=ON"
endif

define VPINBALL_CMAKE_HACKS
	## derived from standalone/linux/external.sh ##
	# copy linux x64
	cp $(@D)/standalone/cmake/$(SOURCE) $(@D)/CMakeLists.txt
	$(SED) 's:$${CMAKE_SOURCE_DIR}/standalone/$(SOURCE_DIR)/external/include:$(STAGING_DIR)/usr/include/:g' $(@D)/CMakeLists.txt
	$(SED) 's:$${CMAKE_SOURCE_DIR}/standalone/$(SOURCE_DIR)/external/lib/:$(STAGING_DIR)/usr/lib/:g' $(@D)/CMakeLists.txt
	cd $(VPINBALL_DL_DIR) && unzip -o -x bass24-linux.zip -d bass24
	$(INSTALL) -D -m 0755 $(VPINBALL_DL_DIR)/bass24/libs/$(ARCH)/libbass.so $(STAGING_DIR)/usr/lib
	$(INSTALL) -D -m 0755 $(VPINBALL_DL_DIR)/bass24/libs/$(ARCH)/libbass.so $(TARGET_DIR)/usr/lib
endef

VPINBALL_CONF_OPTS += -DCMAKE_BUILD_TYPE=Release
VPINBALL_CONF_OPTS += -DBUILD_SHARED_LIBS=OFF
VPINBALL_CONF_OPTS += -DPOST_BUILD_COPY_EXT_LIBS=OFF

define VPINBALL_INSTALL_TARGET_CMDS
	mkdir -p $(TARGET_DIR)/usr/bin/vpinball
	# install binary
	$(INSTALL) -D -m 0755 $(@D)/buildroot-build/VPinballX_GL \
	    $(TARGET_DIR)/usr/bin/vpinball
	# copy folders
	cp -R $(@D)/buildroot-build/flexdmd $(TARGET_DIR)/usr/bin/vpinball/
	cp -R $(@D)/buildroot-build/assets $(TARGET_DIR)/usr/bin/vpinball/
	cp -R $(@D)/buildroot-build/scripts $(TARGET_DIR)/usr/bin/vpinball/
	cp -R $(@D)/buildroot-build/shader10.8.0 $(TARGET_DIR)/usr/bin/vpinball/
	cp $(BR2_EXTERNAL_RECALBOX_PATH)/package/vpinball/p2k.cfg \
		$(TARGET_DIR)/recalbox/share_upgrade/roms/vpinball/.p2k.cfg

endef

VPINBALL_PRE_CONFIGURE_HOOKS += VPINBALL_CMAKE_HACKS

$(eval $(cmake-package))
