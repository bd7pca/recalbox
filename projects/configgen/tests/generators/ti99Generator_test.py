#!/usr/bin/env python3
import pytest
from configgen.Emulator import Emulator
from configgen.generators.ti99sim.ti99Generator import TI99Generator
from configgen.settings.keyValueSettings import keyValueSettings
from tests.generators.FakeArguments import Arguments

@pytest.fixture
def emulator():
    return TI99Generator()

@pytest.fixture
def system():
    return Emulator(name='ti99sim', videoMode='1920x1080', ratio='auto', emulator='ti99sim', core='ti99sim')

@pytest.mark.usefixtures("controller_configuration")
def test_simple_generate_ti99sim(emulator, system, controller_configuration):
    command = emulator.generate(system, controller_configuration, keyValueSettings("", False), Arguments('path/to/test'))
    assert command.videomode == '1920x1080'
    assert command.array == ['/usr/bin/ti99sim/ti99sim-sdl', '--joystick1=1',
                             '--dsk1=tests/tmp/savedir/ti994a/disks/savedisk1.dsk',
                             '--dsk2=tests/tmp/savedir/ti994a/disks/savedisk2.dsk',
                             '--dsk3=tests/tmp/savedir/ti994a/disks/savedisk3.dsk',
                             '--bilinear', '--hotkey=10', '--start=9',
                             'path/to/test']
