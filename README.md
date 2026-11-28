# Kettu Voice FX

A Kettu/Vendetta-style plugin package for Discord on iOS.

## Current status

**Plugin scaffold: implemented. Live voice changing: not implemented.**

This build installs as a plugin and displays a compatibility diagnostic in its settings page. It deliberately does not show fake pitch/robot/deep-voice controls.

Kettu plugins execute in the JavaScript layer. The public plugin interface does not provide a supported hook into Discord's native iOS microphone capture/audio-processing pipeline. A real live voice changer needs a native iOS audio integration and a compatible Kettu loader/client build; a JavaScript plugin alone cannot safely provide that.

## Files

- `plugin/manifest.json` — plugin metadata.
- `plugin/index.js` — plugin entry point and settings page.
- `.github/workflows/pages.yml` — publishes the plugin folder to GitHub Pages.
- `README.md` — build and installation notes.

## Publish

1. In the repository, open **Settings → Pages**.
2. Set the Pages source to **GitHub Actions**.
3. Push to the `main` branch (the included workflow publishes the `plugin/` directory).
4. Wait for the workflow named **Deploy plugin to GitHub Pages** to finish.
5. The plugin install URL will be:

   `https://br996fnhcj-collab.github.io/Kettu-Voice-FX/plugin/`

6. In Kettu, open **Settings → Plugins → +**, paste the URL, install, then enable it.

## Privacy

The plugin does not access the microphone, record audio, send audio to a server, or request credentials. It only renders its settings page and writes diagnostic messages to the console.

## Compatibility

Designed for the Vendetta-style folder plugin loader used by Kettu. Compatibility can still vary with Kettu versions and loader forks.
