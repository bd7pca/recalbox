################################################################################
#
# ikemen
#
################################################################################

IKEMEN_VERSION = 5051a66312c11c99c279f2a3cdca33681a6dc0ca
IKEMEN_SITE = https://github.com/ikemen-engine/Ikemen-GO.git
IKEMEN_LICENSE = MIT
IKEMEN_LICENSE_FILES = License.txt
IKEMEN_SITE_METHOD = git
IKEMEN_GIT_SUBMODULES = YES

IKEMEN_DEPENDENCIES = libgtk3 openal libglfw mesa3d

define IKEMEN_BUILD_CMDS
	$(HOST_GO_TARGET_ENV) $(MAKE) -C $(@D) -f Makefile Ikemen_GO_Linux
endef

define IKEMEN_INSTALL_TARGET_CMDS
	mkdir -p $(TARGET_DIR)/usr/bin
	$(INSTALL) -D -m 0755 $(@D)/bin/Ikemen_GO_Linux $(TARGET_DIR)/usr/bin/ikemen
	$(INSTALL) -D -m 0755 $(IKEMEN_PKGDIR)/ikemen-rb $(TARGET_DIR)/usr/bin/ikemen-rb
endef

$(eval $(golang-package))
