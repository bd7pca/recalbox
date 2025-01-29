################################################################################
#
# LIBCUBEB
#
################################################################################

# Commit of 2025/10/03
LIBCUBEB_SITE = https://github.com/mozilla/cubeb.git
LIBCUBEB_VERSION = 9a9d034c51859a045a34f201334f612c51e6c19d
LIBCUBEB_LICENSE = ISC
LIBCUBEB_LICENSE_FILES = LICENSE
LIBCUBEB_SUPPORTS_IN_SOURCE_BUILD = NO
LIBCUBEB_SITE_METHOD = git
LIBCUBEB_GIT_SUBMODULES = NO

$(eval $(cmake-package))
