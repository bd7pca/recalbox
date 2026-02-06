from configgen.Command import Command
import configgen.recalboxFiles as recalboxFiles
from configgen.Emulator import Emulator
from configgen.generators.Generator import Generator
from configgen.controllers.controller import ControllerPerPlayer
from configgen.settings.keyValueSettings import keyValueSettings


class LoveGenerator(Generator):
    def generate(self, system: Emulator, playersControllers: ControllerPerPlayer, recalboxOptions: keyValueSettings, args) -> Command:

        """
        Load, override keys and save back emulator's configuration file
        This way, any modification is kept across emulator launches
        """

        # Config file
        from configgen.settings.iniSettings import IniSettings
        settings = IniSettings(recalboxFiles.loveConfig, True)
        settings.loadFile(True)\
                .defineBool('true', 'false')

        # Save config
        settings.saveFile()

        # Command line arguments
        commandArray = [recalboxFiles.recalboxBins[system.Emulator], args.rom]

        # Add extra arguments
        if system.HasArgs: commandArray.extend(system.Args)

        return Command(videomode=system.VideoMode, array=commandArray)