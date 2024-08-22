/**
 * @author Nicolas TESSIER aka Asthonishia
 */
import { defineStore } from 'pinia';
import { useTools } from 'src/composables/useTools';
import { CONFIGURATION } from 'src/router/api.routes';
import { FetchOptionsStore } from 'stores/plugins/fetchOptionsStorePlugin';
import { FetchStore } from 'stores/plugins/fetchStorePlugin';
import { PostStore } from 'stores/plugins/postStorePlugin';
import {
  SystemConfigOptionsResponse,
  SystemConfigResponse,
} from 'stores/configuration/system.d';

const { displayableStringListToSelectOptions } = useTools();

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
    languageOptions: (state) => displayableStringListToSelectOptions(state._systemOptions.language),
    kblayoutOptions: (state) => displayableStringListToSelectOptions(state._systemOptions.kblayout),
    timezoneOptions: (state) => state._systemOptions.timezone.allowedStringList.sort(),
    specialkeysOptions: (state) => state._systemOptions['emulators.specialkeys'].allowedStringList.sort(),
    esVideomodeOptions: (state) => displayableStringListToSelectOptions(state._systemOptions['es.videomode']),
    splashLengthOptions: (state) => state._systemOptions['splash.length'],
    splashSelectOptions: (state) => state._systemOptions['splash.select'].allowedStringList.sort(),
    powerSwitchOptions: (state) => state._systemOptions['power.switch'].allowedStringList.sort(),
    secondminitftTypeOptions: (state) => state._systemOptions['secondminitft.type'].allowedStringList.sort(),
    secondminitftResolutionOptions: (state) => state._systemOptions['secondminitft.resolution'].allowedStringList,
    secondminitftBacklightDurationOptions: (state) => state._systemOptions['secondminitft.backlightcontrol'],
  },
});
