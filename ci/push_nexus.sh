#!/usr/bin/env bash
# Upload demo artifacts to Sonatype Nexus OSS (raw repositories).
# Environment:
#   NEXUS_URL      e.g. http://localhost:8081
#   NEXUS_USER     user with upload rights (default: admin)
#   NEXUS_PASSWORD
set -euo pipefail
cd "$(dirname "$0")/.."

NEXUS_URL="${NEXUS_URL:-http://localhost:8081}"
NEXUS_USER="${NEXUS_USER:-admin}"
NEXUS_PASSWORD="${NEXUS_PASSWORD:?set NEXUS_PASSWORD}"
REPO=demo-releases
VERSION=$(date +%Y%m%d-%H%M%S)

upload() { # upload <local file> <remote path>
  echo "Uploading $1 -> $REPO/$2"
  curl -sf -u "$NEXUS_USER:$NEXUS_PASSWORD" \
       --upload-file "$1" \
       "$NEXUS_URL/repository/$REPO/$VERSION/$2"
}

# Firmware binaries
upload build/qemu/firmware.elf       firmware/qemu/firmware.elf
upload build/stm32h743/firmware.elf  firmware/stm32h743/firmware.elf

# SBOMs and reports (if present)
for f in sbom/*.json sbom/*.html; do
  [ -f "$f" ] && upload "$f" "sbom/$(basename "$f")" || true
done
for f in reports/static/report.html reports/unit_tests/report.html; do
  [ -f "$f" ] && upload "$f" "reports/$(basename "$(dirname "$f")")-$(basename "$f")" || true
done

echo "All artifacts uploaded to Nexus under $REPO/$VERSION/"
