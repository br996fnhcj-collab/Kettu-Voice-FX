import Settings from "./Settings";

export default {
  onLoad() {
    console.log("[Kettu Voice FX] Loaded.");
  },

  onUnload() {
    console.log("[Kettu Voice FX] Unloaded.");
  },

  settings: Settings,
};
