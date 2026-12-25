# Heroes III · Fluid U1

An experimental ARM64 build of [VCMI 1.7.5](https://github.com/vcmi/vcmi/tree/6901839ae9760dfcd1d5ff2c4aa4ef6968fee752) for the Snapmaker U1 screen. Fluid work by Damian Borkowski and Paweł Jarczak. Based on the supplied port and Fluid frame bridge.

**Developer preview.** The current Fluid catalog requires a reviewed adapter. A USB folder by itself cannot register the game. Do not copy executables into the printer firmware or launch this as root.

## What the port does

VCMI draws an 800 × 600 software surface. The bridge fits it into 427 × 320 pixels on the 480 × 320 LCD, preserving aspect ratio. Touch contacts starting on either margin are ignored. The client presents via EGL and the existing Fluid frame transport. Start + L1 + R1 held together for one second requests exit. Save first. A forced supervisor stop can discard unsaved progress.

## Build in WSL2 or Linux

Use Ubuntu 24.04 x86-64 on a Linux filesystem, with Git, Clang 18, LLD, CMake, Ninja, pkg-config, Python 3, GCC, binutils-aarch64-linux-gnu, apt, dpkg and debian-archive-keyring. Build from a clean checkout.

```sh
python3 test-launch.py
JOBS=4 bash build.sh
```

The build downloads Bookworm ARM64 packages into a separate sysroot and pins VCMI and its FuzzyLite submodule. The default workspace is ~/heroes-u1-build. Set LAB to a dedicated absolute path to override it. Re-run to resume. If your source tree has diverged, select a new LAB directory. The script does not reset local edits. See config.log and compile.log in LAB.

Each successful run stages a new heroes3-* directory. Inspect system-libs.txt and verify SHA256SUMS from inside it. Static dependency inspection does not cover runtime plugins. The U1 must provide its own EGL, GLES and compatible C runtime.

## Data layout

Use your own compatible desktop game data. Keep it separate from the trusted module. This project contains no commercial game data.

```text
Heroes III/
  Data/
    H3bitmap.lod
    H3sprite.lod
    ... remaining original files
  Maps/
  Mp3/  (optional)
```

Normalize directory and file case for Linux. The two LOD names are detection markers, not a complete installation.

## Integration checklist

1. Validate manifest.json with the Fluid Games SDK and review catalog.inc.example before adding a catalog entry. The existing Doom-specific supervisor checks PK4 data and cannot launch this module unchanged.
2. Provide a trusted run.py for play, play-muted and copy. Require printer idle, recovery access, validated data and GUI restoration. Start bin/game as lava with the approved frame receiver. Do not load executable code from USB.
3. Set U1_GAME_ROOT to the checked data directory, U1_GAME_RUNTIME to the staged module and U1_GAME_SAVE to a writable per-game folder. Pass the Fluid data, control and stop descriptors, receiver UID and session. Provide the selected ALSA configuration and U1_GAME_AUDIO_CARD for sound. Leave the card empty for mute.
4. Verify launch.log in the save directory. Confirm first frame, touch permissions and orientation, controller exit, sound, reopening a save, memory use, AI turns and restoration of Fluid on exit or a fault. Never start a print during the test.
5. Keep the module private pending review of the supplied bridge, dependencies, licenses and corresponding sources. No release or hardware compatibility claim is implied.


## ARM64 lab build 0.1.0

The private draft contains a staged engine, launcher, four AI modules and dependencies. 695 payload hashes verified. Both ARM64 binaries returned version 1.7.5 under QEMU with OEM 2.2.0.262 libraries and the Fluid Mali runtime (including the libmali.so.1 symlink). This checks dynamic loading and version reporting only. No game session, map, audio or real touchscreen test has been completed. The SDK manifest passed validation. A supervised adapter and firmware catalog entry are still required.
