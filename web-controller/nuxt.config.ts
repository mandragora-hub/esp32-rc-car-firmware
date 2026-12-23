// https://nuxt.com/docs/api/configuration/nuxt-config
export default defineNuxtConfig({
  compatibilityDate: "2025-07-15",
  devtools: { enabled: true },
  app: {
    head: {
      meta: [
        {
          name: "viewport",
          content:
            "width=device-width, initial-scale=1.0, maximum-scale=1.0, user-scalable=no",
        },
        {
          charset: "utf-8",
        },
      ],
      link: [],
      style: [],
      script: [],
      noscript: [],
    },
  },
  ssr: false,

  modules: ["@nuxt/ui"],
  css: ["~/assets/css/main.css"],

  ui: {},

	vite: {
    $client: {
      build: {
        rollupOptions: {
          output: {
            // Short filenames for all generated assets
            assetFileNames: '_nuxt/[hash][extname]'
          }
        }
      }
    }
  }

});
