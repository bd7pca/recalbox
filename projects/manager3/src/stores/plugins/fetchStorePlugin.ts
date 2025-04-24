/**
 * @author Nicolas TESSIER aka Asthonishia
 */
import { PiniaCustomProperties, PiniaPluginContext } from 'pinia';

const FetchStorePlugin = (context: PiniaPluginContext): void | Partial<PiniaCustomProperties> => {
  const allowedStores = [
    'architecture',
    'audio',
    'autorun',
    'bios',
    'controllers',
    'emulationstation',
    'frontend',
    'global',
    'hat',
    'hyperion',
    'kodi',
    'lircd',
    'media',
    'monitoring',
    'music',
    'patreon',
    'pinball',
    'roms',
    'scraper',
    'system',
    'systems',
    'tate',
    'updates',
    'versions',
    'wifi',
    'wifi2',
    'wifi3',
    'system',
    'updates',
  ];

  if (allowedStores.includes(context.store.$id)) {
    return {
      async fetch() {
        try {
          const response = await context.store._apiProvider.get(context.store._baseUrl);
          context.store[context.store.$id] = response.data;
        } catch (error) {
          console.error(error);
        }
      },
    };
  }

  return undefined;
};

export default FetchStorePlugin;
