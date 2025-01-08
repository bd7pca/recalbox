################################################################################
#
# Pico-8 Lexaloffle (source files not supplied, must be purchased)
#
################################################################################

#PICO8_LEXALOFFLE_SITE = https://www.lexaloffle.com/pico-8.php
PICO8_LEXALOFFLE_VERSION = 0.2.6b
PICO8_LEXALOFFLE_SOURCE =
PICO8_LEXALOFFLE_LICENSE = COMMERCIAL

define PICO8_LEXALOFFLE_INSTALL_TARGET_CMDS
endef

$(eval $(generic-package))
