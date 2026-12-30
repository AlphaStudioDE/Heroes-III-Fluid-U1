# Heroes III · FluidU1

> **FluidU1 1.3.8 · Compatibility check**  
> The SHA-256 digest of the complete v0.1.1 ARM64 runtime matches the archive expected by the 1.3.8 importer. Keep the archive intact and supply your own game data separately. Earlier gameplay results were measured on previous builds. We have not run this package on a printer with 1.3.8 yet.

**One more turn. On a 3D printer.**

We took Ash out of town on *Arrogance*, rode into a fight and watched the skeletons win. The Snapmaker U1 ran the game locally, with the original adventure map, music and battle animations on its own 480 × 320 screen.

[Prepare your game files](#prepare-your-game-files) · [Performance](#on-the-printer) · [Build instructions](#build-in-wsl2-or-linux) · [FluidU1 integration](#integration-checklist)

> **[Download the verified ARM64 build](https://github.com/AlphaStudioDE/Heroes-III-Fluid-U1/releases/tag/v0.1.1-arm64-lab)** · Choose `Heroes-III-Fluid-U1-arm64-lab.tar.gz` for the runtime. The other archives contain source code and license notices. You need your own Heroes III game files and a FluidU1 Games installation with a compatible Heroes III adapter. A USB stick alone cannot add the missing adapter. The public runtime and the Games menu integration are separate. We tested the adapter from an isolated directory on a physical U1. The stock 1.0.17 menu lacks the Heroes III entry.

**[VCMI runtime · v0.1.1-arm64-lab](https://github.com/AlphaStudioDE/Heroes-III-Fluid-U1/releases/download/v0.1.1-arm64-lab/Heroes-III-Fluid-U1-arm64-lab.tar.gz)** · [Verify the download and check compatibility](LAUNCH-CHECK.md)

## Prepare your game files

1. Install **Heroes of Might and Magic III Complete** on your computer. We tested the classic GOG edition. The HD Edition has not been tested.
2. Create a folder named `Heroes III` on your USB drive. Copy the complete `Data` and `Maps` folders from your installation. Copy `Mp3` too if you want music.
3. Check spelling and capitalization. Rename `mp3` to `Mp3` if needed. Keep all the original files in each folder.

```text
Heroes III/
├── Data/
│   ├── H3bitmap.lod
│   ├── H3sprite.lod
│   └── … remaining game files
├── Maps/
│   └── … .h3m maps
└── Mp3/
    └── … music tracks
```

The two LOD files are detection markers. Copying just those two will leave the game incomplete. Keep the engine and Windows executables off the data drive.

## Launch from FluidU1 Games

Heroes III uses a dedicated VCMI adapter. The printer stores the engine and libraries. The USB folder contains only the game data. You do not need a GTA-style `fluid-game.json` or any Windows executable.

1. On a build with the Heroes III adapter and catalog entry, leave the printer idle, enable SSH recovery and connect the drive.
2. Open **FluidU1 Labs → Games → Add game**, select **Heroes III** and choose **Use this folder**.
3. Choose **Play from USB** or **Copy to printer**. Keep the drive connected during copying or USB play. Local copy imports the top-level LOD, SND and VID files from Data, H3M maps from Maps and optional MP3 tracks from Mp3. Leave at least 1 GiB free after the copy.
4. Select **Heroes III** in the library, then **New Game → Single Scenario**. Choose **Arrogance** to repeat our map test.

If the folder is missing, check the two LOD filenames and put at least one .h3m file directly in Maps. If the screen asks for a game module, check the firmware and adapter first. Saves live separately under `/userdata/fluid-games/saves/heroes3`. Existing local installations are preserved.

### DualSense and audio

Use the left stick for the cursor and the right stick to pan. Square and Triangle act as left and right mouse buttons. Cross confirms and Circle cancels.

With the FluidU1 Games adapter in 1.3.8, select the speaker and volume in FluidU1 Audio before launching. Relaunch to pick up changes. Older adapters may still use the 3% test volume. The existing 0.1.1 engine does not need rebuilding.

On 28 December 2026, a manual recording averaged **28.74 FPS** over 3,053 LCD frames. A separate start test confirmed an upright menu, DualSense input, Jieli playback at the configured 5% and restoration of the printer interface.

Save before exiting. Hold **Start + L1 + R1** together for one second to request exit on a compatible controller. Leave the printer idle during play and wait for FluidU1 to return before printing.

## On the printer

**Games adapter check.** The dedicated adapter started the engine from local storage both muted and with USB audio at 3% software gain. The menu held about 29.9 FPS and FluidU1 returned after the timed stop. The full touchscreen installation flow and physical USB copy remain unverified.

**Release verification, 26 December 2026.** We downloaded the ARM64 archive from GitHub, verified all 695 files on the printer and started with a clean profile. The packaged launcher loaded Arrogance and started combat with the corrected AI defaults. The LCD receiver recorded **28.43 FPS** across 2,359 frames in 83 seconds, including startup. The supervisor restored FluidU1. This test used a temporary adapter and scripted input.

### Earlier scene benchmarks

These measurements come from a separate run with the same AI selection.

| Scene | LCD frame rate |
| --- | ---: |
| Main menu after loading | 29.91 FPS |
| Adventure map, 60-second sample | 29.85 FPS |
| Hero movement, 20-second subset | 29.76 FPS |
| Battle, 15-second sample | 29.03 FPS |
| Full run including startup and loading | 28.92 FPS |

The LCD receiver counted **3,355 frames in about 116 seconds** with a 30 FPS cap. The highest sampled CPU temperature was **54.8 °C**. USB audio ran through a Jieli device at 3% software gain. FluidU1 resumed after the supervised test stopped.

VCMI renders an 800 × 600 software surface. The Mali display bridge fits it into 427 × 320 pixels with narrow margins. Touches starting in those margins are ignored.

We used scripted keyboard and mouse events in the regular single-player menu and BattleAI for combat. Physical touch, controller exit, save recovery and long campaigns still need testing. The experimental `--testmap` route crashed during player initialization. Use the regular menu.

## Upgrading from 0.1.0

The earlier build selected Nullkiller2 even though that module was disabled at build time. The U1 package now selects **Nullkiller** for allies and enemies and checks that both Nullkiller and BattleAI are present. This matches the configuration used on the printer.

Existing profiles are preserved. If your profile explicitly selects Nullkiller2, close the game and change only `ai.adventureAlliedAI` and `ai.adventureEnemyAI` to `Nullkiller` in the game's `vcmi/settings.json`. Back up the file first.

## Build in WSL2 or Linux

Use Ubuntu 24.04 x86-64 on a Linux filesystem, with Git, Clang 18, LLD, CMake, Ninja, pkg-config, Python 3, GCC, binutils-aarch64-linux-gnu, apt, dpkg and debian-archive-keyring. Build from a clean checkout.

```sh
python3 test-launch.py
JOBS=4 bash build.sh
```

The build downloads Bookworm ARM64 packages into a separate sysroot and pins VCMI and its FuzzyLite submodule. The default workspace is ~/heroes-u1-build. Set LAB to a dedicated absolute path to override it. Re-run to resume. If your source tree has diverged, select a new LAB directory. The script does not reset local edits. See config.log and compile.log in LAB.

Each successful run stages a new heroes3-* directory. Inspect system-libs.txt and verify SHA256SUMS from inside it. Static dependency inspection does not cover runtime plugins. The U1 must provide its own EGL, GLES and compatible C runtime.

## Integration checklist

1. Validate manifest.json with the FluidU1 Games SDK and review catalog.inc.example before adding a catalog entry. The existing Doom-specific supervisor checks PK4 data and cannot launch this module unchanged.
2. Stage the dedicated Heroes III adapter for play, play-muted and copy alongside the verified runtime. Require printer idle, recovery access, validated data and GUI restoration. Start bin/game as lava with the approved frame receiver. Do not load executable code from USB.
3. Set U1_GAME_ROOT to the checked data directory, U1_GAME_RUNTIME to the staged module and U1_GAME_SAVE to a writable per-game folder. Pass the FluidU1 data, control and stop descriptors, receiver UID and session. Provide the selected ALSA configuration and U1_GAME_AUDIO_CARD for sound. Leave the card empty for mute.
4. Verify launch.log in the save directory. Confirm first frame, touch permissions and orientation, controller exit, sound, reopening a save, memory use, AI turns and restoration of FluidU1 on exit or a fault. Never start a print during the test.

## Credits

FluidU1 port by **Damian Borkowski and Paweł Jarczak**. Built on [VCMI 1.7.5](https://github.com/vcmi/vcmi/tree/6901839ae9760dfcd1d5ff2c4aa4ef6968fee752). Thanks to the VCMI team for keeping Heroes III playable on new hardware.

This unofficial community project does not include commercial game data.
