import { boot } from 'quasar/wrappers';
import { usePlatform } from 'src/composables/usePlatform';

export default boot(() => {
  usePlatform();
});
