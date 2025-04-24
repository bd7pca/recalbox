/**
 * @author Nicolas TESSIER aka Asthonishia
 */
import { boot } from 'quasar/wrappers';
import { createI18n } from 'vue-i18n';
import { LocalStorage, Quasar } from 'quasar';
import messages from 'src/i18n';
import type { QuasarLanguage } from 'quasar';

export type MessageLanguages = keyof typeof messages;
export type MessageSchema = typeof messages['fr'];

declare module 'vue-i18n' {
  // eslint-disable-next-line @typescript-eslint/no-empty-interface
  export interface DefineLocaleMessage extends MessageSchema {}
  // eslint-disable-next-line @typescript-eslint/no-empty-interface
  export interface DefineDateTimeFormat {}
  // eslint-disable-next-line @typescript-eslint/no-empty-interface
  export interface DefineNumberFormat {}
}

// Définir la locale par défaut si manquante
const fallbackLocale = 'fr';
const savedLocale = LocalStorage.getItem('locale') as string | null;
const locale = savedLocale ?? fallbackLocale;

if (!savedLocale) {
  try {
    LocalStorage.set('locale', fallbackLocale);
  } catch (error) {
    // eslint-disable-next-line no-console
    console.error(error);
  }
}

// ⚠️ Vite n’aime pas les imports dynamiques non analysables.
// On passe donc par une map statique.
const quasarLangMap: Record<string, () => Promise<{ default: QuasarLanguage }>> = {
  fr: () => import('quasar/lang/fr'),
  'en-us': () => import('quasar/lang/en-US'),
};

const loadQuasarLang = async (iso: string) => {
  const loader = quasarLangMap[iso.toLowerCase()] ?? quasarLangMap[fallbackLocale];
  try {
    const lang = await loader();
    Quasar.lang.set(lang.default);
  } catch (err) {
    // eslint-disable-next-line no-console
    console.warn(`⚠️ Failed to load Quasar language pack for "${iso}"`, err);
  }
};

// Init vue-i18n
const i18n = createI18n({
  locale,
  legacy: false,
  warnHtmlMessage: false,
  messages,
});

export default boot(async ({ app }) => {
  app.use(i18n);
  await loadQuasarLang(locale);
});

export { i18n };
export const t = i18n.global.t.bind(i18n.global);
