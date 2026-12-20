import { spawnSync } from "node:child_process";
import { createHash } from "node:crypto";
import { existsSync, readFileSync } from "node:fs";
import { dirname, join, resolve } from "node:path";
import { fileURLToPath } from "node:url";

const here = dirname(fileURLToPath(import.meta.url));
const vrvRoot = resolve(here, "..");
const workspaceRoot = resolve(vrvRoot, "..");
const evidenceDir = join(vrvRoot, "docs", "evidence", "MPI-AUDIT-20261220");

function fail(message) {
  process.stderr.write(`FAIL ${message}\n`);
  process.exitCode = 1;
  throw new Error(message);
}

function assert(condition, message) {
  if (!condition) fail(message);
  process.stdout.write(`PASS ${message}\n`);
}

function read(path) {
  if (!existsSync(path)) fail(`missing artifact ${path}`);
  return readFileSync(path, "utf8");
}

function runPwsh(script, markers) {
  const full = join(vrvRoot, "tools", script);
  assert(existsSync(full), `script exists: ${script}`);
  const result = spawnSync("pwsh", ["-NoProfile", "-File", full], {
    cwd: vrvRoot,
    encoding: "utf8",
    maxBuffer: 128 * 1024 * 1024,
    windowsHide: true,
  });
  if (result.error) fail(`${script} could not start: ${result.error.message}`);
  if (result.status !== 0) {
    process.stderr.write(result.stdout.slice(-2000));
    process.stderr.write(result.stderr.slice(-2000));
    fail(`${script} exited ${result.status}`);
  }
  const combined = `${result.stdout}\n${result.stderr}`;
  for (const marker of markers) {
    if (!combined.includes(marker)) fail(`${script} missing marker ${JSON.stringify(marker)}`);
  }
  process.stdout.write(`PASS ${script} exit 0 :: ${markers.join(" | ")}\n`);
}

// Behavioral verification: run the real production-slice fixtures directly.
runPwsh("Test-MpiRules.ps1", [
  "PASS: 2106 executed slider-boundary, native MPI and command-panel transition checks.",
  "PASS: 110 MPI input, command panel and join-state checks.",
]);
runPwsh("Test-Preferences.ps1", [
  "PASS: 512 executed settings persistence/save checks, 0 failures.",
]);
runPwsh("Test-HuntDestroyReceipt.ps1", [
  "ok 1 - production Hunt Destroy fourth mode accepts all craft",
]);
runPwsh("Test-Boarding.ps1", [
  "PASS: production Strategy and mpinstant boarding callbacks keep mutations in world zero.",
]);
runPwsh("Test-Killfeed.ps1", [
  "PASS: 8102 Killfeed event, attribution, settings and HUD checks",
  "PASS: 30041 production Killfeed host checks",
  "PASS: 47 referenced native DDS icon assets exist and have readable headers",
]);

// Root-cause red baseline evidence (saved, immutable proof of old failures).
const redChecks = [
  ["red-baseline-killfeed.log", "FAIL Killfeed host: own network death shows the shared killer craft and weapon attribution"],
  ["red-baseline-mpirules.log", "FAIL: MPI Constructor with a native Empty Scout build slot exposes row 6"],
  ["red-baseline-mpirules.log", "FAIL: MPI Pick Me Up picks the lower shared sequence on an equal score, not scan order"],
  ["red-baseline-preferences.log", "ConstructorScoutListed"],
  ["red-baseline-preferences.log", "portable"],
  ["red-baseline-huntdestroy.log", "not ok 1 - production Hunt Destroy fourth mode accepts all craft"],
];
for (const [file, marker] of redChecks) {
  const log = read(join(evidenceDir, file));
  assert(log.includes(marker), `${file} carries red witness: ${marker.slice(0, 70)}`);
}

// Alternative evaluation/exclusions and refinement artifacts exist and are substantive.
for (const [path, marker] of [
  ["vrv/docs/MPI_FULL_AUDIT.md", "## Explicit MPI exclusions (not open in-scope gaps)"],
  ["vrv/docs/MPI_FULL_AUDIT.md", "| BZ2 classic effects"],
  ["vrv/docs/MPI_FULL_AUDIT.md", "| Global Killfeed event visibility"],
  ["vrv/docs/MPI_FULL_AUDIT.md", "| Third-party Constructor direct"],
  ["vrv/docs/MPI_AUDIT_EVIDENCE.md", "## root_cause_research"],
  ["vrv/docs/MPI_AUDIT_EVIDENCE.md", "## alternative_evaluation"],
  ["vrv/docs/MPI_AUDIT_EVIDENCE.md", "## behavioral_verification"],
  ["vrv/docs/MPI_AUDIT_EVIDENCE.md", "## refinement"],
  ["audit/evidence/20261220/mpi-audit/design/root-cause-research.md", "root cause"],
  ["audit/evidence/20261220/mpi-audit/design/alternative-evaluation.md", "rejected"],
  ["audit/evidence/20261220/mpi-audit/design/refinement.md", "refinement"],
  ["vrv/src/shared/DrivableCraft.h", "need > bestNeed - 0.001f"],
  ["vrv/src/shared/UnitOrders.cpp", "ConstructorScoutListed"],
  ["vrv/src/shared/UnitOrders.cpp", "CanUseTacticalInput() && selection.size()==1"],
]) {
  const full = join(workspaceRoot, path);
  assert(read(full).includes(marker), `${path} contains ${marker.slice(0, 60)}`);
}

// Native build manifest matches every DLL currently on disk.
const manifestPath = join(vrvRoot, "build", "native", "vrv-build-manifest.json");
const manifest = JSON.parse(read(manifestPath));
const mismatches = [];
for (const [name, expected] of Object.entries(manifest.modules)) {
  const dll = join(vrvRoot, "build", "native", name);
  if (!existsSync(dll)) {
    mismatches.push(`${name}:missing`);
    continue;
  }
  const actual = createHash("sha256").update(readFileSync(dll)).digest("hex");
  if (actual.toLowerCase() !== String(expected).toLowerCase()) mismatches.push(`${name}:hash`);
}
assert(
  mismatches.length === 0 && manifest.buildId === "0.5.2+native.ae3d8229fc2f-dirty.20261220T152149Z",
  `native build manifest matches disk (${Object.keys(manifest.modules).length} modules, buildId=${manifest.buildId})`,
);
assert(
  manifest.modules["strategy02.dll"] === "c8f6a5be902925888930afa002e121279ee2015bc6781d262c14f7213a22108b",
  "Strategy02.dll sha256 matches audited build",
);

process.stdout.write("PASS VRV MPI paper-audit verification complete\n");
