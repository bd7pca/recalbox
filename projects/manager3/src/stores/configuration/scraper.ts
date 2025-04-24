/**
 * @author Nicolas TESSIER aka Asthonishia
 */
import { defineStore } from 'pinia';
import { CONFIGURATION } from 'src/router/api.routes';
import { useTools } from 'composables/useTools';
import {
  ScraperConfigOptionsResponse,
  ScraperConfigResponse,
} from 'stores/configuration/scraper.d';

const { displayableStringListToSelectOptions, allowedStringListToSelectOptions } = useTools();

export interface ScraperStoreState {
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
    mediaOptions: (state) => allowedStringListToSelectOptions(state._scraperOptions['screenscraper.media']),
    languageOptions: (state) => displayableStringListToSelectOptions(state._scraperOptions['screenscraper.language']),
    regionOptions: (state) => displayableStringListToSelectOptions(state._scraperOptions['screenscraper.region']),
    thumbnailOptions: (state) => allowedStringListToSelectOptions(state._scraperOptions['screenscraper.thumbnail']),
    videoOptions: (state) => allowedStringListToSelectOptions(state._scraperOptions['screenscraper.video']),
    getNameFromOptions: (state) => state._scraperOptions.getnamefrom.allowedStringList,
    sourceOptions: (state) => displayableStringListToSelectOptions(state._scraperOptions.source),
    regionPriorityOptions: (state) => allowedStringListToSelectOptions(state._scraperOptions['screenscraper.regionPriority']),
  },
});
