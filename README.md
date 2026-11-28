# Kettu Voice FX

This project now follows the source/build layout used by the public RevengePlugins QuickDelete project.

## Install URL

`https://br996fnhcj-collab.github.io/Kettu-Voice-FX/kettu-voice-fx/`

## Project structure

- `plugins/kettu-voice-fx/manifest.json` — plugin metadata and source entry point.
- `plugins/kettu-voice-fx/src/index.ts` — plugin lifecycle entry point.
- `plugins/kettu-voice-fx/src/Settings.tsx` — settings screen.
- `scripts/build.ts` — TypeScript/TSX bundler, based on the reference build script.
- `package.json` and `tsconfig.json` — build setup.
- `.github/workflows/pages.yml` — build and deploy automation.

## Build

`bun install`

`bun run build`

The generated installable folder is `dist/kettu-voice-fx/`, containing `manifest.json` and compiled `index.js`.

## Current functionality

The plugin provides lifecycle hooks and a status/settings screen. Live microphone processing is not implemented: the QuickDelete reference demonstrates plugin loading, patching, storage, and settings, but does not document an API for processing iOS microphone audio.
