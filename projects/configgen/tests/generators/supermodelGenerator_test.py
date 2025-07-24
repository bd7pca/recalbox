#!/usr/bin/env python
import pytest
from configgen.Emulator import Emulator
import configgen.generators.supermodel.supermodelGenerator as supermodelGenerator
from configgen.generators.supermodel.supermodelGenerator import SupermodelGenerator
from configgen.settings.keyValueSettings import keyValueSettings
from tests.generators.FakeArguments import Arguments


@pytest.fixture
def emulator():
    supermodelGenerator.SupermodelGenerator.configFile = 'tests/resources/ConfigModel3.ini'
    supermodelGenerator.SupermodelGenerator.configFile = 'tests/resources/ConfigModel3.ini'
    supermodelGenerator.SupermodelGenerator.controlsFile = 'tests/tmp/supermodel.ini'

    return SupermodelGenerator()


@pytest.fixture
def system():
    return Emulator(name='supermodel', videoMode='1920x1080', ratio='auto', emulator='supermodel', core='supermodel')


@pytest.mark.usefixtures("controller_configuration")
def test_simple_generate_supermodel(emulator, system, mocker, controller_configuration, fake_process):
    fake_process.register_subprocess(
        ["tvservice -s"],
        stdout=['[{ "code":1, "width":1920, "height":1080 }]']
    )
    mocker.patch('platform.machine', return_value='x86_64')
    command = emulator.generate(system, controller_configuration, keyValueSettings("", False), Arguments('path/to/test'))
    assert command.videomode == '1920x1080'
    assert command.array == ['/usr/bin/supermodel', 'path/to/test',
                             '-sound-volume=100', '-music-volume=100',
                             '-no-flip-stereo', '-sound',
                             '-dsb', '-new-scsp',
                             '-fullscreen', '-res=1920,1080',
                             '-ss=1', '-no-wide-screen',
                             '-upscalemode=0', '-throttle',
                             '-vsync', '-crosshairs=1',
                             '-no-multi-texture', '-legacy3d',
                             '-gpu-multi-threaded', '-ppc-frequency=100',
                             '-log-output=/recalbox/share/system/configs/model3/Supermodel.log',
                             '-log-level=info']
