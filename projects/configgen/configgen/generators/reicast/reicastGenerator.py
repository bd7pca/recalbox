#!/usr/bin/env python3
from configgen.Command import Command
import configgen.recalboxFiles as recalboxFiles
from configgen.Emulator import Emulator
from configgen.generators.Generator import Generator, ControllerPerPlayer
from configgen.settings.keyValueSettings import keyValueSettings


class ReicastGenerator(Generator):

    configFile = recalboxFiles.CONF + '/reicast/emu.cfg'

    # Configure reicast and return a command
    def generate(self, system: Emulator, playersControllers: ControllerPerPlayer, recalboxOptions: keyValueSettings, args) -> Command:
        if not system.HasConfigFile:
            # Write emu.cfg to map joysticks, init with the default emu.cfg
            from configgen.settings.iniSettings import IniSettings
            config = IniSettings(ReicastGenerator.configFile, True)
            config.loadFile(True)

            section = "input"
            # For each pad detected
            for index in playersControllers :
                controller = playersControllers[index]
                # Get the event number
                eventNum = controller.DevicePath.replace('/dev/input/event', '')
                # Write its mapping file
                import configgen.generators.reicast.reicastControllers as reicastControllers
                controllerConfigFile = reicastControllers.generateControllerConfig(controller)
                # set the evdev_device_id_X
                config.setString(section, 'evdev_device_id_{}'.format(controller.PlayerIndex), eventNum)
                # Set the evdev_mapping_X
                config.setString(section, 'evdev_mapping_{}'.format(controller.PlayerIndex), controllerConfigFile)

            config.saveFile()

        # the command to run
        commandArray = [recalboxFiles.recalboxBins[system.Emulator]]

        if system.HasArgs: commandArray.extend(system.Args)

        commandArray.append(args.rom)
        # Here is the trick to make reicast find files :
        # emu.cfg is in $XDG_CONFIG_DIRS or $XDG_CONFIG_HOME. The latter is better
        # VMU will be in $XDG_DATA_HOME because it needs rw access -> /recalbox/share/saves/dreamcast
        # BIOS will be in $XDG_DATA_DIRS
        # controller cfg files are set with an absolute path, so no worry
        return Command(videomode=system.VideoMode, array=commandArray, env={"XDG_CONFIG_HOME": recalboxFiles.CONF, "XDG_DATA_HOME": recalboxFiles.SAVES + '/dreamcast', "XDG_DATA_DIRS": recalboxFiles.BIOS})
