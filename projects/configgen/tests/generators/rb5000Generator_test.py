#!/usr/bin/env python3
import pytest
from configgen.Emulator import Emulator
import configgen.generators.rb5000.rb5000Generator as rb5000Generator
from configgen.generators.rb5000.rb5000Generator import RB5000Generator
from configgen.settings.keyValueSettings import keyValueSettings
from tests.generators.FakeArguments import Arguments

@pytest.fixture
def emulator():
    rb5000Generator.RB5000Generator.configFile = 'tests/tmp/rb5000.cfg'
    rb5000Generator.RB5000Generator.printerFile = 'tests/tmp/savedir/rb5000/printer.txt'
    return RB5000Generator()

@pytest.fixture
def system():
    return Emulator(name='rb5000', videoMode='1920x1080', ratio='auto', emulator='rb5000', core='rb5000')

@pytest.mark.usefixtures("controller_configuration")
def test_simple_generate_rb5000(emulator, system, controller_configuration):
    command = emulator.generate(system, controller_configuration, keyValueSettings("", False), Arguments('path/to/test'))
    assert command.videomode == '1920x1080'
    assert command.array == ['/usr/bin/rb5000', '-c', 'tests/tmp/rb5000.cfg',
                             '-f', '-t', 'path/to/test']
