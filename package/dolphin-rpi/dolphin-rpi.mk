################################################################################
#
# DOLPHIN_RPI
#
################################################################################

# Commit of 2025/11/28
DOLPHIN_RPI_SITE = https://github.com/gvx64/dolphin-rpi.git
DOLPHIN_RPI_VERSION = b56b3b4d007b47f1a136741c1b779c75e7e78ec9
DOLPHIN_RPI_LICENSE = GPL-2.0+
DOLPHIN_RPI_LICENSE_FILES = license.txt
DOLPHIN_RPI_DEPENDENCIES = libevdev ffmpeg zlib libpng lzo libusb libcurl bluez5_utils hidapi xz host-xz zstd enet sfml libcubeb libegl libftm minizip
DOLPHIN_RPI_SUPPORTS_IN_SOURCE_BUILD = NO
DOLPHIN_RPI_SITE_METHOD = git
DOLPHIN_RPI_GIT_SUBMODULES = YES

DOLPHIN_RPI_CONF_OPTS += -DDISTRIBUTOR='Recalbox'
DOLPHIN_RPI_CONF_OPTS += -DENABLE_HEADLESS=ON
DOLPHIN_RPI_CONF_OPTS += -DENABLE_PULSEAUDIO=ON
DOLPHIN_RPI_CONF_OPTS += -DENABLE_ANALYTICS=OFF
DOLPHIN_RPI_CONF_OPTS += -DTRY_X11=ON
DOLPHIN_RPI_CONF_OPTS += -DUSE_EGL=ON
#DOLPHIN_RPI_CONF_OPTS += -DCMAKE_C_COMPILER=gcc-11 
#DOLPHIN_RPI_CONF_OPTS += -DCMAKE_CXX_COMPILER=g++-11

$(eval $(cmake-package))
