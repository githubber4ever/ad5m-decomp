# shared build environment
# shellcheck shell=bash  # only ever sourced from build.sh (#!/bin/bash); uses BASH_SOURCE
# Fail loudly rather than derive a wrong REFORGE_ROOT when sourced from a
# shell without BASH_SOURCE (e.g. POSIX sh, where ${BASH_SOURCE[0]} is a
# bad substitution and $0 is the shell, not this file).
if [ -z "${BASH_SOURCE:-}" ]; then
    echo "env.sh: must be sourced from bash (BASH_SOURCE unavailable)" >&2
    # `return` only stops the caller when the caller checks `$?` (e.g.
    # `sh -c '. env.sh; rest'` continues with empty vars, defeating the
    # guard). Exit the shell so sourcing from sh/dash fails loudly;
    # bash callers always take the BASH_SOURCE path below.
    exit 1
fi
# Executed (not sourced) under bash BASH_SOURCE is set, so the guard above
# passes and the exports evaporate with the child shell. Fail loudly instead.
if [ "${BASH_SOURCE[0]}" = "$0" ]; then
    echo "env.sh: must be sourced, not executed (exports would be lost): source tools/build/env.sh" >&2
    exit 1
fi
# Canonicalise BASH_SOURCE like build-stock-*.sh: a symlinked env.sh
# otherwise roots REFORGE_ROOT at the link's directory (e.g. /tmp -> /).
_ENV_RAW="${BASH_SOURCE[0]}"
if [ "$_ENV_RAW" != "${_ENV_RAW#*/}" ]; then :; else
    _ENV_FOUND="$(command -v -- "$_ENV_RAW" 2>/dev/null || true)"
    [ -n "$_ENV_FOUND" ] && _ENV_RAW="$_ENV_FOUND"
fi
if command -v python3 >/dev/null 2>&1; then
    _ENV_PATH="$(python3 -c 'import os,sys; print(os.path.realpath(sys.argv[1]))' "$_ENV_RAW")"
else
    _ENV_PATH="$_ENV_RAW"
fi
SCRIPT_DIR="$(cd "$(dirname "$_ENV_PATH")" && pwd -P)"
unset _ENV_RAW _ENV_FOUND _ENV_PATH
REFORGE_ROOT="$(cd "$SCRIPT_DIR/../.." && pwd)"
export REFORGE_ROOT
export BUILDROOT_GIT="$REFORGE_ROOT/vendor/buildroot"
export BR2_EXTERNAL_DIR="$REFORGE_ROOT/br-external"
export OUTPUT_DIR="$REFORGE_ROOT/build/output"
MULTICORE="-j$(nproc 2>/dev/null || sysctl -n hw.ncpu 2>/dev/null || echo 1)"
export MULTICORE
