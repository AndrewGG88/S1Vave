#!/usr/bin/env bash
set -euo pipefail

SCRIPT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
VST3_DIR="${HOME}/.vst3"
BIN_DIR="${HOME}/.local/bin"
BANK_DIR="${HOME}/Documents/S1Vave"

echo "=== Installing S1Vave (Linux) ==="

if [[ -d "${SCRIPT_DIR}/S1Vave.vst3" ]]; then
  mkdir -p "${VST3_DIR}"
  rm -rf "${VST3_DIR}/S1Vave.vst3"
  cp -a "${SCRIPT_DIR}/S1Vave.vst3" "${VST3_DIR}/S1Vave.vst3"
  echo "[OK] Installed VST3 -> ${VST3_DIR}/S1Vave.vst3"
else
  echo "[SKIP] S1Vave.vst3 not found in ${SCRIPT_DIR}"
fi

if [[ -f "${SCRIPT_DIR}/S1Vave" ]]; then
  mkdir -p "${BIN_DIR}"
  cp -f "${SCRIPT_DIR}/S1Vave" "${BIN_DIR}/s1vave"
  chmod +x "${BIN_DIR}/s1vave"
  echo "[OK] Installed Standalone -> ${BIN_DIR}/s1vave"
else
  echo "[SKIP] S1Vave standalone binary not found in ${SCRIPT_DIR}"
fi

if [[ -f "${SCRIPT_DIR}/s1vave_factory_v3.fxb" ]]; then
  mkdir -p "${BANK_DIR}"
  cp -f "${SCRIPT_DIR}/s1vave_factory_v3.fxb" "${BANK_DIR}/s1vave_factory_v3.fxb"
  echo "[OK] Installed Factory Bank -> ${BANK_DIR}/s1vave_factory_v3.fxb"
fi

echo "=== Done ==="
echo "Note: Ensure ${BIN_DIR} is in your PATH to launch 's1vave' from anywhere."
