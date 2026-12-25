#!/bin/bash
set -euo pipefail
base=$(cd "$(dirname "$0")" && pwd)
mkdir -p "${LAB:-$HOME/heroes-u1-build}"
cd "${LAB:-$HOME/heroes-u1-build}"
test -d sysroot/usr/include || bash "$base/sysroot.sh"
if [[ ! -d src ]]; then
 git clone --depth 1 --branch 1.7.5 https://github.com/vcmi/vcmi src
fi
test "$(git -C src rev-parse HEAD)" = 6901839ae9760dfcd1d5ff2c4aa4ef6968fee752
git -C src submodule update --init --depth 1 AI/FuzzyLite
if ! git -C src apply --reverse --check "$base/fluid.patch" 2>/dev/null; then
 git -C src apply --check "$base/fluid.patch"
 git -C src apply "$base/fluid.patch"
fi
cp "$base/cross.cmake" .
cmake -S src -B build -G Ninja -DCMAKE_TOOLCHAIN_FILE="$PWD/cross.cmake" -DFLUID_U1=ON -DCMAKE_BUILD_TYPE=Release -DCMAKE_CXX_FLAGS_RELEASE="-O2 -DNDEBUG" -DENABLE_LAUNCHER=OFF -DENABLE_EDITOR=OFF -DENABLE_TRANSLATIONS=OFF -DENABLE_VIDEO=OFF -DENABLE_NULLKILLER2_AI=OFF -DENABLE_MMAI=OFF -DENABLE_DISCORD=OFF -DENABLE_TEST=OFF >config.log 2>&1 || { tail -25 config.log;exit 1; }
nice -n 10 ninja -C build -j"${JOBS:-4}" >compile.log 2>&1 || { grep -m5 'error:' compile.log;exit 1; }
clang --target=aarch64-linux-gnu --sysroot="$PWD/sysroot" --gcc-toolchain="$PWD/sysroot/usr" -fuse-ld=lld -std=c11 -O2 -Wall -Werror "$base/launch.c" -o launch
python3 "$base/package.py"
