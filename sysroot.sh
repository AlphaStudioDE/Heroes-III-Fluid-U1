#!/bin/bash
set -eu
d=$PWD
mkdir -p lists/partial debs/partial sysroot
touch status
echo "deb [arch=arm64 signed-by=/usr/share/keyrings/debian-archive-keyring.gpg] https://deb.debian.org/debian bookworm main" > repo.list
apt(){ apt-get -o Dir::Etc::sourcelist="$d/repo.list" -o Dir::Etc::sourceparts=- -o Dir::State::status="$d/status" -o Dir::State::lists="$d/lists" -o Dir::Cache::archives="$d/debs" -o APT::Architecture=arm64 -o Acquire::Languages=none -o Dir::Cache::pkgcache="" -o Dir::Cache::srcpkgcache="" "$@"; }
apt update
apt -y --download-only --no-install-recommends install libstdc++-12-dev libminizip-dev libsdl2-dev libsdl2-image-dev libsdl2-mixer-dev libsdl2-ttf-dev libtbb-dev libsquish-dev libegl-dev libgles-dev libboost-filesystem-dev libboost-thread-dev libboost-program-options-dev libboost-locale-dev libboost-iostreams-dev libboost-date-time-dev liblua5.4-dev
for f in debs/*.deb; do dpkg-deb -x "$f" sysroot; done
python3 - <<'PY'
from pathlib import Path
import os
root=Path("sysroot").resolve()
for p in (root/"usr/lib/aarch64-linux-gnu").glob("*.so"):
    if p.is_symlink() and p.readlink().is_absolute():
        dst=root/p.readlink().relative_to("/")
        if dst.is_file():
            p.unlink()
            p.symlink_to(os.path.relpath(dst,p.parent))
PY
