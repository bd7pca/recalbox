#!/usr/bin/env python3
from abc import ABCMeta, abstractmethod

from configgen.Command import Command
from configgen.Emulator import Emulator
from configgen.controllers.controller import ControllerPerPlayer
from configgen.settings.keyValueSettings import keyValueSettings

class Generator(object, metaclass=ABCMeta):
    @abstractmethod
    def generate(self, system: Emulator, playersControllers: ControllerPerPlayer, recalboxOptions: keyValueSettings, args) -> Command:
        pass
