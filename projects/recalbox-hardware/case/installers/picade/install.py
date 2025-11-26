import os
import logger
import shutil
from installers.base.install import InstallBase
from settings import keyValueSettings

class Install(InstallBase):

    BASE_SOURCE_FOLDER = InstallBase.BASE_SOURCE_FOLDER + "picade/"
    DTBO_FILE = "/boot/overlays/picade.dtbo"
    SOUND_FILE = "/etc/asound.conf"
    UDEV_FILE = "/etc/udev/rules.d/10-picade.rules"
    RECALBOX_CONF = "/recalbox/share/system/recalbox.conf"

    def __init__(self):
        InstallBase.__init__(self)

    def InstallHardware(self, case):
        logger.hardlog("Installing Picade Case hardware")
        try:
            os.system("mount -o remount,rw /boot")

            # Install /boot/recalbox-user-config.txt
            files = {
                '/boot/recalbox-user-config.txt': '/boot/recalbox-user-config.txt.backup',
                self.BASE_SOURCE_FOLDER + 'assets/recalbox-user-config.txt': '/boot/recalbox-user-config.txt',
            }
            for source_file, dest_file in files.items():
                installed_file = shutil.copy(source_file, dest_file)
                logger.hardlog(f"Picade: {installed_file} installed")

        except Exception as e:
            logger.hardlog("Picade: Exception = {}".format(e))
            return False

        finally:
            os.system("mount -o remount,ro /boot")

        logger.hardlog("Picade Case hardware installed successfully!")
        return True

    def InstallSoftware(self, case):
        logger.hardlog("Installing Picade Case software")
        try:
            os.system("mount -o remount,rw /")

            # Load recalbox.conf
            recalboxConf = keyValueSettings(self.RECALBOX_CONF, False)
            recalboxConf.loadFile()

            # Install /etc/asound.conf
            if os.system('cp {}assets/asound.conf {}'.format(self.BASE_SOURCE_FOLDER, self.SOUND_FILE)) != 0:
                logger.hardlog("Picade: error copying asound.conf")
                return False
            logger.hardlog("Picade: asound.conf installed")

            # Install /etc/udev/rules.d/10-picade.rules
            if os.system('cp {}assets/10-picade.rules {}'.format(self.BASE_SOURCE_FOLDER, self.UDEV_FILE)) != 0:
                logger.hardlog("Picade: error copying 10-picade.rules")
                return False
            logger.hardlog("Picade: 10-picade.rules installed")

            # Switch audio device
            recalboxConf.setOption("audio.device", "alsa_card.platform-soc_sound:analog-output:output:stereo-fallback")
            recalboxConf.saveFile()
            logger.hardlog("Picade: set audio device")

            # Enable GPIO controllers
            recalboxConf.setOption("controllers.gpio.enabled", "1")
            recalboxConf.saveFile()
            logger.hardlog("Picade: enable gpio controllers")

            # Define default GPIO controllers arguments
            recalboxConf.setOption("controllers.gpio.args", "map=5 gpio=12,6,20,16,24,23,9,25,10,5,11,8,27")
            recalboxConf.saveFile()
            logger.hardlog("Picade: set gpio controllers arguments")

        except Exception as e:
            logger.hardlog("Picade: Exception = {}".format(e))
            return ""

        finally:
            os.system("mount -o remount,ro /")

        logger.hardlog("Picade Case software installed successfully!")
        return case

    def UninstallHardware(self, case): # NOQA
        logger.hardlog("Uninstalling Picade Case hardware")
        try:
            os.system("mount -o remount,rw /")
            os.system("mount -o remount,rw /boot")

            # Uninstall /boot/recalbox-user-config.txt
            if os.system("cp /boot/recalbox-user-config.txt.backup /boot/recalbox-user-config.txt") != 0:
                logger.hardlog("Picade: Error uninstalling recalbox-user-config.txt")
                return False
            logger.hardlog("Picade: recalbox-user-config.txt uninstalled")

        except Exception as e:
            logger.hardlog("Picade: Exception = {}".format(e))
            return False

        finally:
            os.system("mount -o remount,ro /")
            os.system("mount -o remount,ro /boot")

        return True

    def UninstallSoftware(self, case):
        logger.hardlog("Uninstalling Picade Case software")
        try:
            os.system("mount -o remount,rw /")
            os.system("mount -o remount,rw /boot")

            # Uninstall /etc/asound.conf
            if os.system("rm -f {}".format(self.SOUND_FILE)) != 0:
                logger.hardlog("Picade: error removing asound.conf")
                return False
            logger.hardlog("Picade: asound.conf uninstalled")

            # Uninstall /etc/udev/rules.d/10-picade.rules
            if os.system("rm -f {}".format(self.UDEV_FILE)) != 0:
                logger.hardlog("Picade: error removing 10-picade.rules")
                return False
            logger.hardlog("Picade: 10-picade.rules uninstalled")

            # Load recalbox.conf
            recalboxConf = keyValueSettings(self.RECALBOX_CONF, False)
            recalboxConf.loadFile()

            # Disable GPIO controllers
            recalboxConf.setOption("controllers.gpio.enabled", "0")
            recalboxConf.saveFile()
            logger.hardlog("Picade: GPIO controllers disabled")

        except Exception as e:
            logger.hardlog("Picade: Exception = {}".format(e))
            return False

        finally:
            os.system("mount -o remount,ro /")
            os.system("mount -o remount,ro /boot")

        return True

    def GetInstallScript(self, case): # NOQA

        return None
