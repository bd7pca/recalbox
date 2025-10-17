import { ref } from 'vue';

const isIOS = ref(false);
const isAndroid = ref(false);
const isMobile = ref(false);

const detectPlatform = () => {
  const ua = navigator.userAgent;

  isIOS.value = /iP(ad|hone|od)/.test(ua);
  isAndroid.value = /Android/.test(ua);
  isMobile.value = isIOS.value || isAndroid.value;

  if (isIOS.value) {
    document.documentElement.classList.add('is-ios');
  }

  if (isAndroid.value) {
    document.documentElement.classList.add('is-android');
  }
};

detectPlatform();

export function usePlatform() {
  return {
    isIOS,
    isAndroid,
    isMobile,
  };
}
