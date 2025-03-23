################################################################################
#
# MEDNAFEN
#
################################################################################

# Version 1.32.1
MEDNAFEN_VERSION = 1.32.1
MEDNAFEN_SOURCE = mednafen-$(MEDNAFEN_VERSION).tar.xz
MEDNAFEN_SITE = https://mednafen.github.io/releases/files
MEDNAFEN_LICENSE = GPL-2.0
MEDNAFEN_LICENSE_FILES = COPYING
MEDNAFEN_DEPENDENCIES = switchres arcade-dats

MEDNAFEN_CONF_OPTS += --disable-apple2 \
		      --disable-gb \
		      --disable-gba \
		      --disable-lynx \
		      --disable-md \
		      --disable-nes \
		      --disable-ngp \
		      --disable-pce \
		      --disable-pce-fast \
		      --disable-pcfx \
		      --disable-psx \
		      --disable-sms \
		      --disable-snes \
		      --disable-snes-faust \
		      --disable-ssfplay \
		      --disable-vb \
		      --disable-wswan \
		      --disable-ssfplay

define MEDNAFEN_BUILD_DATS
	$(call InstallArcadeFiles,mednafen,stv,$(MEDNAFEN_VERSION))
endef

MEDNAFEN_POST_INSTALL_TARGET_HOOKS += MEDNAFEN_BUILD_DATS

$(eval $(autotools-package))
