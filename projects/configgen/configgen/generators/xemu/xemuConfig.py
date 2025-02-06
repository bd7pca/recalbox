#!/usr/bin/env python
from configgen.utils.Vulkan import Vulkan
import configgen.recalboxFiles as recalboxFiles
import io
import os
import configparser

def writeIniFile(system, args):
    iniConfig = configparser.ConfigParser(interpolation=None)
    # To prevent ConfigParser from converting to lower case
    iniConfig.optionxform = str
    if os.path.exists(recalboxFiles.xemuConfig):
        try:
            with io.open(recalboxFiles.xemuConfig, 'r', encoding='utf_8_sig') as fp:
                iniConfig.read_file(fp)
        except IOError as e:
            pass

    createXemuConfig(iniConfig, system, args)

    # save the ini file
    if not os.path.exists(os.path.dirname(recalboxFiles.xemuConfig)):
        os.makedirs(os.path.dirname(recalboxFiles.xemuConfig))
    config_string = io.StringIO()
    iniConfig.write(config_string)
    with open(recalboxFiles.xemuConfig, 'w', encoding='utf-8') as configfile:
        configfile.write(config_string.getvalue())

def createXemuConfig(iniConfig, system, args):
    biosPath = recalboxFiles.BIOS + "/xbox"
    savePath = recalboxFiles.SAVES + "/xbox"

    # Create INI sections
    if not iniConfig.has_section("general"):
        iniConfig.add_section("general")
    if not iniConfig.has_section("sys"):
        iniConfig.add_section("sys")
    if not iniConfig.has_section("sys.files"):
        iniConfig.add_section("sys.files")
    if not iniConfig.has_section("audio"):
        iniConfig.add_section("audio")
    if not iniConfig.has_section("display"):
        iniConfig.add_section("display")
    if not iniConfig.has_section("display.quality"):
        iniConfig.add_section("display.quality")
    if not iniConfig.has_section("display.window"):
        iniConfig.add_section("display.window")
    if not iniConfig.has_section("display.ui"):
        iniConfig.add_section("display.ui")
    if not iniConfig.has_section("input.bindings"):
        iniConfig.add_section("input.bindings")
    if not iniConfig.has_section("net"):
        iniConfig.add_section("net")
    if not iniConfig.has_section("net.udp"):
        iniConfig.add_section("net.udp")
        

    # Boot Animation Skip
    iniConfig.set("general", "skip_boot_anim","false")

    # Disable welcome screen on first launch
    iniConfig.set("general", "show_welcome", "false")

    # Set Screenshot directory
    iniConfig.set("general", "screenshot_dir", f'"{recalboxFiles.SCREENSHOTS}"')

    # Fill sys sections
    iniConfig.set("sys", "mem_limit", '"128"')
    iniConfig.set("sys.files", "flashrom_path", f'"{biosPath}/Complex_4627.bin"')
    iniConfig.set("sys.files", "bootrom_path", f'"{biosPath}/mcpx_1.0.bin"')
    iniConfig.set("sys.files", "hdd_path", f'"{savePath}/xbox_hdd.qcow2"')
    iniConfig.set("sys.files", "eeprom_path", f'"{savePath}/xemu_eeprom.bin"')
    iniConfig.set("sys.files", "dvd_path", '"' + str(args.rom) + '"')

    # Audio quality
    iniConfig.set("audio", "use_dsp", "false")

    # Renderer
    if Vulkan.vulkanAvailable() and system.VulkanDriver:
        iniConfig.set("display", "renderer", '"VULKAN"')
    else:
        iniConfig.set("display", "renderer", '"OPENGL"')

    # Rendering resolution
    # Render scale by default
    iniConfig.set("display.quality", "surface_scale", "1")

    # start fullscreen
    iniConfig.set("display.window", "fullscreen_on_startup", "true")

    # Vsync
    iniConfig.set("display.window", "vsync", "true")

    # don't show the menubar
    iniConfig.set("display.ui", "show_menubar", "false")

    # Scaling
    iniConfig.set("display.ui", "fit", '"scale"')

    # Aspect ratio
    iniConfig.set("display.ui", "aspect_ratio", '"auto"')

    # Network
    # Documentation: https://github.com/xemu-project/xemu/blob/master/config_spec.yml
    iniConfig.set("net", "enable", "true")
