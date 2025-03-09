import os
import shutil
import evdev

from typing import List

from configgen.Command import Command
import configgen.recalboxFiles as recalboxFiles
from configgen.Emulator import Emulator
from configgen.generators.Generator import Generator
from configgen.settings.keyValueSettings import keyValueSettings
from configgen.controllers.controller import Controller, InputItem, ControllerPerPlayer

class MednafenGenerator(Generator):

    @staticmethod
    def getInfo(controller: Controller):
        abs_count = 0
        info = dict()
        info['pad'] = dict()
        if controller.DeviceName.startswith("JammaController"):
            info['isjamma'] = True
        else:
            info['isjamma'] = False
        device = evdev.InputDevice(controller.DevicePath)
        capabilities = device.capabilities(verbose=False, absinfo=False)
        list_cap = capabilities.items()
        for i in list_cap:
            if i[0] == 3:
                for x in i[1]:
                    if device.absinfo(x).max == 1:
                        if x in [0, 16]:
                            abs_z = "abs_%i" % abs_count
                        if x in [1, 17]:
                            abs_x = "abs_%i" % abs_count
                    abs_count = abs_count + 1
        uniqID = "0x{:04x}{:04x}{:04x}{:04x}{:04x}{:04x}0000000{:01d}"
        info['id'] = uniqID.format(device.info.bustype,
                                   device.info.vendor, 
                                   device.info.product, 
                                   device.info.version,
                                   controller.AxisCount + 2 * controller.HatCount,
                                   11 if info['isjamma'] else controller.ButtonCount,
                                   controller.SdlIndex)
        info['type'] = 'gamepad'
        info['pad']['up'] = "%s-" % (abs_x)
        info['pad']['down'] = "%s+" % (abs_x)
        info['pad']['left'] = "%s-" % (abs_z)
        info['pad']['right'] = "%s+" % (abs_z)
        info['pad']['start'] = "button_%s" % controller.Start.Id
        info['pad']['select'] = "button_%s" % controller.Select.Id
        info['pad']['hotkey'] = "button_%s" % controller.Hotkey.Id
        if info['isjamma']:
            info['pad']['x'] = "button_%s" % controller.A.Id
            info['pad']['y'] = "button_%s" % controller.B.Id
            info['pad']['a'] = "button_%s" % controller.X.Id
            info['pad']['b'] = "button_%s" % controller.Y.Id
            info['pad']['r1'] = "button_%s" % controller.L1.Id
            info['pad']['l1'] = "button_%s" % controller.R1.Id
        else:
            info['pad']['a'] = "button_%s" % controller.A.Id
            info['pad']['b'] = "button_%s" % controller.B.Id
            info['pad']['x'] = "button_%s" % controller.X.Id
            info['pad']['y'] = "button_%s" % controller.Y.Id
            info['pad']['l1'] = "button_%s" % controller.L1.Id
            info['pad']['r1'] = "button_%s" % controller.R1.Id
        return info

    def generate(self, system: Emulator, playersControllers: ControllerPerPlayer, recalboxOptions: keyValueSettings, args,) -> Command:
        """
        Load, override keys and save back emulator's configuration file
        This way, any modification is kept accross emulator launhes
        """

        if not os.path.exists(recalboxFiles.mednafenConfig):
            os.makedirs(recalboxFiles.mednafenConfig)

        if os.path.exists(recalboxFiles.mednafenConfigFile):
            os.remove(recalboxFiles.mednafenConfigFile)

        controllers = list()
        for index in playersControllers:
            controller = playersControllers[index]
            controllers.append(self.getInfo(controller))

        if system.CRTAdapter:
            resolution_switch = "switchres"
        else:
            resolution_switch = 0

        import jinja2
        templateLoader = jinja2.FileSystemLoader(searchpath="/")
        templateEnv = jinja2.Environment(loader=templateLoader)
        TEMPLATE_FILE = "/usr/lib/python3.11/site-packages/configgen/generators/mednafen/mednafen.cfg.j2"
        template = templateEnv.get_template(TEMPLATE_FILE)
        templateVars = {"controllers": controllers,
                        "resolution_switch": resolution_switch,
                        }
        outputText = template.render(templateVars)

        with open(recalboxFiles.mednafenConfigFile, 'w+') as f:
            f.write(outputText)
            f.close()

        commandArray = [
            recalboxFiles.recalboxBins[system.Emulator],
        ]

        if system.HasArgs:
            commandArray.extend(system.Args)

        commandArray.append(args.rom)

        return Command(videomode=system.VideoMode, array=commandArray)
