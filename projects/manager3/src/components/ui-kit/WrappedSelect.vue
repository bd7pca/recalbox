<!--
@author Nicolas TESSIER aka Asthonishia
-->
<template>
  <q-select
    :name="label"
    :label="$t(label)"
    :options="options"
    class="q-mb-md"
    dense
    standout="bg-primary text-white"
    v-model="value"
    v-bind="$attrs"
    :clearable="clearable"
    :option-value="optionValue"
    :option-label="getLabel"
    emit-value
    map-options
  >
    <template v-slot:no-option>
      <q-item>
        <q-item-section>
          {{ $t('components.wrappedSelect.noResults') }}
        </q-item-section>
      </q-item>
    </template>
    <template v-slot:after v-if="help">
      <HelpButton :warning="warning">
        <template v-slot:help>
          <slot name="help"></slot>
        </template>
      </HelpButton>
    </template>
  </q-select>
</template>

<script lang="ts" setup>
import { computed, toRefs } from 'vue';
import HelpButton from 'components/ui-kit/HelpButton.vue';
import { useI18n } from 'vue-i18n';

const props = defineProps({
  label: { type: String, required: true },
  help: { type: Boolean, default: false },
  warning: { type: Boolean },
  options: { type: Object, required: true, default() { return []; } },
  setter: { type: Function, required: true },
  getter: { type: Object, required: true },
  apiKey: { type: String, required: true },
  clearable: { type: Boolean },
  optionValue: { type: String },
  translate: { type: Boolean, default: false },
  optionLabel: Function,
});

const { t } = useI18n();

const {
  label, help, warning, options, getter, setter, apiKey, optionValue,
} = toRefs(props);

const value = computed({
  get: () => getter?.value.value,
  set: (selected) => setter.value({ [apiKey?.value]: selected === null ? '' : selected }),
});

const getLabel = computed(() => (opt: { label?: string }) => {
  if (!opt?.label) return opt || '';
  return (props.translate) ? t(opt.label) : opt.label;
});
</script>
