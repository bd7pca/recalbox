#!/usr/bin/env python
import shutil
import os.path
from configgen.Command import Command
from configgen.Emulator import Emulator
from configgen.generators.Generator import Generator, ControllerPerPlayer
import configgen.recalboxFiles as recalboxFiles
from configgen.settings.keyValueSettings import keyValueSettings
from configgen.utils.Vulkan import Vulkan


class XemuGenerator(Generator):
    SECTION_GENERAL = "general"
    SECTION_SYS = "sys"
    SECTION_SYS_FILES = "sys.files"
    SECTION_AUDIO = "audio"
    SECTION_DISPLAY = "display"
    SECTION_DISPLAY_WINDOW = "display.window"
    SECTION_DISPLAY_UI = "display.ui"
    SECTION_INPUT_BINDINGS = "input.bindings"
    SECTION_NET = "net"

    savePath = recalboxFiles.SAVES + "/xbox"
    biosPath = recalboxFiles.BIOS + "/xbox"
    configFile = recalboxFiles.CONF + '/xemu/xemu.toml'

    def mainConfiguration(self, system: Emulator, args):
        # Load configuration
        from configgen.settings.iniSettings import IniSettings
        xemuSettings = IniSettings(self.configFile, True)
        xemuSettings.loadFile(True).defineBool('true', 'false')

        # General
        xemuSettings.setBool(self.SECTION_GENERAL, "skip_boot_anim", False)
        xemuSettings.setBool(self.SECTION_GENERAL, "show_welcome", False)
        xemuSettings.setString(self.SECTION_GENERAL, "screenshot_dir", f"'{recalboxFiles.SCREENSHOTS}'")

        # Sys
        xemuSettings.setString(self.SECTION_SYS, "mem_limit", "'128'")

        # Sys.files
        xemuSettings.setString(self.SECTION_SYS_FILES, "flashrom_path", f"'{self.biosPath}/Complex_4627.bin'")
        xemuSettings.setString(self.SECTION_SYS_FILES, "bootrom_path", f"'{self.biosPath}/mcpx_1.0.bin'")
        xemuSettings.setString(self.SECTION_SYS_FILES, "hdd_path", f"'{self.savePath}/xbox_hdd.qcow2'")
        xemuSettings.setString(self.SECTION_SYS_FILES, "eeprom_path", f"'{self.savePath}/xemu_eeprom.bin'")

        # Escape rom name for games with ' in their names like "Doom 3 (Europe) (En,Fr,Es,It) (Limited Collector's Edition)"
        escaped_rom_path = str(args.rom).replace('\\', '\\\\').replace('"', '\\"')
        xemuSettings.setString(self.SECTION_SYS_FILES, "dvd_path", f"\"{escaped_rom_path}\"")

        # Audio
        xemuSettings.setBool(self.SECTION_AUDIO, "use_dsp", False)

        # Display
        if Vulkan.vulkanAvailable() and system.VulkanDriver:
            xemuSettings.setString(self.SECTION_DISPLAY, "renderer", "'VULKAN'")
        else:
            xemuSettings.setString(self.SECTION_DISPLAY, "renderer", "'OPENGL'")

        # Display window
        xemuSettings.setBool(self.SECTION_DISPLAY_WINDOW, "fullscreen_on_startup", True)
        xemuSettings.setBool(self.SECTION_DISPLAY_WINDOW, "vsync", True)

        # Display UI
        # xemuSettings.setBool(self.SECTION_DISPLAY_UI, "show_menubar", False)  # Temp disabled
        xemuSettings.setString(self.SECTION_DISPLAY_UI, "fit", '"scale"')
        xemuSettings.setString(self.SECTION_DISPLAY_UI, "aspect_ratio", "'auto'")

        # Inputs
        if system.Rumble:
            xemuSettings.setBool(self.SECTION_INPUT_BINDINGS, "allow_vibration", True)
        else:
            xemuSettings.setBool(self.SECTION_INPUT_BINDINGS, "allow_vibration", False)

        # Network
        # Documentation: https://github.com/xemu-project/xemu/blob/master/config_spec.yml
        xemuSettings.setBool(self.SECTION_NET, "enable", True)

        # Save configuration
        xemuSettings.saveFile()

    # Main entry of the module
    # Configure xemu and return a command
    def generate(self, system: Emulator, playersControllers: ControllerPerPlayer, recalboxOptions: keyValueSettings,
                 args) -> Command:
        self.mainConfiguration(system, args)

        from configgen.generators.xemu.xemuEeprom import XemuEeprom
        XemuEeprom().eepromConfiguration()

        # copy the hdd if it doesn't exist
        if not os.path.exists(self.savePath + "/xbox_hdd.qcow2"):
            if not os.path.exists(self.savePath):
                os.makedirs(self.savePath)
            shutil.copyfile("/recalbox/share_init/xemu/data/xbox_hdd.qcow2", self.savePath + "/xbox_hdd.qcow2")

        # the command to run
        commandArray = [recalboxFiles.recalboxBins[system.Emulator], "-config_path", self.configFile]
        if system.HasArgs: commandArray.extend(system.Args)

        return Command(videomode=system.VideoMode, array=commandArray, env={"XDG_CONFIG_HOME": recalboxFiles.CONF})
