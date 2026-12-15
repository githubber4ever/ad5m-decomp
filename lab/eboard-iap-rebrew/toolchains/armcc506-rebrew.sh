#!/usr/bin/env bash
# Wrapper invoking Keil MDK 5.29 ARMCC 5.06u6 (build 750) in free MDK-Lite mode
# via Wine, followed by armlink --emit_relocs so Rebrew receives a standard
# ELF32 ARM object with intact R_ARM_THM_CALL / R_ARM_ABS32 relocations.
set -euo pipefail

SCRIPT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
REPO_ROOT="$(cd "$SCRIPT_DIR/../../.." && pwd)"
ARMCC_ROOT="$REPO_ROOT/build/toolchains/armcc-5.06u6"
ARMCC_BIN="$ARMCC_ROOT/ARM/ARMCC/bin"
ARMCC_INC="$ARMCC_ROOT/ARM/ARMCC/include"
MAPPINGS_DIR="$ARMCC_ROOT/ARM/sw/mappings"

if [ ! -f "$ARMCC_BIN/armcc.exe" ] || [ ! -f "$MAPPINGS_DIR/mdk_lite.elmap" ]; then
  echo "error: ARMCC 5.06u6 (MDK-Lite) not found under $ARMCC_ROOT" >&2
  echo "Install via the ad5m-decomp-deps installer: <ad5m-decomp-deps>/install.sh $REPO_ROOT" >&2
  exit 2
fi

export WINEDEBUG=fixme-all,err+shell
export ARM_TOOL_VARIANT=mdk_lite
export ARM_PRODUCT_PATH="Z:${MAPPINGS_DIR//\//\\}"

# Parse -o <out> so we can link the intermediate .o into a standard ELF32 .axf at <out>
ARGS=()
OUT_FILE=""
i=0
argv=("$@")
while [ $i -lt ${#argv[@]} ]; do
  a="${argv[$i]}"
  if [ "$a" = "-o" ] && [ $((i + 1)) -lt ${#argv[@]} ]; then
    OUT_FILE="${argv[$((i + 1))]}"
    i=$((i + 2))
    continue
  elif [[ "$a" == -o* ]] && [ "${#a}" -gt 2 ]; then
    OUT_FILE="${a#-o}"
    i=$((i + 1))
    continue
  fi
  # Filter GCC-only flags that Rebrew might pass
  case "$a" in
    -fdebug-prefix-map=*|-fno-common|-ffunction-sections|-fdata-sections|-fno-shrink-wrap|-mthumb|-mcpu=*|-mfpu=*|-mfloat-abi=*)
      i=$((i + 1))
      continue
      ;;
  esac
  ARGS+=("$a")
  i=$((i + 1))
done

if [ -z "$OUT_FILE" ]; then
  exec wine "$ARMCC_BIN/armcc.exe" -I"$ARMCC_INC" "${ARGS[@]}"
fi

OUT_DIR="$(cd "$(dirname "$OUT_FILE")" && pwd)"
OUT_BASE="$(basename "$OUT_FILE")"
TMP_OBJ="$OUT_DIR/${OUT_BASE}.armcc.o"
TMP_STUB="$OUT_DIR/${OUT_BASE}.stub.o"
TMP_STUB_C="$OUT_DIR/${OUT_BASE}.stub.c"
trap 'rm -f "$TMP_OBJ" "$TMP_STUB" "$TMP_STUB_C"' EXIT

# Convert absolute /... paths in ARGS to Z:/... so Wine armcc doesn't treat them as /switches
WINE_ARGS=()
for a in "${ARGS[@]}"; do
  if [[ "$a" == -I/* ]]; then
    WINE_ARGS+=("-IZ:${a#-I}")
  elif [[ "$a" == /* ]]; then
    WINE_ARGS+=("Z:$a")
  else
    WINE_ARGS+=("$a")
  fi
done

wine "$ARMCC_BIN/armcc.exe" -I"Z:$ARMCC_INC" "${WINE_ARGS[@]}" -o "Z:$TMP_OBJ"

# Create a tiny dummy anchor symbol so --unresolved=__rebrew_undef resolves
# external calls/globals cleanly while preserving R_ARM_THM_CALL / R_ARM_ABS32
# relocations via --emit_relocs.
cat > "$TMP_STUB_C" <<'EOF'
void __rebrew_undef(void) {}
EOF
wine "$ARMCC_BIN/armcc.exe" -c --cpu=Cortex-M4 --thumb -O0 "Z:$TMP_STUB_C" -o "Z:$TMP_STUB" >/dev/null 2>&1

wine "$ARMCC_BIN/armlink.exe" \
  --ro-base=0x00000000 \
  --rw-base=0x20000000 \
  --entry=__rebrew_undef \
  --unresolved=__rebrew_undef \
  --no_remove \
  --emit_relocs \
  --diag_suppress=L6332W,L6314W,L6320W,L6305W \
  "Z:$TMP_OBJ" "Z:$TMP_STUB" -o "Z:$OUT_DIR/$OUT_BASE" >/dev/null
