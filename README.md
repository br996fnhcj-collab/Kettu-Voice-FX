# Kettu Voice FX

Standalone Vendetta-style plugin folder for Kettu.

## Install URL

`https://br996fnhcj-collab.github.io/Kettu-Voice-FX/plugin/`

## Package

- `manifest.json` declares the plugin and its entry point.
- `index.js` is an ES module with a default plugin export.
- GitHub Actions publishes the plugin folder without nesting it twice.

## Current capability

This is a real plugin package and provides a settings/status screen. It does not apply live microphone effects. The external JavaScript plugin interface does not expose the native iOS microphone audio stream, so pitch shifting and voice effects require native integration that this package does not contain.
