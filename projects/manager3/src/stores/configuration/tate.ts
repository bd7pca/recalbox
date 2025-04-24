/**
 * @author Pit64
 */
import { defineStore } from 'pinia';
import { CONFIGURATION } from 'src/router/api.routes';
import { TateConfigOptionsResponse, TateConfigResponse } from 'stores/configuration/tate.d';
import { useTools } from 'composables/useTools';

const { allowedStringListToSelectOptions } = useTools();

export interface TateStoreState {
  _baseUrl: string;
  _tateOptions: TateConfigOptionsResponse;
  tate: TateConfigResponse;
}

export const useTateStore = defineStore('tate', {
  state: () => ({
    _baseUrl: CONFIGURATION.tate,
    _tateOptions: {
      gamerotation: {
        allowedStringList: [''],
      },
    },
    tate: {
      gamerotation: {
        value: '0',
      },
    },
  } as TateStoreState),

  getters: {
    gameRotationOptions: (state) => allowedStringListToSelectOptions(state._tateOptions.gamerotation),
  },
});
