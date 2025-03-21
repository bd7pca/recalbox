#!/usr/bin/env python3
from configgen.controllers.controller import ControllerPerPlayer


class VpinballControllers:

    def __init__(self, controllers: ControllerPerPlayer):
        self.controllers = controllers

    def Start(self):
        for index, controller in self.controllers.items():
            if controller.HasStart:
                return controller.Start.Id
            return -1
        return None

    def HotKey(self):
        for index, controller in self.controllers.items():
            if controller.HasHotkey:
                return controller.Hotkey.Id
            return -1
        return None
