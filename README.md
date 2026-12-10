# Chaos Legion Vita

This is an unofficial native port of *Chaos Legion* (PC version, 2003) for the **PlayStation Vita / PS TV**.

Unlike emulators or translation layers, the engine is ported to native ARMv7 C++ targeting **vitaGL**, **SceAudioOut**, and **SceAvPlayer** with native DualShock-to-Vita controls, GPU matrix-palette skinning, and 60 FPS gameplay.

**This repository does not contain any original Capcom game assets, executables, textures, audio, or video files. The authors do not promote or condone piracy in any way. To play this port on your PS Vita, you must provide game data from your own legally obtained PC copy of *Chaos Legion*.**

## Features

- Native ARMv7 PS Vita build (`CHLG00002`), auto-clocked to `444 / 222 / 222 / 166 MHz` on boot
- Hardware-accelerated D3D8-to-vitaGL rendering with GPU skinning, shadows, cloth physics, and Low default quality preset tuned for 60 FPS
- BGM playback (`stb_vorbis` `.ogg`) and spatialized 3D sound effects (`SceAudioOut`)
- Pre-rendered cutscene playback via `SceAvPlayer` (when transcoded to `.mp4`)
- Native PS Vita controller + safe-zone Rear Touchpad (`L2` / `R2`) mapping
- Optional built-in trainer menu (**OFF by default**, toggled via `L + R + Select` or Pause/Option menu)

## Screenshots (Real PS Vita Hardware)

Captured directly from native `960x544` PS Vita SGX543 framebuffer output:

| Final Boss Arena (`ST39` — Sieg vs Siela) | Intermission Menu |
| :---: | :---: |
| ![Final Boss Arena](screenshots/vita_final_boss_siela.png) | ![Intermission](screenshots/vita_intermission.png) |

| Pre-rendered Cutscene (`SceAvPlayer`) | Stage Results |
| :---: | :---: |
| ![Epilogue Cutscene](screenshots/vita_cutscene_epilogue.png) | ![Stage Results](screenshots/vita_stage_results.png) |

| Stage Results (Built-in Trainer Active) | Post-Credits Clear Data Prompt |
| :---: | :---: |
| ![Stage Results with Trainer](screenshots/vita_stage_results_trainer.png) | ![Clear Data Prompt](screenshots/vita_clear_data_prompt.png) |

## What You Need Before Starting

- A PS Vita or PS TV running custom firmware (HENkaku / Ensō) with **VitaShell**
- Around **900 MB** of free space on `ux0:`
- `libshacccg.suprx` installed for runtime shader compilation
- Your own legally obtained PC copy of *Chaos Legion* (with `data.uha` / `sound.uha` extracted if using an unextracted installer)

## Setup Instructions (For End Users)

### 1. Shader Compiler & Plugins

