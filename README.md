# Path Tracing for Xenoblade Chronicles X: Definitive Edition (PC recompilation)

A mod for [XCX Recomp](https://github.com/jmars125/xcx-recomp) **0.1.23** that replaces the game's lighting with path tracing: sunlight, shadows, sky light, bounce light, lamps and reflections are traced with rays through the game's world. DLSS is used for upscaling, and NVIDIA Frame Generation can be added.

This is an **early alpha**. Expect heavy GPU load, some picture errors and stutter.

## What this package contains, and what it does not

Only source code and scripts. There is no game code, no game data, no built program and no NVIDIA library in it. The program is built on your PC from your own game files.

## What you need

- Windows 10 or 11 (64-bit) and an **NVIDIA RTX** graphics card with a current driver. Frame Generation needs an RTX 40 card or newer. Only one PC was tested: a laptop with an RTX 5080.
- The game already installed with **XCX Recomp 0.1.23** and game update **2.0.0**. Other versions are refused.
- About 12 GB of free space during the installation; most of it is freed afterwards.

The installer looks for everything else itself:

| What | Needed? | If it is missing, the installer offers to download it from |
|---|---|---|
| The XCX Recomp 0.1.23 setup folder (its compiler builds the mod) | yes | [the XCX Recomp release page](https://github.com/jmars125/xcx-recomp/releases/tag/v0.1.23), 140 MB |
| NVIDIA DLSS (`nvngx_dlss.dll` 310.9.1) | yes | [NVIDIA's DLSS repository](https://github.com/NVIDIA/DLSS/tree/v310.9.1), 56 MB |
| NVIDIA Frame Generation (Streamline 2.14.16) | no | [NVIDIA's Streamline release page](https://github.com/NVIDIA-RTX/Streamline/releases/tag/v2.14.16), 263 MB |

It shows the file, its size, its address and its licence and **asks before every download**. A downloaded file is only used when its checksum is the expected one and, for NVIDIA's files, when NVIDIA's signature is valid. NVIDIA's files stay under NVIDIA's own licences.

## Install

1. Download the zip from the [Releases](../../releases) page and unpack it completely, into a folder with a short path.
2. Double-click `Install Path Tracing Mod.cmd`.
3. Choose your game folder (the one with `xcx.exe`, `exefs` and `romfs`).
4. Answer the questions about missing files, then wait while it builds. This can take a while, depending on your processor.
5. Choose whether the mod starts with a copy of a save you have or with a new game.

Then start one of these in the game folder:

| File | Picture |
|---|---|
| `Play Path Tracing Quality.cmd` | DLSS Quality (67 %) |
| `Play Path Tracing Performance.cmd` | DLSS Performance (50 %), the fastest |
| `... FG 2x.cmd` | the same with Frame Generation, only there if you installed it |

The game runs borderless at your screen's resolution. `F1` opens the menu; the path tracing settings are on the **Graphics** tab. In the first minutes, and in every new area, the mod prepares its shaders: the picture can stutter and the frame rate is lower until that is done.

Your game, its save and its settings are only read, never changed. The mod lives in `path-tracing` inside the game folder, with its **own save** (`path-tracing\profile`).

Installing a newer version of the mod keeps its save and settings. `Uninstall Path Tracing Mod.cmd` removes it and asks before it deletes the mod's save.

## Known problems

- **Frame rate.** On the RTX 5080 laptop at 4K with DLSS Performance and without Frame Generation, two outdoor places typically ran at 47 to 54 frames per second, with drops below 40. Other areas can be slower, and slower cards were not tested.
- With Frame Generation, NVIDIA Reflex keeps the shown frames just below your screen's refresh rate. On a 60 Hz screen that is about 58 shown, 29 of them real.
- A character's eyes were seen glowing blue a few times. The cause is not known.
- Fine objects can flicker or leave a trail when the camera moves quickly.
- Faces can have hard shadows in direct sun.
- Combat, Skells, indoor areas and night were tested much less than walking outdoors by day.
- Cheats are not part of the mod's program. It cannot be combined with other mods that replace `xcx.exe`.

If something fails, the logs are in `path-tracing\logs` (`install-build.log` for the installation). They can contain folder names of your PC, so look through them before you post them.

## Credits and licence

The mod's source is MIT licensed, see [LICENSE](LICENSE). It is built on XCX Recomp and the projects that one is built on. SPIRV-Tools (Apache-2.0), a prefix scan from NVIDIA Falcor (BSD-3-Clause), a part of NVIDIA's device-generated-commands sample (Apache-2.0) and NVIDIA's Streamline header files (MIT) are used; everything is listed in [THIRD_PARTY_NOTICES.md](THIRD_PARTY_NOTICES.md).

This is a fan project. It is not connected to or approved by Nintendo, Monolith Soft or NVIDIA. You need your own copy of the game.
