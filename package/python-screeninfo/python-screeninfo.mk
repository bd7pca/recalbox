################################################################################
#
# python-lgpio
#
################################################################################

PYTHON_SCREENINFO_VERSION = 0.8.1
PYTHON_SCREENINFO_SOURCE = screeninfo-$(PYTHON_SCREENINFO_VERSION).tar.gz
PYTHON_SCREENINFO_SITE = https://files.pythonhosted.org/packages/ec/bb/e69e5e628d43f118e0af4fc063c20058faa8635c95a1296764acc8167e27
PYTHON_SCREENINFO_LICENSE = MIT
PYTHON_SCREENINFO_LICENSE_FILES = LICENCE.md
PYTHON_SCREENINFO_SETUP_TYPE = setuptools

PYTHON_SCREENINFO_DEPENDENCIES = host-python-poetry-core

$(eval $(python-package))
