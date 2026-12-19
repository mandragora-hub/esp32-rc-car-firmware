<template>
  <div class="portrait-prompt">
    Rotate your phone to landscape to use this page.
  </div>
  <UContainer class="h-screen flex flex-col page-content">
    <div class="shrink-0">
      <div class="flex items-center my-2">
        <div class="flex flex-1 items-center gap-x-2">
          <AnimatedPing />
          <UBadge class="font-sans rounded-full" label="Connected" />
          <UBadge
            class="font-mono rounded-full"
            color="neutral"
            variant="subtle"
            label="CH 1"
          />
        </div>
        <h1 class="flex-1 text-center text-display-lg mx-auto">Field Radio RC</h1>
        <div class="flex flex-1 items-center gap-x-2">
          <ColorModeButton />
          <UBadge
            class="font-mono rounded-full"
            color="neutral"
            variant="subtle"
            icon="i-lucide-signal"
            label="Signal Good"
          />
          <UBadge
            class="font-mono rounded-full"
            color="neutral"
            variant="subtle"
            icon="i-lucide-battery-plus"
            label="84% - 7.4V"
          />
        </div>
      </div>
      <USeparator />
    </div>
    <div class="flex-1 min-h-0 my-4">
      <slot />
    </div>
  </UContainer>
</template>
