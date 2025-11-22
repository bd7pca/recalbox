from configgen.Command import Command
import configgen.recalboxFiles as recalboxFiles
from configgen.Emulator import Emulator
from configgen.controllers.controller import ControllerPerPlayer
from configgen.generators.Generator import Generator
from configgen.settings.keyValueSettings import keyValueSettings
from configgen.utils.videoMode import createCrtDesktopRes


class SteamlinkGenerator(Generator):
    def generate(self, system: Emulator, playersControllers: ControllerPerPlayer, recalboxOptions: keyValueSettings, args,) -> Command:
        """
        Load, override keys and save back emulator's configuration file
        This way, any modification is kept accross emulator launhes
        """

        commandArray = [
            recalboxFiles.recalboxBins[system.Emulator],
        ]

        if system.HasArgs:
            commandArray.extend(system.Args)

        steamlink_path = "/usr/share/steamlink/"
        qtdir = steamlink_path + "Qt-5.14.1/"

        createCrtDesktopRes("768x576", system)

        env = {
                "QTDIR": qtdir,
                "QT_PLUGIN_PATH": qtdir + "plugins",
                "LD_LIBRARY_PATH": steamlink_path + "libs:" + qtdir + "lib",
                "QT_QPA_PLATFORM": "eglfs",
                "SDL_VIDEO_FORCE_EGL": "1",
                "SDL_VIDEO_DRIVER": "x11"
             }

        return Command(videomode=system.VideoMode, array=commandArray, env=env)
