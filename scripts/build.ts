import { existsSync } from "node:fs";
import { mkdir, readdir } from "node:fs/promises";
import { extname } from "node:path";
import cjs from "@rollup/plugin-commonjs";
import nodeResolve from "@rollup/plugin-node-resolve";
import swc from "@swc/core";
import { rollup } from "rollup";
import esbuild from "rollup-plugin-esbuild";
import tsConfigPaths from "rollup-plugin-tsconfig-paths";

const extensions = [".js", ".jsx", ".mjs", ".ts", ".tsx", ".cts", ".mts"];
const plugins = process.argv.slice(2).filter((x) => !x.startsWith("-"));
const dev = process.argv.includes("--dev") || process.argv.includes("-d");

const ImportMap: Record<string, string> = {
  react: "React",
  "react-native": "ReactNative",
};

if (!existsSync("./dist")) await mkdir("./dist", { recursive: true });

for (const plugin of plugins.length ? plugins : await readdir("./plugins")) {
  console.log(`Building ${plugin}...`);
  const manifest = await Bun.file(`./plugins/${plugin}/manifest.json`).json();

  try {
    const bundle = await rollup({
      input: `./plugins/${plugin}/${manifest.main}`,
      onwarn(warning) {
        if (warning.code === "MISSING_NAME_OPTION_FOR_IIFE_EXPORT") return;
        console.warn(warning.message);
      },
      external: (id) => Boolean(id.match(/^@(revenge-mod|vendetta)/)) || !!ImportMap[id],
      plugins: [
        tsConfigPaths(),
        nodeResolve(),
        cjs(),
        {
          name: "swc",
          async transform(code, id) {
            const ext = extname(id);
            if (!extensions.includes(ext)) return null;
            const ts = ext.includes("ts");
            const tsx = ts ? ext.endsWith("x") : undefined;
            const jsx = !ts ? ext.endsWith("x") : undefined;
            const result = await swc.transform(code, {
              filename: id,
              jsc: {
                externalHelpers: false,
                parser: { syntax: ts ? "typescript" : "ecmascript", tsx, jsx },
              },
              env: {
                targets: "fully supports es6",
                include: [
                  "transform-block-scoping",
                  "transform-classes",
                  "transform-async-to-generator",
                  "transform-async-generator-functions",
                ],
                exclude: [
                  "transform-parameters",
                  "transform-template-literals",
                  "transform-exponentiation-operator",
                  "transform-named-capturing-groups-regex",
                  "transform-nullish-coalescing-operator",
                  "transform-object-rest-spread",
                  "transform-optional-chaining",
                  "transform-logical-assignment-operators",
                ],
              },
            });
            return result.code;
          },
        },
        esbuild({
          minifySyntax: !dev,
          minifyWhitespace: !dev,
          define: { IS_DEV: String(dev) },
        }),
      ],
    });

    await bundle.write({
      file: `./dist/${plugin}/index.js`,
      format: "iife",
      compact: true,
      exports: "named",
      globals(id) {
        if (ImportMap[id]) return ImportMap[id];
        const replaceSlashWithDot = (s: string) => s.replaceAll("/", ".");
        if (id.startsWith("@vendetta")) return replaceSlashWithDot(id.substring(1));
        if (id.startsWith("@revenge-mod")) return `bunny${replaceSlashWithDot(id.substring(12))}`;
        throw new Error(`Unable to resolve import path for: ${id}`);
      },
    });
    await bundle.close();

    manifest.main = "index.js";
    await Bun.write(`./dist/${plugin}/manifest.json`, JSON.stringify(manifest, null, 2));
    console.log(`Built ${manifest.name}`);
  } catch (error) {
    console.error(`Failed to build ${manifest.name}:`, error);
    process.exit(1);
  }
}
