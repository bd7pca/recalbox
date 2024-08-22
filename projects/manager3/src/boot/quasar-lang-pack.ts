/**
 * @author Nicolas TESSIER aka Asthonishia
 */
import { LocalStorage, Quasar } from 'quasar';
import type { QuasarLanguage } from 'quasar';

const langMap: Record<string, () => Promise<{ default: QuasarLanguage }>> = {
  fr: () => import('quasar/lang/fr'),
  'fr-fr': () => import('quasar/lang/fr'),
  en: () => import('quasar/lang/en-US'),
  'en-us': () => import('quasar/lang/en-US'),
};

export default async (): Promise<void> => {
  const iso = LocalStorage.getItem('locale') ?? 'en-us';
  const langIso = iso === 'fr-fr' ? 'fr' : 'en-us';
  const load = langMap[langIso] || langMap['en-us'];

  try {
    const { default: lang } = await load();
    Quasar.lang.set(lang);
  } catch (err) {
    // eslint-disable-next-line no-console
    console.warn('⚠️ Failed to load Quasar language pack:', langIso, err);
  }
};
