/**
 * @author Nicolas TESSIER aka Asthonishia
 */
import { defineStore } from 'pinia';
import { useTools } from 'src/composables/useTools';
import { FetchOptionsStore } from 'stores/plugins/fetchOptionsStorePlugin';
import { FetchStore } from 'stores/plugins/fetchStorePlugin';
import { PostStore } from 'stores/plugins/postStorePlugin';
import { AudioConfigOptionsResponse, AudioConfigResponse } from 'stores/configuration/audio.d';
import { CONFIGURATION } from 'src/router/api.routes';

const { displayableStringListToSelectOptions } = useTools();

export interface AudioStoreState extends FetchStore, PostStore, FetchOptionsStore {
  _baseUrl: string;
  _audioOptions: AudioConfigOptionsResponse;
  audio: AudioConfigResponse;
}

export const useAudioStore = defineStore('audio', {
  state: () => ({
    _baseUrl: CONFIGURATION.audio,
    _audioOptions: {
      device: {
        allowedStringList: [''],
        displayableStringList: [''],
      },
      volume: {
        lowerValue: 0,
        higherValue: 100,
      },
      'music.volume': {
        lowerValue: 0,
        higherValue: 100,
      },
      mode: {
        allowedStringList: [''],
      },
    },
    audio: {
      volume: {
        value: 90,
      },
      bgmusic: {
        value: true,
      },
    },
  } as AudioStoreState),

  getters: {
    deviceOptions: (state) => displayableStringListToSelectOptions(state._audioOptions.device),
    volumeOptions: (state) => state._audioOptions.volume,
    musicVolumeOptions: (state) => state._audioOptions['music.volume'],
    modeOptions: (state) => state._audioOptions.mode.allowedStringList,
  },
});
