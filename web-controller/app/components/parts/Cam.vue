<script setup lang="ts">
const value = ref(true);

import type { TabsItem } from "@nuxt/ui";

const items = ref<TabsItem[]>([
  {
    label: "Gear 1 • Low",
  },
  {
    label: "Gear 2 • High",
  },
]);
</script>

<template>
  <UCard
    class="rounded-xl"
    variant="subtle"
    :ui="{
      root: 'flex flex-col',
      body: 'p-2 sm:p-4 grow',
      footer: 'p-2 sm:px-4',
    }"
  >
    <div class="text-mono-sm flex items-center justify-between">
      <div>Cam off</div>
      <div>
        <USwitch
          :ui="{
            root: 'items-center flex-row-reverse gap-2',
            label: 'text-mono-sm',
          }"
          v-model="value"
          size="sm"
          label="Video"
        />
      </div>
    </div>

    <div class="flex flex-col gap-2 py-4 h-full">
      <UBadge
        class="grow rounded-lg w-full"
        :ui="{ base: 'flex flex-col justify-center' }"
        color="neutral"
        variant="subtle"
      >
        <UIcon name="i-lucide-video-off" class="size-5" />
        <span>Camara Off - Controls Only</span>
      </UBadge>
      <UTabs
        :content="false"
        :items="items"
        :ui="{ indicator: 'rounded-full', list: 'rounded-full' }"
        class="w-full rounded-full border border-accented"
      />
      <UButton icon="i-lucide-circle-stop" size="md" color="secondary" class="rounded-full justify-center"
        >Stop</UButton
      >
    </div>
  </UCard>
</template>
