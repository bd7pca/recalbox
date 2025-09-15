import os
import logger
import shutil
from installers.base.install import InstallBase
from settings import keyValueSettings


class Install(InstallBase):

    BASE_SOURCE_FOLDER = InstallBase.BASE_SOURCE_FOLDER + "steamdeck/"
    RECALBOX_CONF = "/recalbox/share/system/recalbox.conf"

    def __init__(self):
        InstallBase.__init__(self)

    def InstallHardware(self, case):
        logger.hardlog("Installing Steam Deck Case hardware")
        # no need to reboot
        logger.hardlog("Steam Deck Case hardware installed successfully!")
        return False

    def InstallSoftware(self, case):
        logger.hardlog("Installing Steam Deck Case software")
        try:
            os.system("mount -o remount,rw /")
            files = {
                self.BASE_SOURCE_FOLDER + 'assets/volumed': '/overlay/.configs/volumed',
            }
            for source_file, dest_file in files.items():
                installed_file = shutil.copy(source_file, dest_file)
                logger.hardlog(f"SteamDeck : {installed_file} installed")

            recalboxConf = keyValueSettings(self.RECALBOX_CONF, False)
            recalboxConf.loadFile()
            # these must match default volumes from volumed
            recalboxConf.setOption("audio.volume", "50")
            recalboxConf.setOption("emulationstation.brightness", "6")
            logger.hardlog("SteamDeck: set default brightness level and audio volume")

            # stop acpid, no need to shutdown when power key is pressed
            os.system("/etc/init.d/S02acpid stop")
            shutil.move('/etc/init.d/S02acpid', '/etc/init.d/s02acpid')
            logger.hardlog("SteamDeck: removed acpid")
            recalboxConf.saveFile()
        except Exception as e:
            logger.hardlog(f"SteamDeck : Exception = {e}")
            return False

        logger.hardlog("Steam Deck Case software installed successfully!")
        return case

    def UninstallHardware(self, case):
        logger.hardlog("Uninstalling Steam Deck Case hardware")
        # no need to reboot
        return False

    def UninstallSoftware(self, case):
        logger.hardlog("Uninstalling Steam Deck Case software")
        try:
            os.system("mount -o remount,rw /")
            # Uninstall /boot/recalbox-user-config.txt
            os.remove("/overlay/.configs/volumed")
            logger.hardlog("SteamDeck : /overlay/.configs/volumed uninstalled")
            shutil.move('/etc/init.d/s02acpid', '/etc/init.d/S02acpid')

        except Exception as e:
            logger.hardlog(f"SteamDeck : Exception = {e}")
            return False

        finally:
            os.system("mount -o remount,ro /")

        return ""

    def GetInstallScript(self, case):

        return None
