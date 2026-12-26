#!/usr/bin/env bash
# Build the DASBOB Vial firmware in a container. Never touches the keyboard.
set -euo pipefail

VIAL_COMMIT=dd43959ae5c08d8a28d38a1acf7b04e86b14a344
IMAGE=ghcr.io/qmk/qmk_cli@sha256:b7d7fa8fb4432b569931de5ad59098cb788f440ed61a62c5126746b71aee0f4a

cd "$(dirname "$(readlink -f "$0")")"
src=.build/vial-qmk

if [[ ! -d $src/.git ]]; then
    git init -q "$src"
    git -C "$src" remote add origin https://github.com/vial-kb/vial-qmk
fi
if [[ $(git -C "$src" rev-parse -q --verify HEAD || true) != "$VIAL_COMMIT" ]]; then
    git -C "$src" fetch -q --depth 1 origin "$VIAL_COMMIT"
    git -C "$src" checkout -q "$VIAL_COMMIT"
fi
git -C "$src" submodule update -q --init --depth 1 --jobs 4 \
    lib/chibios lib/chibios-contrib lib/lufa lib/pico-sdk lib/printf

rm -rf "$src/keyboards/dasbob"
cp -r keyboards/dasbob "$src/keyboards/dasbob"

podman run --rm --network none -v "$PWD/$src:/qmk_firmware:Z" -w /qmk_firmware \
    -e SKIP_GIT=yes "$IMAGE" \
    bash -c "git config --global --add safe.directory '*' && make -j$(nproc) dasbob:vial"

mkdir -p build
cp "$src/dasbob_vial.uf2" build/
ls -l build/dasbob_vial.uf2