- **Required (`libshacccg.suprx`):** The port compiles Cg shaders at runtime via `vitashark` / `SceShaccCg`. If you do not already have `ur0:data/libshacccg.suprx`, follow [this guide](https://samilops2.gitbook.io/vita-troubleshooting-guide/shader-compiler/extract-libshacccg.suprx) to extract it directly on your console.
- **Note on plugins:** Unlike Android/Win32 wrapper ports, this is a native PS Vita executable, so `kubridge.skprx` is **not** required. If you run `FdFix`, do not install it alongside `rePatch`.

### 2. Prepare Your PC Game Files

From an extracted *Chaos Legion* PC directory (where `ChaosLegion.exe` and `config.txt` reside; if your copy only has `data.uha` and `sound.uha`, extract them first during PC setup), gather:

- Root config files: `CLDIP.DAT`, `ENG_LAN.dat`, `config.txt`
- Asset folders: `ALG/`, `BG/`, `IHT/`, `TIM/`, `model/`, `sound/`
- Optional movies: `MOVIE/` *(PC `.mpg` / `.m1v` cutscenes must be converted to `.mp4` with matching uppercase filenames such as `MOVIE/PROLOGUE.mp4`, `MOVIE/TITLE.mp4`, `MOVIE/CAPROGO.mp4`, `MOVIE/SCENE01.mp4` .. `MOVIE/SCENE10.mp4`, `MOVIE/GEI.mp4`, `MOVIE/SIELA.mp4`, `MOVIE/EPILOGUE.mp4` for `SceAvPlayer` playback; if omitted, cutscenes are skipped cleanly)*

You do **not** need `.exe`, `.dll`, or PC save files (`CL_UD*.DAT`).

> **Tip:** Make sure `CLDIP.DAT` and `TIM/pc/PERM_CL4_AddTex00.tga` are included — `CLDIP.DAT` controls original combat flags including Soul Orb drops from defeated enemies.

<details>
<summary>Optional: stage and validate assets automatically with Python (and convert cutscenes with ffmpeg)</summary>

```sh
# Copy required PC assets into ./vita_data_staging/
python3 tools/prepare_data.py --src "/path/to/Chaos Legion PC" --out ./vita_data_staging

# Optional: also transcode MOVIE/*.mpg and *.m1v to Vita-compatible MP4 using ffmpeg
python3 tools/prepare_data.py --src "/path/to/Chaos Legion PC" --out ./vita_data_staging --convert-movies
```

You can also invoke `./scripts/stage_assets.sh "/path/to/Chaos Legion PC" ./vita_data_staging`.

</details>

### 3. Transfer Data to the Vita

Create `ux0:data/chaos_legion/` on your PS Vita and copy the staged files and folders into it so the layout looks like:

```text
ux0:data/chaos_legion/
├── CLDIP.DAT
├── ENG_LAN.dat
├── config.txt
├── ALG/
├── BG/
├── IHT/
├── MOVIE/          (optional .mp4 cutscenes)
├── TIM/
├── model/
└── sound/
```

**Transfer options:**

- **SD2Vita / microSD:** Put the card in your PC and copy directly (fastest).
- **USB:** Open VitaShell, set USB mode in **Start** menu, and press **Select**.
- **FTP:** Press **Select** in VitaShell with FTP selected and upload via FileZilla.

### 4. Install the VPK

Download `ChaosLegion_CHLG00002.vpk` from the [Releases](../../releases) page, transfer it to your Vita (for example `ux0:vita-ports/` or `ux0:`), open **VitaShell**, press **Cross (`X`)** on the `.vpk`, and confirm installation (accept extended permissions prompt if shown).

### 5. Launch

Open the **Chaos Legion Vita** bubble on the LiveArea and start playing.

*(Optional)* [PSVshell](https://github.com/Electry/PSVshell/releases) works normally if you want custom clock profiles, though the port already enables `444 / 222 / 222 / 166 MHz` clocks automatically.

## Controls

| PS Vita Input | In-Game Action |
| --- | --- |
| **Left Analog Stick** | Move / Run |
| **Right Analog Stick** | Camera Rotate / Pitch |
| **Square** | Sword Attack (Sieg) / Shoot (Arcia) |
| **Cross** | Jump / Double Jump (also acts as Confirm in menus) |
| **Triangle** | Legion Attack / Assist Skill |
| **Circle** | Summon / Recall Legion (Cancel in menus) |
| **L Trigger** | Lock-On / Strafe |
| **R Trigger** | Guard / Sidestep / Special |
| **Rear Touch Upper-Left** *(or physical L2 on grips/PSTV)* | Switch Equipped Legion Crest (`L2`) |
| **Rear Touch Upper-Right** *(or physical R2 on grips/PSTV)* | Switch Legion Stance Offensive/Passive (`R2`) |
| **D-Pad** | Navigate menus / Quick actions |
| **Start** | Pause Menu |
| **Select** | Map / HUD toggle |
| **L + R + Select** | Toggle Optional Trainer Menu |
| **L + R + Start** | Toggle Performance FPS Overlay |

Rear touchpad trigger zones are restricted to the upper-left and upper-right quadrants so normal hand grips on the lower back panel do not cause accidental Crest or Stance switches.

## Optional Built-in Trainer

An optional Dark_XIII-style Trainer is built in and **disabled by default** on every boot:

- Open it with **L + R + Select**, or select **TRAINER** inside the **Pause** or **Options** menu.
- Features: Toggle Trainer Mode (`[ON]`/`[OFF]`), Freeze Health, Freeze Soul, Unlock All Legions, Grant Sieg Items, Swap Crests (when not actively summoned), and adjust Legion EXP or individual items (Sieg 1, Sieg 2, Arcia).

## Known Issues

- Original PC `.mpg` / `.m1v` cutscenes do not play natively without transcoding them to baseline H.264/AAC `.mp4` files (see step 2).
- Swapping equipped Crests via the Trainer mid-stage while a Legion is actively summoned is blocked until you recall the Legion first.

## Build Instructions (For Developers)

Requires [VitaSDK](https://vitasdk.org/) with `vitaGL`, `vitashark`, `SceShaccCgExt`, `mathneon`, and `zlib` installed.

```sh
git clone https://github.com/dtwnkhung/chaos-legion-vita-port.git
cd chaos-legion-vita-port
cmake -B build .
cmake --build build -j
```

This produces `build/decomp/chaos_legion_decomp.vpk` (`CHLG00002`, `Chaos Legion Vita`).

To build and run the host regression test suite on macOS/Linux:

```sh
cmake -B build_host -DCL_TARGET=host_test .
cmake --build build_host --target test_decomp -j
```

## ❤️ Support the Project

If you enjoy my work and would like to support future game ports,
consider buying me a coffee. Donations are completely optional
and greatly appreciated!

[![Ko-fi](https://ko-fi.com/img/githubbutton_sm.svg)](https://ko-fi.com/quangnhat99905)

## Credits

- **Capcom** for creating *Chaos Legion* (2003).
- [Rinnegatamante](https://github.com/Rinnegatamante) for **vitaGL**, **vitashark**, and **SceShaccCgExt**.
- **VitaSDK** team and homebrew contributors for toolchain, headers, and `mathneon`.
- **Sean Barrett** for **stb_vorbis** (`decomp/thirdparty/stb_vorbis.c`).
- Dark_XIII for the original Chaos Legion PC trainer memory layout reference.

## License

MIT, see [LICENSE](LICENSE).

## Disclaimer

*Chaos Legion* is a trademark of Capcom Co., Ltd. © Capcom Co., Ltd. All rights reserved.

This project is an unofficial, non-commercial fan port created for preservation and compatibility on PlayStation Vita. It is not affiliated with, endorsed by, or supported by Capcom.
