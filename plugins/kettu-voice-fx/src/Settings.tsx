import { components, ReactNative } from "@revenge-mod/metro/common";

const { Stack, TableRowGroup } = components;
const { ScrollView, Text, View } = ReactNative;

export default function Settings() {
  return (
    <ScrollView
      style={{ flex: 1 }}
      contentContainerStyle={{ paddingBottom: 38 }}
    >
      <Stack style={{ paddingVertical: 24, paddingHorizontal: 12 }} spacing={18}>
        {TableRowGroup ? (
          <TableRowGroup title="Kettu Voice FX">
            <View style={{ padding: 12, gap: 10 }}>
              <Text style={{ color: "white", fontSize: 16, fontWeight: "700" }}>
                Plugin loaded
              </Text>
              <Text style={{ color: "#b9bbc4", fontSize: 14, lineHeight: 20 }}>
                This screen confirms that the plugin package loaded and its settings component rendered.
              </Text>
              <Text style={{ color: "#f0b232", fontSize: 14, lineHeight: 20 }}>
                Live microphone processing is not implemented. The plugin JavaScript API shown by the reference project does not provide a microphone audio-processing interface.
              </Text>
              <Text style={{ color: "#b9bbc4", fontSize: 13, lineHeight: 19 }}>
                No microphone audio is recorded, transmitted, or modified by this build.
              </Text>
            </View>
          </TableRowGroup>
        ) : (
          <View style={{ padding: 16, gap: 10 }}>
            <Text style={{ color: "white", fontSize: 18, fontWeight: "700" }}>
              Kettu Voice FX
            </Text>
            <Text style={{ color: "#b9bbc4", fontSize: 14 }}>
              Plugin loaded. Live microphone effects are not implemented.
            </Text>
          </View>
        )}
      </Stack>
    </ScrollView>
  );
}
