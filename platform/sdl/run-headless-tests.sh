#!/usr/bin/env bash
# Headless regression harness for the Android touch/input port.
#
# Builds the normal desktop target with MSVC and runs the production
# --touch-harness entry point. SDL uses its dummy video driver, so no display,
# phone or emulator is needed.
#
# Usage (from anywhere in the repo):
# bash platform/sdl/run-headless-tests.sh
set -euo pipefail

ROOT="$(cd "$(dirname "${BASH_SOURCE[0]}")/../.." && pwd)"
BUILD_DIR="${REV11_HARNESS_BUILD_DIR:-$ROOT/build/desktop}"
JOBS="${REV11_BUILD_JOBS:-4}"

cd "$ROOT"

cmake -S platform/sdl -B "$BUILD_DIR" -G "Visual Studio 17 2022" -A x64
cmake --build "$BUILD_DIR" --config Release --target Revision11 --parallel "$JOBS"

export PATH="$ROOT/external/lib/x64:$PATH"
exec "$BUILD_DIR/Release/Revision11.exe" --touch-harness
