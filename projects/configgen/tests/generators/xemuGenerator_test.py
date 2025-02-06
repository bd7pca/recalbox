#!/usr/bin/env python
import pytest
from configgen.Emulator import Emulator
import configgen.generators.xemu.xemuGenerator as xemuGenerator
from configgen.generators.xemu.xemuGenerator import XemuGenerator
from configgen.settings.keyValueSettings import keyValueSettings
from tests.generators.FakeArguments import Arguments

@pytest.fixture
def emulator(fake_process):
    emulator_instance = XemuGenerator()
    emulator_instance.configFile = 'tests/tmp/xemu.toml'
    return emulator_instance


@pytest.fixture
def system():
    return Emulator(name='xbox', videoMode='16', ratio='auto', emulator='xemu', core='xemu')


def test_simple_generate(emulator, system, mocker):
    mocker.patch("os.path.exists", return_value=True)
    command = emulator.generate(system, dict(), keyValueSettings("", False), Arguments('path/to/test'))
    assert command.videomode == '16'
    assert command.array == ['/usr/bin/xemu', '-config_path', 'tests/tmp/xemu.toml']
