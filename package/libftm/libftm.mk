################################################################################
#
# LIBFTM
#
################################################################################

# Commit of 2025/11/28
LIBFTM_SITE = https://github.com/fmtlib/fmt.git
LIBFTM_VERSION = 123913715afeb8a437e6388b4473fcc4753e1c9a
LIBFTM_LICENSE = 
LIBFTM_LICENSE_FILES = LICENSE
LIBFTM_DEPENDENCIES = 
LIBFTM_SITE_METHOD = git
LIBFTM_GIT_SUBMODULES = NO

LIBFTM_INSTALL_STAGING = YES

$(eval $(cmake-package))
