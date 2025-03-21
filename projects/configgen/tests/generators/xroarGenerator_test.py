#!/usr/bin/env python3
import pytest
from configgen.Emulator import Emulator
import configgen.generators.xroar.xroarGenerator as xroarGenerator
from configgen.generators.xroar.xroarGenerator import XroarGenerator
from configgen.settings.keyValueSettings import keyValueSettings
from tests.generators.FakeArguments import Arguments

@pytest.fixture
def emulator():
    xroarGenerator.XroarGenerator.snapshotFolder = 'tests/tmp/xroar/snapshots'
    xroarGenerator.XroarGenerator.printerFolder = 'tests/tmp/xroar/printer'
    return XroarGenerator()

@pytest.fixture
def system():
    return Emulator(name='xroar', videoMode='1920x1080', ratio='auto', emulator='xroar', core='xroar')

@pytest.mark.usefixtures("controller_configuration")
def test_simple_generate_xroar(emulator, system, controller_configuration):
    command = emulator.generate(system, controller_configuration, keyValueSettings("", False), Arguments('path/to/test'))
    assert command.videomode == '1920x1080'
    assert command.array == ['/usr/bin/xroar', '-vo', 'sdl', '-ui', 'sdl', '-ao', 'pulse',
                             '-rompath', 'tests/tmp/bios/virtual',
                             '-snappath', 'tests/tmp/xroar/snapshots/test.sna',
                             '-default-machine', 'coco',
                             '-lp-file', 'tests/tmp/xroar/printer/test.txt',
                             '-gl-filter', 'linear',
                             '-joy-hotkey', '10',
                             '-joy-start', '9', 'path/to/test']
