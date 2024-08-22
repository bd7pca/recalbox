/**
 * @author Nicolas TESSIER aka Asthonishia
 */
import { defineStore } from 'pinia';
import { formatStringList } from 'src/utils/formatStringList';
import { selectTranslate } from 'src/utils/selectTranslate';
import { CONFIGURATION } from 'src/router/api.routes';
import { FetchOptionsStore } from 'stores/plugins/fetchOptionsStorePlugin';
import { FetchStore } from 'stores/plugins/fetchStorePlugin';
import { PostStore } from 'stores/plugins/postStorePlugin';
import {
  SystemConfigOptionsResponse,
  SystemConfigResponse,
} from 'stores/configuration/system.d';

export interface SystemStoreState extends FetchStore, PostStore, FetchOptionsStore {
  _baseUrl: string;
  _systemOptions: SystemConfigOptionsResponse;
  system: SystemConfigResponse;
}

export const useSystemStore = defineStore('system', {
  state: () => ({
    _baseUrl: CONFIGURATION.system,
    _systemOptions: {
      language: {
        allowedStringList: [''],
        displayableStringList: [''],
      },
      kblayout: {
        allowedStringList: [''],
        displayableStringList: [''],
      },
      timezone: {
        allowedStringList: [''],
      },
      'emulators.specialkeys': {
        allowedStringList: [''],
      },
      'es.videomode': {
        allowedStringList: [''],
        displayableStringList: [''],
      },
      'splash.length': {
        lowerValue: -1,
        higherValue: 300,
      },
      'splash.select': {
        allowedStringList: [''],
      },
      'power.switch': {
        allowedStringList: [''],
      },
      'secondminitft.type': {
        allowedStringList: [''],
      },
      'secondminitft.resolution': {
        allowedStringList: [''],
      },
      'secondminitft.backlightcontrol': {
        lowerValue: 0,
        higherValue: 100,
      },
      'externalscreen.prefered': {
        allowedChars: '',
      },
      'externalscreen.forceresolution': {
        allowedChars: '',
      },
      'externalscreen.forcefrequency': {
        allowedChars: '',
      },
      hostname: {
        allowedChars: '',
      },
    },
    system: {
      language: {
        value: 'fr_FR',
      },
      'fbcp.enabled': {
        value: false,
      },
      'splash.length': {
        value: -1,
      },
      'splash.select': {
        value: 'all',
      },
      'manager.enabled': {
        value: true,
      },
      'emulators.specialkeys': {
        value: 'default',
      },
      hostname: {
        value: 'RECALBOX',
      },
      'samba.enabled': {
        value: true,
      },
      'virtual-gamepads.enabled': {
        value: true,
      },
      'ssh.enabled': {
        value: true,
      },
      'secondminitft.enabled': {
        value: false,
      },
      displaybyfilename: {
        value: false,
      },
      kblayout: {
        value: 'us',
      },
      'power.switch': {
        value: '',
      },
      'es.videomode': {
        value: '',
      },
      'es.force43': {
        value: false,
      },
      'splash.enabled': {
        value: true,
      },
    },
  } as SystemStoreState),

  getters: {
    languageOptions: (state) => formatStringList(state._systemOptions.language),
    kblayoutOptions: (state) => formatStringList(state._systemOptions.kblayout),
    timezoneOptions: (state) => state._systemOptions.timezone.allowedStringList.sort(),
    specialkeysOptions: (state) => selectTranslate(state._systemOptions['emulators.specialkeys'], 'settings.system.specialKey'),
    esVideomodeOptions: (state) => formatStringList(state._systemOptions['es.videomode']),
    splashLengthOptions: (state) => state._systemOptions['splash.length'],
    splashSelectOptions: (state) => selectTranslate(state._systemOptions['splash.select'], 'settings.system.splashScreen.splashSelect'),
    powerSwitchOptions: (state) => selectTranslate(state._systemOptions['power.switch'], 'settings.system.power.switch'),
    secondminitftTypeOptions: (state) => selectTranslate(state._systemOptions['secondminitft.type'], 'settings.system.secondminitft.type'),
    secondminitftResolutionOptions: (state) => selectTranslate(state._systemOptions['secondminitft.resolution'], 'settings.system.secondminitft.resolution'),
    secondminitftBacklightDurationOptions: (state) => state._systemOptions['secondminitft.backlightcontrol'],
  },
});
