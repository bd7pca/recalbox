/**
 * @author Pit64
 */
import { SimpleStringListObject } from 'stores/types/misc';

export const selectTranslate = (simpleStringListObject: SimpleStringListObject, label: string) => simpleStringListObject.allowedStringList
  .sort()
  .map(
    (value) => (
      {
        value,
        label: `${label}.options.${value.replace('\u00a0', '')}`,
      }
    ),
  );
