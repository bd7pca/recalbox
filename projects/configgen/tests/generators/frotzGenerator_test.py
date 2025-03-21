#!/usr/bin/env python3
import pytest
from configgen.Emulator import Emulator
from configgen.generators.frotz.frotzGenerator import FrotzGenerator
from configgen.settings.keyValueSettings import keyValueSettings
from tests.generators.FakeArguments import Arguments

@pytest.fixture
def emulator():
    emulator_instance = FrotzGenerator()
    emulator_instance.configFile = 'tests/tmp/frotz.ini'
    return emulator_instance

@pytest.fixture
def system():
    return Emulator(name='frotz', videoMode='1920x1080', ratio='auto', emulator='frotz', core='frotz')

@pytest.mark.usefixtures("controller_configuration")
def test_simple_generate_frotz(emulator, system, controller_configuration):
    command = emulator.generate(system, controller_configuration, keyValueSettings("", False), Arguments('path/to/test'))
    assert command.videomode == '1920x1080'
    assert command.array == ['/usr/bin/sfrotz', '-C', 'tests/tmp/frotz.ini', '-F', 'path/to/test']
