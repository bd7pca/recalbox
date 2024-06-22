#!/usr/bin/env python
import shutil
from pathlib import Path

import pytest
import configgen.generators.libretro.libretroConfigurations as libretroConfigurations
import configgen.generators.libretro.libretroGenerator as libretroGenerator
import configgen.generators.libretro.libretroLightGuns as libretroLightGuns
import configgen.generators.libretro.libretroControllers as libretroControllers
from configgen.Command import Command
from configgen.Emulator import Emulator, ExtraArguments
from configgen.crt.Mode import Mode
from configgen.generators.libretro.libretroGenerator import LibretroGenerator
from configgen.settings.keyValueSettings import keyValueSettings
import configgen.controllers.controller as controllersConfig
from tests.Givens import givenThoseFiles
from tests.generators.FakeArguments import Arguments
from unittest.mock import MagicMock, patch


def function_returning_list():
    return ('toto')

@pytest.fixture
def emulator():
    libretroConfigurations.recalboxFiles.retroarchRoot = 'tests/tmp/ra'
    libretroConfigurations.recalboxFiles.retroarchCustom = 'tests/tmp/ra-custom.cfg'
    libretroConfigurations.recalboxFiles.retroarchCoreCustom = 'tests/tmp/ra-core-custom.cfg'
    libretroGenerator.recalboxFiles.BIOS = 'tests/tmp/bios/'
    libretroLightGuns.esLightGun = 'tests/resources/lightgun.cfg'
    libretroLightGuns.GAME_INFO_PATH = 'tests/resources/es_state.inf'

#    map_controller_buttons_mock = MagicMock(return_value=fake_button_mapping())
#    libretroControllers.LibretroControllers._MapControllerButtons = map_controller_buttons_mock

    return LibretroGenerator()


@pytest.fixture
def emulator_mayflash():
    libretroLightGuns.recalboxFiles.esLightGun = 'tests/tmp/lightgun.cfg'
    libretroConfigurations.recalboxFiles.retroarchRoot = 'tests/tmp/ra'
    libretroConfigurations.recalboxFiles.retroarchCustom = 'tests/tmp/ra-custom.cfg'
    libretroConfigurations.recalboxFiles.retroarchCoreCustom = 'tests/tmp/ra-core-custom.cfg'
    libretroGenerator.recalboxFiles.BIOS = 'tests/tmp/bios/'
    shutil.copyfile('tests/resources/lightgun.cfg', 'tests/tmp/lightgun.cfg')

    return LibretroGenerator()


@pytest.fixture
def system_nes():
    return Emulator(name='nes', videoMode='1920x1080', ratio='auto', emulator='libretro', core='fceumm')


@pytest.fixture
def system_gb_with_overlays():
    gb = Emulator(name='gb', videoMode='1920x1080', ratio='auto', emulator='libretro', core='gb')
    recalbox_conf = keyValueSettings("", True)
    recalbox_conf.setString("global.recalboxoverlays", "1")
    gb.configure(recalbox_conf, ExtraArguments("", "", "", "", "", "", "", "", "", "", "", "", "", ""))
    return gb


@pytest.fixture
def system_snes():
    return Emulator(name='snes', videoMode='1920x1080', ratio='auto', emulator='libretro', core='snes9x')


@pytest.fixture
def system_px68k():
    return Emulator(name='x68000', videoMode='1920x1080', ratio='auto', emulator='libretro', core='px68k')


@pytest.fixture
def system_quasi88():
    return Emulator(name='pc88', videoMode='1920x1080', ratio='auto', emulator='libretro', core='quasi88')


@pytest.mark.usefixtures("controller_configuration")
def test_simple_generate_snes(emulator, system_snes, controller_configuration):
    command = emulator.generate(system_snes, controller_configuration, keyValueSettings("", False),
                                Arguments('path/to/test'))
    assert command.videomode == '1920x1080'
    assert command.array == ['/usr/bin/retroarch', '-L', '/usr/lib/libretro/snes9x_libretro.so',
                             '--config', 'tests/tmp/ra-custom.cfg',
                             '--appendconfig', 'tests/tmp/ra-custom.cfg.overrides.cfg',
                             'path/to/test']


