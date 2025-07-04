import os
import logger
from installers.base.install import InstallBase
from filemanipulation import appendline, stripline


class Install(InstallBase):

    def __init__(self):
        InstallBase.__init__(self)

    def InstallHardware(self, case):
        logger.hardlog("Installing Steam Deck OLED Case hardware")

        logger.hardlog("Steam Deck OLED Case hardware installed successfully!")
        return False

    def InstallSoftware(self, case):
        logger.hardlog("Installing Steam Deck OLED Case software")
        return case

    def UninstallHardware(self, case):
        logger.hardlog("Uninstalling Steam Deck OLED Case hardware")
        return False

    def UninstallSoftware(self, case):
        logger.hardlog("Uninstalling Steam Deck OLED Case software")
        return ""

    def GetInstallScript(self, case):

        return None
