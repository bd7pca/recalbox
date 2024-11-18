################################################################################
#
# rpi-utils
#
################################################################################

RPI_UTILS_VERSION = e75e3296b1cb4b5b9903d08eaebcc9cf343aa5e7
RPI_UTILS_SITE = $(call github,raspberrypi,utils,$(RPI_UTILS_VERSION))
RPI_UTILS_LICENSE = BSD-3-Clause
RPI_UTILS_LICENSE_FILES = LICENCE
RPI_UTILS_INSTALL_STAGING = YES
RPI_UTILS_DEPENDENCIES = dtc

$(eval $(cmake-package))
