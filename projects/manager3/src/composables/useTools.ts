import { i18n } from 'boot/i18n';
import { copyToClipboard, Notify } from 'quasar';
import { SimpleStringListObject, StringListObject } from 'stores/types/misc';

export const useTools = () => {
  const copy = (content: string) => {
    copyToClipboard(content).then(() => {
      Notify.create({
        message: i18n.global.t('general.copyToClipboard'),
        color: 'primary',
        icon: 'mdi-clipboard-check',
      });
    }, (error) => {
      Notify.create({
        message: error,
        color: 'negative',
        icon: 'mdi-alert-outline',
      });
    });
  };

  const allowedStringListToSelectOptions = (stringListObject: SimpleStringListObject) => stringListObject.allowedStringList.map(
    (value) => (
      {
        value,
        label: value,
      }
    ),
  );

  const displayableStringListToSelectOptions = (stringListObject: StringListObject) => stringListObject.displayableStringList.map(
    (value, index) => (
      {
        value,
        label: stringListObject.displayableStringList[index],
      }
    ),
  ).sort((a, b) => a.label.localeCompare(b.label));

  return {
    copy,
    allowedStringListToSelectOptions,
    displayableStringListToSelectOptions,
  };
};
