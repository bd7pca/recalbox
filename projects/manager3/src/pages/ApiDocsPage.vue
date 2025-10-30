<!--
@author Pit64
-->
<template>
  <q-page class="background api-docs">
    <div class="row">
      <div class="col col-xs-12 col-sm-12 col-md-12">
        <div class="swagger-container" ref="swaggerContainer"></div>
      </div>
    </div>
  </q-page>
</template>

<script lang="ts" setup>
import { onMounted, ref, watch } from 'vue';
import SwaggerUI from 'swagger-ui-dist/swagger-ui-es-bundle';
import 'swagger-ui-dist/swagger-ui.css';
import { generateOpenApiSpec } from 'src/utils/swaggerConfig';
import { useI18n } from 'vue-i18n';

const swaggerContainer = ref<HTMLElement | null>(null);
const { locale, t } = useI18n();
let ui: any = null;

const createSpec = async () => {
  return await generateOpenApiSpec();
};

const initSwagger = async () => {
  if (swaggerContainer.value) {
    const spec = await createSpec();
    ui = SwaggerUI({
      domNode: swaggerContainer.value,
      spec: spec,
      deepLinking: true,
      presets: [SwaggerUI.presets.apis],
    });
  }
};

onMounted(() => {
  initSwagger();
});

watch(() => locale.value, async () => {
  if (ui && ui.specActions) {
    const spec = await createSpec();
    ui.specActions.updateSpec(JSON.stringify(spec));
  }
});
</script>

<style lang="sass">
.api-docs
  padding: 0 8px 100px 8px
  position: relative

  &:before
    content: "\F109B"
    z-index: 0

  .swagger-container
    position: relative
    z-index: 1

.swagger-ui
  .topbar
    display: none

</style>