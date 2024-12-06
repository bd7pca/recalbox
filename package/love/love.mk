################################################################################
#
# LOVE
#
################################################################################

# Commit of 12/03/2023
LOVE_VERSION = 11.5
LOVE_SITE = https://github.com/love2d/love.git
LOVE_SITE_METHOD = git
LOVE_GIT_SUBMODULES = YES
LOVE_LICENSE = GPL-2
LOVE_LICENSE_FILES = LICENSE.txt
LOVE_DEPENDENCIES = sdl2 luajit freetype zlib physfs openal libogg libmodplug libvorbis libtheora flac mpg123

define LOVE_PRE_CONFIGURE_HOOKS_CMDS
	cd $(@D) && ./platform/unix/automagic
endef

LOVE_PRE_CONFIGURE_HOOKS += LOVE_PRE_CONFIGURE_HOOKS_CMDS

define LOVE_INSTALL_TARGET_CMDS
		$(INSTALL) -D $(@D)/src/.libs/love \
				$(TARGET_DIR)/usr/bin/love
endef

$(eval $(autotools-package))