@pytest.mark.usefixtures("controller_configuration")
def test_simple_generate_nes_mayflash(emulator_mayflash, system_nes, controller_configuration, mocker):
    mocker.patch('os.path.exists', return_value=True)
    command = emulator_mayflash.generate(system_nes, controller_configuration, keyValueSettings("", False),
                                         Arguments('path/to/duckhunt'))
    assert command.videomode == '1920x1080'
    assert command.array == ['/usr/bin/retroarch', '-L', '/usr/lib/libretro/fceumm_libretro.so',
                             '--config', 'tests/tmp/ra-custom.cfg',
                             '--appendconfig', 'tests/tmp/ra-custom.cfg.overrides.cfg',
                             'path/to/duckhunt']


@pytest.mark.usefixtures("controller_configuration")
def test_simple_generate_px68k_hdd(emulator, system_px68k, controller_configuration, mocker):
    mocker.patch('os.path.getsize', return_value=2097152)
    command = emulator.generate(system_px68k, controller_configuration, keyValueSettings("", False),
                                Arguments('path/to/test'))
    assert command.videomode == '1920x1080'
    assert command.array == ['/usr/bin/retroarch', '-L', '/usr/lib/libretro/px68k_libretro.so',
                             '--config', 'tests/tmp/ra-custom.cfg',
                             '--appendconfig', 'tests/tmp/ra-custom.cfg.overrides.cfg',
                             'path/to/test']


@pytest.mark.usefixtures("controller_configuration")
def test_simple_generate_px68k_floppy(emulator, system_px68k, controller_configuration, mocker):
    mocker.patch('os.path.getsize', return_value=720000)
    command = emulator.generate(system_px68k, controller_configuration, keyValueSettings("", False),
                                Arguments('path/to/test'))
    assert command.videomode == '1920x1080'
    assert command.array == ['/usr/bin/retroarch', '-L', '/usr/lib/libretro/px68k_libretro.so',
                             '--config', 'tests/tmp/ra-custom.cfg',
                             '--appendconfig', 'tests/tmp/ra-custom.cfg.overrides.cfg',
                             'path/to/test']


@pytest.mark.usefixtures("controller_configuration")
def test_simple_generate_quasi88(emulator, system_quasi88, controller_configuration):
    command = emulator.generate(system_quasi88, controller_configuration, keyValueSettings("", False),
                                Arguments('path/to/test'))
    assert command.videomode == '1920x1080'
    assert command.array == ['/usr/bin/retroarch', '-L', '/usr/lib/libretro/quasi88_libretro.so',
                             '--config', 'tests/tmp/ra-custom.cfg',
                             '--appendconfig', 'tests/tmp/ra-custom.cfg.overrides.cfg',
                             'path/to/test']


@pytest.mark.usefixtures("controller_configuration")
def test_simple_generate_quasi88_multi_disk_1(emulator, system_quasi88, controller_configuration, mocker):
    mocker.patch("glob.glob", return_value=['path/to/test(Disk 1 of 5).zip',
                                            'path/to/test(Disk 2 of 5).zip',
                                            'path/to/test(Disk 3 of 5).zip',
                                            'path/to/test(Disk 4 of 5).zip',
                                            'path/to/test(Disk 5 of 5).zip'])
    command = emulator.generate(system_quasi88, controller_configuration, keyValueSettings("", False),
                                Arguments('path/to/test(Disk 1 of 5).zip'))
    assert command.videomode == '1920x1080'
    assert command.array == ['/usr/bin/retroarch', '-L', '/usr/lib/libretro/quasi88_libretro.so',
                             '--config', 'tests/tmp/ra-custom.cfg',
                             '--appendconfig', 'tests/tmp/ra-custom.cfg.overrides.cfg',
                             '--subsystem', 'pc88_5_disk',
                             'path/to/test(Disk 1 of 5).zip',
                             'path/to/test(Disk 2 of 5).zip',
                             'path/to/test(Disk 3 of 5).zip',
                             'path/to/test(Disk 4 of 5).zip',
                             'path/to/test(Disk 5 of 5).zip']


