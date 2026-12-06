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
if [ "${SBOMATOR_CLI##*.}" = "py" ]; then
  "$PYTHON" "$SBOMATOR_CLI" . \
    --source-type local_git \
    --manufacturer "Engineering Software Lab (ESL)" \
    -o "$OUT/demo-source-sbom.json"
else
  "$SBOMATOR_CLI" . \
    --source-type local_git \
    --manufacturer "Engineering Software Lab (ESL)" \
    -o "$OUT/demo-source-sbom.json"
fi

echo "== SBOM outputs =="
ls -la "$OUT"
