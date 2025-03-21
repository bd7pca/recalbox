#!/usr/bin/env python3
import pytest
from configgen.Emulator import Emulator
import configgen.generators.sdlpop.sdlpopGenerator as sdlpopGenerator
from configgen.generators.sdlpop.sdlpopGenerator import SdlpopGenerator
from configgen.settings.keyValueSettings import keyValueSettings
from tests.generators.FakeArguments import Arguments

@pytest.fixture
def emulator():
    sdlpopGenerator.SdlpopGenerator.configFile = 'tests/tmp/sdlpop.ini'
    sdlpopGenerator.SdlpopGenerator.controllersFile = 'tests/tmp/recalbox/gamecontrollerdb.txt'
    return SdlpopGenerator()

@pytest.fixture
def system():
    return Emulator(name='sdlpop', videoMode='1920x1080', ratio='auto', emulator='sdlpop', core='sdlpop')

@pytest.mark.usefixtures("controller_configuration")
def test_simple_generate_sdlpop(emulator, system, controller_configuration):
    command = emulator.generate(system, controller_configuration, keyValueSettings("", False), Arguments('path/to/test'))
    assert command.videomode == '1920x1080'
    assert command.array == ['/usr/bin/prince', 'path/to/test']
