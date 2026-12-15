#!/usr/bin/env bash
set -euo pipefail

SCRIPT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
NDK_HOME="${ANDROID_NDK_HOME:-}"

if [[ -z "$NDK_HOME" ]]; then
    if [[ -d "$HOME/Android/Sdk/ndk" ]]; then
        NDK_HOME="$(ls -1d "$HOME/Android/Sdk/ndk/"* 2>/dev/null | sort -V | tail -n 1 || true)"
    fi
fi

if [[ -z "$NDK_HOME" || ! -x "$NDK_HOME/ndk-build" ]]; then
    echo "Error: ndk-build not found. Set ANDROID_NDK_HOME." >&2
    exit 1
fi

BUILD_LINK="/tmp/RealismActionBuild"
ln -sfn "$SCRIPT_DIR" "$BUILD_LINK"

"$NDK_HOME/ndk-build" \
    NDK_PROJECT_PATH="$BUILD_LINK" \
    APP_BUILD_SCRIPT="$BUILD_LINK/Android.mk" \
    NDK_APPLICATION_MK="$BUILD_LINK/Application.mk" \
    -j"$(nproc)" "$@"

