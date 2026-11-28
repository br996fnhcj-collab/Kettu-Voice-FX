const React = globalThis.React;
const ReactNative = globalThis.ReactNative;

function SettingsComponent() {
  if (!React || !ReactNative) return null;
  const { View, Text, ScrollView } = ReactNative;
  const makeText = (value, style) =>
    React.createElement(Text, { style }, value);
  return React.createElement(
    ScrollView,
    { contentContainerStyle: { padding: 16, gap: 12 } },
    makeText("Kettu Voice FX", { color: "#fff", fontSize: 22, fontWeight: "700" }),
    makeText("Plugin loaded successfully.", { color: "#b9bbc4", fontSize: 14 }),
    React.createElement(
      View,
      { style: { padding: 14, borderRadius: 12, backgroundColor: "#2b2d31", gap: 8 } },
      makeText("Microphone effects", { color: "#fff", fontSize: 16, fontWeight: "700" }),
      makeText(
        "Live pitch, robot, and deep-voice effects are not implemented. Kettu's external JavaScript plugin interface does not expose the native iOS microphone audio stream.",
        { color: "#f0b232", fontSize: 14, lineHeight: 20 }
      ),
      makeText(
        "This plugin does not record, transmit, or modify microphone audio. It is a compatibility/status screen only.",
        { color: "#dbdee1", fontSize: 13, lineHeight: 19 }
      )
    )
  );
}

export default {
  onLoad() {
    console.log("[Kettu Voice FX] Plugin loaded.");
  },
  onUnload() {
    console.log("[Kettu Voice FX] Plugin unloaded.");
  },
  settings: SettingsComponent
};
