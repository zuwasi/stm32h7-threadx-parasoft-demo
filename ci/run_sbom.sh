#!/usr/bin/env bash
# Generate SBOMs for the demo with ESL SBOMator: a source scan of the
# repository (components + CVEs + HTML report).
# Requires: python3 with the SBOMator CLI dependencies installed.
set -euo pipefail
cd "$(dirname "$0")/.."

SBOMATOR_CLI="${SBOMATOR_CLI:-/mnt/c/sbomator/dist-linux/esl-sbomator/esl-sbomator-cli}"
PYTHON="${PYTHON:-python3}"
if [ ! -x "$SBOMATOR_CLI" ]; then
  # Fall back to the Python CLI from the SBOMator repository checkout.
  SBOMATOR_CLI=/mnt/c/sbomator/cli-only/esl_sbomator_cli.py
  if ! "$PYTHON" -c "import cyclonedx" >/dev/null 2>&1; then
    for v in "$HOME"/.venvs/sbomator/bin/python; do
      [ -x "$v" ] && PYTHON="$v" && break
    done
  fi
fi
OUT=sbom
mkdir -p "$OUT"

# The Parasoft test harness runtime copied into host_tests/.cpptest during the
# unit-test step is tooling, not a shipped component; drop it before scanning
# so the SBOM describes the source tree only.
rm -rf host_tests/.cpptest

echo "== SBOMator source scan of the repository =="
# CI runs on the Windows self-hosted runner and checks out the tree with Git
# for Windows, so this stays a git repository there; when a checkout has no
# .git (or the script runs on a plain copy), scan the folder instead so the
# SBOM step never blocks the pipeline.
SOURCE_TYPE=local_git
if ! git rev-parse --is-inside-work-tree >/dev/null 2>&1; then
  SOURCE_TYPE=local_folder
  echo "NOTE: not a git repository here; falling back to --source-type local_folder"
fi
if [ "${SBOMATOR_CLI##*.}" = "py" ]; then
  "$PYTHON" "$SBOMATOR_CLI" . \
    --source-type "$SOURCE_TYPE" \
    --manufacturer "Engineering Software Lab (ESL)" \
    -o "$OUT/demo-source-sbom.json"
else
  "$SBOMATOR_CLI" . \
    --source-type "$SOURCE_TYPE" \
    --manufacturer "Engineering Software Lab (ESL)" \
    -o "$OUT/demo-source-sbom.json"
fi

echo "== SBOM outputs =="
ls -la "$OUT"