@pytest.mark.usefixtures("controller_configuration")
def test_simple_generate_quasi88_multi_disk_2(emulator, system_quasi88, controller_configuration, mocker):
    mocker.patch("glob.glob", return_value=['path/to/test(Disk 1 of 5)(Disk A).zip',
                                            'path/to/test(Disk 2 of 5)(Disk B).zip',
                                            'path/to/test(Disk 3 of 5)(Disk C).zip',
                                            'path/to/test(Disk 4 of 5)(Disk D).zip',
                                            'path/to/test(Disk 5 of 5)(Disk E).zip'])
    command = emulator.generate(system_quasi88, controller_configuration, keyValueSettings("", False),
                                Arguments('path/to/test(Disk 1 of 5)(Disk A).zip'))
    assert command.videomode == '1920x1080'
    assert command.array == ['/usr/bin/retroarch', '-L', '/usr/lib/libretro/quasi88_libretro.so',
                             '--config', 'tests/tmp/ra-custom.cfg',
                             '--appendconfig', 'tests/tmp/ra-custom.cfg.overrides.cfg',
                             '--subsystem', 'pc88_5_disk',
                             'path/to/test(Disk 1 of 5)(Disk A).zip',
                             'path/to/test(Disk 2 of 5)(Disk B).zip',
                             'path/to/test(Disk 3 of 5)(Disk C).zip',
                             'path/to/test(Disk 4 of 5)(Disk D).zip',
                             'path/to/test(Disk 5 of 5)(Disk E).zip']



@pytest.mark.usefixtures("controller_configuration")
def test_sgb_enabled_configure_core_for_sgb(mocker, emulator, controller_configuration):
    recalbox_conf = keyValueSettings("", True)

    gb = Emulator(name='gb', videoMode='1920x1080', ratio='auto', emulator='libretro', core='gb')
    gb.configure(recalbox_conf, ExtraArguments("", "", "", "", "", "", "", "", "", "", "", "", "", sgb=True))

    emulator.generate(gb, controller_configuration, recalbox_conf,
                                             Arguments('path/to/rom.zip'))

    retroarchConf = Path(libretroConfigurations.recalboxFiles.retroarchCustom).read_text()
    coreConf = Path(libretroConfigurations.recalboxFiles.retroarchCoreCustom).read_text()
    assert 'aspect_ratio_index = "22"' in retroarchConf
    assert 'mgba_gb_model = "Super Game Boy"' in coreConf
    assert 'mgba_sgb_borders = "ON"' in coreConf
    assert 'mesen-s_gbmodel = "Super Game Boy"' in coreConf


@pytest.mark.usefixtures("controller_configuration")
def test_sgb_disabled_configure_core_for_sgb(mocker, emulator, controller_configuration):
    recalbox_conf = keyValueSettings("", True)
    recalbox_conf.setString("global.ratio", "auto")
    gb = Emulator(name='gb', videoMode='1920x1080', ratio='auto', emulator='libretro', core='gb')
    gb.configure(recalbox_conf, ExtraArguments("", "", "", "", "", "", "", "", "", "", "", "", "", sgb=False))

    emulator.generate(gb, controller_configuration, recalbox_conf,
                                             Arguments('path/to/rom.zip'))

    retroarchConf = Path(libretroConfigurations.recalboxFiles.retroarchCustom).read_text()
    coreConf = Path(libretroConfigurations.recalboxFiles.retroarchCoreCustom).read_text()
    assert 'aspect_ratio_index' not in retroarchConf
    assert 'mgba_gb_model = "Autodetect"' in coreConf
    assert 'mgba_sgb_borders = "OFF"' in coreConf
    assert 'mesen-s_gbmodel = "Auto"' in coreConf

