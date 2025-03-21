#!/usr/bin/env python3
import pytest
import shutil
from configgen.Emulator import Emulator
import configgen.generators.mupen.mupenControllers as mupenControllers
import configgen.generators.mupen.mupenConfig as mupenConfig
from configgen.generators.mupen import mupenGenerator
from configgen.generators.mupen.mupenGenerator import MupenGenerator
from configgen.settings.keyValueSettings import keyValueSettings
from tests.generators.FakeArguments import Arguments

@pytest.fixture
def emulator():
    mupenConfig.savesFolder = 'tests/tmp/saves'
    mupenControllers.inputFile = 'tests/tmp/mupen64plus-InputAutoCfg.ini'
    mupenControllers.mappingSystem = 'tests/tmp/mupen64plus-input.xml'
    mupenGenerator.MupenGenerator.configFolder = 'tests/tmp/'
    mupenGenerator.MupenGenerator.customConfigFile = 'tests/tmp/mupen64plus.cfg'
    shutil.copyfile('tests/resources/input.xml', 'tests/tmp/mupen64plus-input.xml')
    return MupenGenerator()

@pytest.fixture
def system_gliden64():
    return Emulator(name='n64', videoMode='1920x1080', ratio='auto', emulator='mupen64plus', core='gliden64')

@pytest.mark.usefixtures("controller_configuration")
def test_simple_generate_mupen_gliden64(emulator, system_gliden64, controller_configuration):
    command = emulator.generate(system_gliden64, controller_configuration, keyValueSettings("", False), Arguments('path/to/test.n64'))
    assert command.videomode == '1920x1080'
    assert command.array == ['/usr/bin/mupen64plus', '--corelib', '/usr/lib/libmupen64plus.so.2.0.0',
                             '--gfx', '/usr/lib/mupen64plus/mupen64plus-video-gliden64.so',
                             '--configdir', 'tests/tmp/',
                             '--datadir', 'tests/tmp/',
                             '--sshotdir', '/recalbox/share/screenshots',
                             '--fullscreen', '--resolution', '1920x1080',
                             'path/to/test.n64',
                             ]
