#!/usr/bin/env python3
import pytest
from configgen.Emulator import Emulator
import configgen.generators.hatari.hatariGenerator as hatariGenerator
from configgen.generators.hatari.hatariGenerator import HatariGenerator
from configgen.settings.keyValueSettings import keyValueSettings
from tests.generators.FakeArguments import Arguments

@pytest.fixture
def emulator():
    hatariGenerator.HatariGenerator.__ORIGIN_CONFIG_FILE = '/tmp/hatari.cfg.origin'
    hatariGenerator.HatariGenerator.__TARGET_CONFIG_FILE = '/tmp/hatari.cfg'
    return HatariGenerator()

@pytest.fixture
def system():
    return Emulator(name='hatari', videoMode='1920x1080', ratio='auto', emulator='hatari', core='hatari')

@pytest.mark.usefixtures("controller_configuration")
def test_simple_generate_hatari(emulator, system, controller_configuration):
    command = emulator.generate(system, controller_configuration, keyValueSettings("", False), Arguments('path/to/test'))
    assert command.videomode == '1920x1080'
    assert command.array == ['/usr/bin/hatari', '--configfile', '/tmp/hatari.cfg', 'path/to/test']
