#!/usr/bin/env python3
import pytest
from configgen.Emulator import Emulator
from configgen.generators.beebem.beebemGenerator import BeebemGenerator
from configgen.settings.keyValueSettings import keyValueSettings
from tests.generators.FakeArguments import Arguments

@pytest.fixture
def emulator():
    return BeebemGenerator()

@pytest.fixture
def system():
    return Emulator(name='beebem', videoMode='1920x1080', ratio='auto', emulator='beebem', core='beebem')

@pytest.mark.usefixtures("controller_configuration")
def test_simple_generate_beebem(emulator, system, controller_configuration):
    command = emulator.generate(system, controller_configuration, keyValueSettings("", False), Arguments('path/to/test'))
    assert command.videomode == '1920x1080'
    assert command.array == ['/usr/bin/Beebem', 'path/to/test']
