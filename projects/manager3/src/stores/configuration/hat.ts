/**
 * @author Pit64
 */
import { defineStore } from 'pinia';
import { selectTranslate } from 'src/utils/selectTranslate';
import { CONFIGURATION } from 'src/router/api.routes';
import { FetchOptionsStore } from 'stores/plugins/fetchOptionsStorePlugin';
import { FetchStore } from 'stores/plugins/fetchStorePlugin';
import { PostStore } from 'stores/plugins/postStorePlugin';
import {
  HatConfigOptionsResponse,
  HatConfigResponse,
} from 'stores/configuration/hat.d';

export interface HatStoreState extends FetchStore, PostStore, FetchOptionsStore {
  _baseUrl: string;
  _hatOptions: HatConfigOptionsResponse;
  hat: HatConfigResponse;
}

export const useHatStore = defineStore('hat', {
  state: () => ({
    _baseUrl: CONFIGURATION.hat,
    _hatOptions: {
      'wpaf.board': {
        allowedStringList: [''],
      },
    },
    hat: {
      'wpaf.enabled': {
        value: false,
      },
    },
  } as HatStoreState),

  getters: {
    boardOptions: (state) => selectTranslate(state._hatOptions['wpaf.board'], 'settings.system.hat.wpaf.board'),
  },
});
