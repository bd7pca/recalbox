#!/usr/bin/env python3
import pytest
from configgen.Emulator import Emulator
from configgen.generators.vvvvvv.vvvvvvGenerator import VvvvvvGenerator
from configgen.settings.keyValueSettings import keyValueSettings
from tests.generators.FakeArguments import Arguments

@pytest.fixture
def emulator():
    return VvvvvvGenerator()

@pytest.fixture
def system():
    return Emulator(name='vvvvvv', videoMode='1920x1080', ratio='auto', emulator='vvvvvv', core='vvvvvv')

@pytest.mark.usefixtures("controller_configuration")
def test_simple_generate_vvvvvv(emulator, system, mocker, controller_configuration, fake_process):  # NOQA
    command = emulator.generate(system, controller_configuration, keyValueSettings("", False), Arguments('path/to/test'))
    assert command.videomode == '1920x1080'
    assert command.array == ['/usr/bin/vvvvvv/VVVVVV',
                             '-basedir', '/recalbox/share/saves/vvvvvv/',
                             "-assets", '/recalbox/share/roms/ports/vvvvvv/data.zip']
