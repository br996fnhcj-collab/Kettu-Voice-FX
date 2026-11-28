import { React, ReactNative } from "@vendetta/metro/common";

const { View, Text, ScrollView } = ReactNative;

const styles = {
  page: { padding: 16, gap: 12 },
  title: { fontSize: 20, fontWeight: "700", color: "#ffffff" },
  subtitle: { fontSize: 14, lineHeight: 20, color: "#b9bbc4" },
  panel: { padding: 14, borderRadius: 12, backgroundColor: "#2b2d31", gap: 8 },
  heading: { fontSize: 15, fontWeight: "700", color: "#ffffff" },
  body: { fontSize: 13, lineHeight: 19, color: "#dbdee1" },
  warning: { fontSize: 13, lineHeight: 19, color: "#f0b232" },
};

function SettingsComponent() {
  return React.createElement(
    ScrollView,
    { contentContainerStyle: styles.page },
    React.createElement(Text, { style: styles.title }, "Kettu Voice FX"),
    React.createElement(Text, { style: styles.subtitle }, "iOS plugin diagnostic"),
    React.createElement(
      View,
      { style: styles.panel },
      React.createElement(Text, { style: styles.heading }, "Plugin status"),
      React.createElement(Text, { style: styles.body }, "Loaded successfully. The plugin settings screen is available.")
    ),
    React.createElement(
      View,
      { style: styles.panel },
      React.createElement(Text, { style: styles.heading }, "Microphone processing"),
      React.createElement(
        Text,
        { style: styles.warning },
        "Not available from this JavaScript plugin layer. Kettu's plugin API does not expose the native iOS microphone audio stream or an audio-processing hook."
      ),
      React.createElement(
        Text,
        { style: styles.body },
        "Changing pitch, adding robot effects, or making the voice deeper requires a native audio-processing integration in the iOS client. This plugin does not alter, record, or transmit microphone audio."
      )
    ),
    React.createElement(
      View,
      { style: styles.panel },
      React.createElement(Text, { style: styles.heading }, "What this build does"),
      React.createElement(Text, { style: styles.body }, "• Provides a real Kettu-compatible plugin package."),
      React.createElement(Text, { style: styles.body }, "• Shows an honest compatibility diagnostic."),
      React.createElement(Text, { style: styles.body }, "• Does not display fake effect switches that cannot affect your voice.")
    )
  );
}

export default {
  onLoad() {
    console.log("[Kettu Voice FX] Loaded. Native microphone processing is not exposed by the plugin API.");
  },
  onUnload() {
    console.log("[Kettu Voice FX] Unloaded.");
  },
  settings: SettingsComponent
};
