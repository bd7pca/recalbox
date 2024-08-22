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
  ScraperConfigOptionsResponse,
  ScraperConfigResponse,
} from 'stores/configuration/scraper.d';

export interface ScraperStoreState extends FetchStore, PostStore, FetchOptionsStore {
  _baseUrl: string;
  _scraperOptions: ScraperConfigOptionsResponse;
  scraper: ScraperConfigResponse;
}

export const useScraperStore = defineStore('scraper', {
  state: () => ({
    _baseUrl: CONFIGURATION.scraper,
    _scraperOptions: {
      'screenscraper.media': {
        allowedStringList: [''],
      },
      getnamefrom: {
        allowedStringList: [''],
      },
      'screenscraper.language': {
        allowedStringList: [''],
        displayableStringList: [''],
      },
      'screenscraper.region': {
        allowedStringList: [''],
        displayableStringList: [''],
      },
      'screenscraper.thumbnail': {
        allowedStringList: [''],
      },
      'screenscraper.video': {
        allowedStringList: [''],
      },
      source: {
        allowedStringList: [''],
        displayableStringList: [''],
      },
      'screenscraper.regionPriority': {
        allowedStringList: [''],
      },
    },
    scraper: {
      getnamefrom: {},
      extractregionfromfilename: {},
      source: {
        value: 'ScreenScraper',
      },
      auto: {
        value: true,
      },
      'screenscraper.user': {
        value: '',
      },
      'screenscraper.password': {
        value: '',
      },
      'screenscraper.manual': {
        value: false,
      },
      'screenscraper.maps': {
        value: false,
      },
      'screenscraper.p2k': {
        value: false,
      },
    },
  } as ScraperStoreState),

  getters: {
    mediaOptions: (state) => selectTranslate(state._scraperOptions['screenscraper.media'], 'settings.scraper.screenscraper.medias.media'),
    languageOptions: (state) => formatStringList(state._scraperOptions['screenscraper.language']),
    regionOptions: (state) => formatStringList(state._scraperOptions['screenscraper.region']),
    thumbnailOptions: (state) => selectTranslate(state._scraperOptions['screenscraper.thumbnail'], 'settings.scraper.screenscraper.medias.thumbnail'),
    videoOptions: (state) => selectTranslate(state._scraperOptions['screenscraper.video'], 'settings.scraper.screenscraper.medias.video'),
    getNameFromOptions: (state) => selectTranslate(state._scraperOptions.getnamefrom, 'settings.scraper.settings.getNameFrom'),
    sourceOptions: (state) => formatStringList(state._scraperOptions.source),
    regionPriorityOptions: (state) => selectTranslate(state._scraperOptions['screenscraper.regionPriority'], 'settings.scraper.screenscraper.i18n.regionPriority'),
  },
});
