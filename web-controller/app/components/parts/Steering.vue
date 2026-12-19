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
      <div>STEERING</div>
      <div>Center</div>
    </div>

    <div class="flex gap-2 py-4 h-full">
      <UButton
        :ui="{ base: 'flex flex-col justify-center gap-0' }"
        class="flex-1 rounded-lg"
        color="neutral"
        variant="outline"
        icon="i-lucide-arrow-left"
        label="Left"
        size="xl"
      />
      <UButton
        :ui="{ base: 'flex flex-col justify-center gap-0' }"
        class="flex-1 rounded-lg"
        color="neutral"
        variant="outline"
        icon="i-lucide-arrow-right"
        label="Right"
        size="xl"
      />
    </div>

    <template #footer>
      <div class="text-mono-sm flex items-center justify-between">
        <div>Trim</div>
        <div>0°</div>
      </div>
    </template>
  </UCard>
</template>
