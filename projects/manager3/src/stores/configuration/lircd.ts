/**
 * @author Pit64
 */
import { defineStore } from 'pinia';
import { CONFIGURATION } from 'src/router/api.routes';
import { FetchStore } from 'stores/plugins/fetchStorePlugin';
import { PostStore } from 'stores/plugins/postStorePlugin';
import {
  LircdConfigOptionsResponse,
  LircdConfigResponse,
} from 'stores/types/lircd';

export interface LircdStoreState extends FetchStore, PostStore {
  _baseUrl: string;
  _lircdOptions: LircdConfigOptionsResponse;
  lircd: LircdConfigResponse;
}

export const useLircdStore = defineStore('lircd', {
  state: () => ({
    _baseUrl: CONFIGURATION.lircd,
    _lircdOptions: {},
    lircd: {
      enabled: {
        value: true,
      },
    },
  } as LircdStoreState),

  getters: {},
});
