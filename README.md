# Kettu Voice FX

Kettu/Vendetta-style folder plugin.

## Install URL

`https://br996fnhcj-collab.github.io/Kettu-Voice-FX/Kettu-Voice-FX/`

The Pages workflow publishes the plugin at its own folder path, matching the URL style used by other Kettu plugins.

## Current functionality

This is currently a diagnostic scaffold. It displays a settings page and explains that the JavaScript plugin API does not expose the native iOS microphone audio stream for live pitch/robot/deep-voice processing. It does not claim to change microphone audio.

## Files

- `plugin/manifest.json` — plugin metadata.
- `plugin/index.js` — plugin entry point.
- `.github/workflows/pages.yml` — publishes the plugin folder to GitHub Pages.

## Publishing

GitHub Pages source must be set to **GitHub Actions**. Every push to `main` deploys the plugin folder.
