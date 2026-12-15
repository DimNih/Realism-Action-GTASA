#!/usr/bin/env bash
set -euo pipefail

ROOT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")/.." && pwd)"
INC_FLAGS=("-I$ROOT_DIR/src/mods/blood_stain" "-I$ROOT_DIR/src/mods/light_shadow")
OUT_DIR="/tmp/realism_action_tests"
mkdir -p "$OUT_DIR"

for t in \
    "$ROOT_DIR/tests/test_complex_shadow_core.cpp" \
    "$ROOT_DIR/tests/test_decal_core.cpp" \
    "$ROOT_DIR/tests/test_light_beam_core.cpp" \
    "$ROOT_DIR/tests/test_screen_shadow_core.cpp"
do
    name="$(basename "$t" .cpp)"
    g++ -std=c++17 -O2 "${INC_FLAGS[@]}" "$t" -o "$OUT_DIR/$name"
    (cd "$OUT_DIR" && "./$name" >/dev/null)
    echo "PASS: $name"
done

if g++ -std=c++17 -O2 "${INC_FLAGS[@]}" \
    "$ROOT_DIR/tests/test_screen_shadow_gl.cpp" \
    "$ROOT_DIR/src/mods/light_shadow/screen_shadow_gl.cpp" \
    -o "$OUT_DIR/test_screen_shadow_gl" -lEGL -lGLESv2 2>/dev/null
then
    EGL_PLATFORM=surfaceless LIBGL_ALWAYS_SOFTWARE=1 \
        "$OUT_DIR/test_screen_shadow_gl" "$OUT_DIR/ss_gl_out" quick >/dev/null
    echo "PASS: test_screen_shadow_gl"
else
    echo "SKIP: test_screen_shadow_gl (host EGL/GLESv2 dev libs unavailable)"
fi
