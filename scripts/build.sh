#!/usr/bin/env bash
# Build MeshCore firmware for the Meshnology W15.
#
# Clones MeshCore at the commit pinned in meshcore.ref, overlays the W15 board
# and variant from variant/, builds each role and collects the images in dist/.
#
# Usage: scripts/build.sh [env-suffix ...]
#   default roles: companion_radio_ble companion_radio_usb companion_radio_wifi repeater room_server
# Needs: git, python with platformio (pio) on PATH.
set -euo pipefail

ROOT="$(cd "$(dirname "$0")/.." && pwd)"
WORK="${WORK_DIR:-$ROOT/.build}"
DIST="${DIST_DIR:-$ROOT/dist}"
REF="$(tr -d '[:space:]' < "$ROOT/meshcore.ref")"
ROLES=("$@")
if [ ${#ROLES[@]} -eq 0 ]; then
  ROLES=(companion_radio_ble companion_radio_usb companion_radio_wifi repeater room_server)
fi

SRC="$WORK/MeshCore"
if [ ! -d "$SRC/.git" ]; then
  # Not "git clone": CI restores cached libraries into $SRC/.pio first, and
  # clone refuses a directory that isn't empty.
  git init --quiet "$SRC"
  git -C "$SRC" remote add origin https://github.com/meshcore-dev/MeshCore.git
fi
git -C "$SRC" fetch --quiet origin "$REF" || true
git -C "$SRC" checkout --quiet --force "$REF"
git -C "$SRC" clean -fdq -e .pio

# Overlay the W15 board definition and variant
cp "$ROOT"/variant/boards/*.json "$SRC/boards/"
rm -rf "$SRC/variants/meshnology_w15"
cp -r "$ROOT/variant/variants/meshnology_w15" "$SRC/variants/"

mkdir -p "$DIST"
for role in "${ROLES[@]}"; do
  env="meshnology_w15_${role}"
  echo "::group::Build $env"
  (cd "$SRC" && pio run -t mergebin -e "$env")
  echo "::endgroup::"
  cp "$SRC/.pio/build/$env/firmware.bin"        "$DIST/${env}.bin"
  cp "$SRC/.pio/build/$env/firmware-merged.bin" "$DIST/${env}-merged.bin"
done

(cd "$DIST" && sha256sum *.bin > SHA256SUMS.txt)
echo "Built against MeshCore $REF"
ls -l "$DIST"
