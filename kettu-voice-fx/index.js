(function () {
  "use strict";

  var React = vendetta.metro.common.React;
  var RN = vendetta.metro.common.ReactNative;

  function SettingsComponent() {
    return React.createElement(
      RN.ScrollView,
      { style: { flex: 1 }, contentContainerStyle: { padding: 16, paddingBottom: 36 } },
      React.createElement(
        RN.View,
        { style: { gap: 12, padding: 16, borderRadius: 12, backgroundColor: "#2b2d31" } },
        React.createElement(RN.Text, { style: { color: "#ffffff", fontSize: 20, fontWeight: "700" } }, "Kettu Voice FX"),
        React.createElement(RN.Text, { style: { color: "#57d18b", fontSize: 14 } }, "Plugin loaded successfully."),
        React.createElement(RN.Text, { style: { color: "#dbdee1", fontSize: 14, lineHeight: 21 } }, "Kettu loaded this plugin and rendered its settings component."),
        React.createElement(RN.Text, { style: { color: "#f0b232", fontSize: 14, lineHeight: 21 } }, "Live microphone effects are not active. Kettu's public plugin API does not expose a supported microphone audio-processing stream."),
        React.createElement(RN.Text, { style: { color: "#b9bbc4", fontSize: 13, lineHeight: 20 } }, "This plugin does not record or transmit microphone audio.")
      )
    );
  }

  return {
    onLoad: function () {
      try { vendetta.logger.info("[Kettu Voice FX] loaded"); } catch (_) {}
    },
    onUnload: function () {
      try { vendetta.logger.info("[Kettu Voice FX] unloaded"); } catch (_) {}
    },
    settings: SettingsComponent
  };
})()
