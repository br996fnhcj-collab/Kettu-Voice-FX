import { createHash } from "node:crypto";
import { mkdir, readFile, rm, writeFile } from "node:fs/promises";
import { join } from "node:path";
import { runInNewContext } from "node:vm";

const root = process.cwd();
const id = "kettu-voice-fx";
const sourceDir = join(root, "plugins", id);
const outputDir = join(root, "dist", id);

const manifest = JSON.parse(await readFile(join(sourceDir, "manifest.json"), "utf8"));
const js = await readFile(join(sourceDir, "src", "index.ts"), "utf8");

if (!js.trimStart().startsWith("(function")) {
  throw new Error("Kettu plugin bundle must be a JavaScript expression (IIFE), not an ES module.");
}
if (/^\s*(import|export)\s/m.test(js)) {
  throw new Error("Kettu plugin bundle must not contain top-level import/export statements.");
}

await rm(join(root, "dist"), { recursive: true, force: true });
await mkdir(outputDir, { recursive: true });

manifest.main = "index.js";
manifest.hash = createHash("sha256").update(js).digest("hex");

await writeFile(join(outputDir, "index.js"), js);
await writeFile(join(outputDir, "manifest.json"), JSON.stringify(manifest, null, 2) + "\n");

const checkManifest = JSON.parse(await readFile(join(outputDir, "manifest.json"), "utf8"));
if (checkManifest.main !== "index.js" || !checkManifest.hash || !js.length) {
  throw new Error("Built plugin package failed manifest validation.");
}

// Execute the exact expression shape used by Kettu's Vendetta loader.
const mockReact = {
  createElement: (type, props, ...children) => ({ type, props, children }),
};
const mockVendetta = {
  metro: {
    common: {
      React: mockReact,
      ReactNative: { ScrollView: "ScrollView", View: "View", Text: "Text" },
    },
  },
  logger: { info() {}, warn() {}, error() {} },
};
const instantiate = new Function("vendetta", "return " + js);
const plugin = instantiate(mockVendetta);
if (!plugin || typeof plugin.onLoad !== "function" ||
    typeof plugin.onUnload !== "function" ||
    typeof plugin.settings !== "function") {
  throw new Error("Kettu runtime contract test failed: plugin instance shape is invalid.");
}
const settingsTree = plugin.settings();
if (!settingsTree || settingsTree.type !== "ScrollView") {
  throw new Error("Kettu runtime contract test failed: settings component did not render.");
}
plugin.onLoad();
plugin.onUnload();

console.log("Built and runtime-tested Kettu Vendetta plugin:");
console.log(" - dist/kettu-voice-fx/manifest.json");
console.log(" - dist/kettu-voice-fx/index.js");
console.log(" - main: " + checkManifest.main);
console.log(" - sha256: " + checkManifest.hash);
console.log(" - expression, lifecycle, and settings render: PASS");
