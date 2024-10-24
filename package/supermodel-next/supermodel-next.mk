################################################################################
#
# supermodel-next
#
################################################################################

# Commits of 2024/10/20
SUPERMODEL_NEXT_VERSION = f9cb795d6abd7a18ba3f3d44b62018f0be15b1a6
SUPERMODEL_NEXT_SITE = $(call github,trzy,Supermodel,$(SUPERMODEL_NEXT_VERSION))
SUPERMODEL_NEXT_DEPENDENCIES = sdl2 zlib libzip sdl2_net libglew libglu
SUPERMODEL_NEXT_LICENSE = GPLv3

define SUPERMODEL_NEXT_BUILD_CMDS
	cp $(@D)/Makefiles/Makefile.UNIX $(@D)/Makefile
	$(SED) "s|CC = gcc|CC = $(TARGET_CC)|g" $(@D)/Makefile
	$(SED) "s|CXX = g++|CXX = $(TARGET_CXX)|g" $(@D)/Makefile
	$(SED) "s|LD = gcc|LD = $(TARGET_CC)|g" $(@D)/Makefile
	$(SED) "s|sdl2-config|$(STAGING_DIR)/usr/bin/sdl2-config|g" $(@D)/Makefile
	$(TARGET_CONFIGURE_OPTS) $(MAKE) -C $(@D) -f Makefile NET_BOARD=1 \
		VERBOSE=1 ARCH=$(BR2_TARGET_OPTIMIZATION)
endef

define SUPERMODEL_NEXT_INSTALL_TARGET_CMDS
	mkdir -p $(TARGET_DIR)/usr/share/supermodel-next
	$(INSTALL) -D -m 0755 $(@D)/bin/supermodel \
	    $(TARGET_DIR)/usr/bin/supermodel-next
	$(INSTALL) -D -m 0644 $(@D)/Config/Games.xml \
	    $(TARGET_DIR)/usr/share/supermodel-next/Games.xml
	$(INSTALL) -D -m 0644 $(@D)/Config/Supermodel.ini \
	    $(TARGET_DIR)/usr/share/supermodel-next/Supermodel.ini.template
	$(INSTALL) -D -m 0644 $(@D)/Config/Supermodel.ini \
	    $(TARGET_DIR)/usr/share/supermodel-next/Supermodel-Driving.ini.template
	mkdir -p $(TARGET_DIR)/usr/share/supermodel-next/Assets
	$(INSTALL) -D -m 0644 $(@D)/Assets/* $(TARGET_DIR)/usr/share/supermodel-next/Assets/
endef

$(eval $(generic-package))
