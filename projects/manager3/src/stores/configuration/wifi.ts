/**
 * @author Nicolas TESSIER aka Asthonishia
 */
import { defineStore } from 'pinia';
import { CONFIGURATION } from 'src/router/api.routes';
import { FetchOptionsStore } from 'stores/plugins/fetchOptionsStorePlugin';
import { FetchStore } from 'stores/plugins/fetchStorePlugin';
import { PostStore } from 'stores/plugins/postStorePlugin';
import { WifiConfigOptionsResponse, WifiConfigResponse } from 'stores/configuration/wifi.d';

export interface WifiStoreState extends FetchStore, PostStore, FetchOptionsStore {
  _baseUrl: string;
  _wifiOptions: WifiConfigOptionsResponse;
  wifi: WifiConfigResponse;
}

export const useWifiStore = defineStore('wifi', {
  state: () => ({
    _baseUrl: CONFIGURATION.wifi,
    _wifiOptions: {
      region: {
        allowedStringList: [''],
      },
      priority: {
        lowerValue: 0,
        higherValue: 20,
      },
      netmask: {
        allowedChars: '',
      },
      ip: {
        allowedChars: '',
      },
      gateway: {
        allowedChars: '',
      },
      nameservers: {
        allowedChars: '',
      },
    },
    wifi: {
      enabled: {
        value: false,
      },
      region: {
        value: 'JP',
      },
      priority: {},
    },
  } as WifiStoreState),

  getters: {
    regionOptions: (state) => state._wifiOptions.region.allowedStringList.sort(),
    priorityOptions: (state) => state._wifiOptions.priority,
  },
});
