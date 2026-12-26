<script setup lang="ts">
import type { UseIntervalFnOptions } from "@vueuse/core";
import useRcControlComm from "~/composable/use-rc-control-comm";

const control = useRcControlComm();
const intervalms = ref(250);
const options: UseIntervalFnOptions = {
  immediate: false,
};
const gasInterval = useIntervalFn(
  () => {
    control.update({ throttle: 70 });
  },
  intervalms,
  options,
);

const revInterval = useIntervalFn(
  () => {
    control.update({ throttle: -70 });
  },
  intervalms,
  options,
);

function startGasAction() {
  gasInterval.resume();
}

function stopGasAction() {
  if (!gasInterval.isActive.value) return;
  gasInterval.pause();
  control.update({ throttle: 0 });
}

function startRevAction() {
  revInterval.resume();
}

function stopRevAction() {
  if (!revInterval.isActive.value) return;
  revInterval.pause();
  control.update({ throttle: 0 });
}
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
      <div>PEDALS</div>
      <div><span>Idle • 0%</span></div>
    </div>

    <div class="flex gap-2 py-4 h-full">
      <UButton
        :ui="{
          base: 'flex flex-col justify-center gap-0',
          leadingIcon: 'text-secondary',
        }"
        class="flex-1 rounded-lg"
        color="neutral"
        variant="outline"
        icon="i-lucide-arrow-down"
        size="xl"
        @pointerdown="startRevAction"
        @pointerup="stopRevAction"
        @pointerleave="stopRevAction"
      >
        <span>Brake / Rev</span>
        <span class="text-muted text-xs">REV</span>
      </UButton>
      <UButton
        :ui="{
          base: 'flex flex-col justify-center gap-0',
          leadingIcon: 'text-primary',
        }"
        class="flex-1 rounded-lg"
        color="neutral"
        variant="outline"
        icon="i-lucide-arrow-up"
        size="xl"
        @pointerdown="startGasAction"
        @pointerup="stopGasAction"
        @pointerleave="stopGasAction"
      >
        <span>Gas</span>
        <span class="text-muted text-xs">FWD</span>
      </UButton>
    </div>

    <template #footer>
      <div class="text-mono-sm flex items-center justify-between">
        <div>Drive Limit</div>
        <div>50% Max</div>
      </div>
    </template>
  </UCard>
</template>