def test_naomi2_on_rpi5_set_alpha_sorting_per_strip(mocker, emulator, controller_configuration):
    mocker.patch('configgen.utils.architecture.Architecture.isPi5', return_value=True)

    recalbox_conf = keyValueSettings("", True)
    naomi2 = Emulator(name='naomi2', videoMode='1920x1080', ratio='auto', emulator='libretro', core='flycast-next')
    naomi2.configure(recalbox_conf, ExtraArguments("", "", "", "", "", "", "", "", "", "", "", "", ""))

    emulator.generate(naomi2, controller_configuration, recalbox_conf,
                                             Arguments('path/to/rom.zip'))

    coreConf = Path(libretroConfigurations.recalboxFiles.retroarchCoreCustom).read_text()
    assert 'reicast_alpha_sorting = "per-strip (fast, least accurate)"' in coreConf
    assert 'reicast_anisotropic_filtering = "2"' in coreConf
    assert 'reicast_sh4clock = "300"' in coreConf

    naomi = Emulator(name='naomi', videoMode='1920x1080', ratio='auto', emulator='libretro', core='flycast-next')
    naomi.configure(recalbox_conf, ExtraArguments("", "", "", "", "", "", "", "", "", "", "", "", ""))

    emulator.generate(naomi, controller_configuration, recalbox_conf,
                                             Arguments('path/to/rom.zip'))

    coreConf = Path(libretroConfigurations.recalboxFiles.retroarchCoreCustom).read_text()
    assert 'reicast_alpha_sorting = "per-triangle (normal)"' in coreConf
    assert 'reicast_anisotropic_filtering = "4"' in coreConf
    assert 'reicast_sh4clock = "200"' in coreConf


def test_hd_mode_change_core(mocker, emulator, controller_configuration):
    mocker.patch('configgen.utils.architecture.Architecture.isPi5', return_value=True)

    recalbox_conf = keyValueSettings("", True)
    recalbox_conf.setBool("global.hdmode", True)
    recalbox_conf.setBool("global.widescreenmode", True)

    dreamcast = Emulator(name='dreamcast', videoMode='1920x1080', ratio='auto', emulator='libretro', core='badcore')
    dreamcast.configure(recalbox_conf, ExtraArguments("", "", "", "", "", "", "", "", "", "", "", "", ""))

    command = emulator.generate(dreamcast, controller_configuration, recalbox_conf,
                                             Arguments('path/to/rom.zip'))

    coreConf = Path(libretroConfigurations.recalboxFiles.retroarchCoreCustom).read_text()
    assert 'reicast_internal_resolution = "1024x768"' in coreConf
    assert 'reicast_widescreen_hack = "enabled"' in coreConf
    assert '/usr/lib/libretro/flycast_libretro.so' in command.array


def test_widescreen_mode_disabled_tate(mocker, emulator, controller_configuration):
    mocker.patch('configgen.utils.architecture.Architecture.isPi5', return_value=True)

    recalbox_conf = keyValueSettings("", True)
    recalbox_conf.setBool("global.hdmode", True)
    recalbox_conf.setBool("global.widescreenmode", True)

    dreamcast = Emulator(name='dreamcast', videoMode='1920x1080', ratio='auto', emulator='libretro', core='badcore')
    dreamcast.configure(recalbox_conf, ExtraArguments("", "", "", "", "", "", "", "", "", "", "", "", "", rotation=1))

    command = emulator.generate(dreamcast, controller_configuration, recalbox_conf,
                                             Arguments('path/to/rom.zip'))

    print(command.array)
    coreConf = Path(libretroConfigurations.recalboxFiles.retroarchCoreCustom).read_text()
    assert 'reicast_internal_resolution = "1024x768"' in coreConf
    assert 'reicast_widescreen_hack = "disabled"' in coreConf
    assert '/usr/lib/libretro/flycast_libretro.so' in command.array

