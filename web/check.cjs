const engine = require("../site/engine.js");
const {execFileSync} = require("node:child_process");
const assert = require("node:assert/strict");
const wasmBinary = require("node:fs").readFileSync("site/engine.wasm");

async function check() {
  const api = await engine({wasmBinary});
  const hand = "F F 5B 5B 5B 6B 6B 6B 7B 7B 7B 8B 8B";
  for (const extra of [["--draws"], [], ["--lookahead"]]) {
    const args = ["--patterns", "demo_patterns.txt", "--json", "--all",
      "--hand", extra.includes("--draws") ? hand : hand+" E", "--visible", "N N", ...extra];
    const output = api.analyze(args[5], "N N", extra.includes("--lookahead"));
    assert.deepEqual(JSON.parse(output), JSON.parse(execFileSync("./mahjong", args)));
  }
}
check().catch(error => { console.error(error); process.exitCode = 1; });
