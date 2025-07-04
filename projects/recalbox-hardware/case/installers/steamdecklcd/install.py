import os
import logger
from installers.base.install import InstallBase
from filemanipulation import appendline, stripline


class Install(InstallBase):

    def __init__(self):
        InstallBase.__init__(self)

    def InstallHardware(self, case):
        logger.hardlog("Installing Steam Deck LCD Case hardware")

        logger.hardlog("Steam Deck LCD Case hardware installed successfully!")
        # no need to reboot
        return False

    def InstallSoftware(self, case):
        logger.hardlog("Installing Steam Deck LCD Case software")
        return case

    def UninstallHardware(self, case):
        logger.hardlog("Uninstalling Steam Deck LCD Case hardware")
        # no need to reboot
        return False

    def UninstallSoftware(self, case):
        logger.hardlog("Uninstalling Steam Deck LCD Case software")
        return ""

    def GetInstallScript(self, case):

        return None
