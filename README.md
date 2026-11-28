# Kettu Voice FX

A Kettu/Vendetta-style folder plugin package.

## Install URL

`https://br996fnhcj-collab.github.io/Kettu-Voice-FX/`

The plugin files are published at the root of this GitHub Pages project. Do not append another `Kettu-Voice-FX/` segment.

## Current functionality

This build is a diagnostic scaffold. It provides a settings screen and explains the current limitation: the JavaScript plugin layer does not expose the native iOS microphone audio stream for live pitch, robot, or deep-voice processing. It does not claim to change microphone audio.

## Files

- `plugin/manifest.json` — plugin metadata.
- `plugin/index.js` — plugin entry point.
- `.github/workflows/pages.yml` — publishes the plugin files to the Pages project root.

## Publishing

Set GitHub Pages source to **GitHub Actions**. Every push to `main` deploys the plugin.
