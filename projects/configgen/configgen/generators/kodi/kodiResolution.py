#!/usr/bin/env python3
from abc import ABC
from configgen.Emulator import Emulator
from configgen.generators.Generator import Generator
from configgen.utils.resolutions import ResolutionParser


class KodiResolution(Generator, ABC):
    @staticmethod
    def transform(system: Emulator) -> str:
        resolution = ResolutionParser(system.VideoMode)
        if not resolution.isSet:
            return ""
        return "{}{}060.00000{}std".format("{}".format(resolution.width).rjust(5, "0"),
                                            "{}".format(resolution.height).rjust(5, "0"),
                                            "p" if resolution.progressive else "i")
