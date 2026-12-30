# The Legend of Zelda: Four Swords Adventures

[![Build Status](https://github.com/999sian/fsa-decomp/actions/workflows/build.yml/badge.svg)](https://github.com/999sian/fsa-decomp/actions/workflows/build.yml)
[![Matched Code](https://img.shields.io/badge/Code-42.52%25-yellow.svg)](https://github.com/999sian/fsa-decomp)
[![Matched Functions](https://img.shields.io/badge/Functions-70.87%25-green.svg)](https://github.com/999sian/fsa-decomp)
[![Linked Objects](https://img.shields.io/badge/Linked_Files-181%20%2F%20529-blue.svg)](https://github.com/999sian/fsa-decomp)

A matching decompilation of **The Legend of Zelda: Four Swords Adventures** (GameCube), targeting **G4SE01 — USA, Rev 0**. This branch carries the **Navi Trackers** (Tetra's Trackers) work: the separate Japanese executable `framework.dol`, built as `G4SJ01_NT`.

The goal of this project is to produce readable, idiomatic C/C++ source code that compiles with the original Metrowerks compiler and links to a `main.dol` binary that is **byte-for-byte identical** to the retail release.

> Supply your own legally acquired disc. The build extracts firmware, font and audio tables into the local build directory. Do not distribute those files or the linked executable.

---

## Target Releases

| ID | Region | Disc SHA-1 | `main.dol` SHA-1 | Status |
| :--- | :--- | :--- | :--- | :--- |
| **G4SE01** | USA (Rev 0) | `4bd926835dfbeaae72d01abe5fb581b527154a30` | `d86b3d9f785566e34264035e140ef3daf3cc19f0` | **Primary Target** (29.74% code matched) |
| **G4SJ01** | Japan | `520d86a7b82c45aaa26cb6dd29300ccfb671cd95` | `56097356bceafde9a64abeab8501b909746ac03c` | **Supported** (0.28% code matched, retail verified) |
| **G4SP01** | Europe | `e9842565f6f39a321f28f56e621a0b6de58bc960` | `66dbc77f258a64d8bc8d7b0041c619ed70d0c00b` | **Supported** (0.27% code matched, retail verified) |

### Navi Trackers / Tetra's Trackers (JP)

The Japanese disc ships a second executable, `files/DOL/framework.dol` (SHA-1 `ab5f67bcf0687923d8dc1caf5afeb3bb9fe69011`), built as the separate **`G4SJ01_NT`** target. See the [verified snapshot](docs/versions/G4SJ01_NT.md) and [dashboard data](docs/target-progress.json).

```sh
python3 configure.py --version G4SJ01_NT
ninja -j3
sha1sum -c config/G4SJ01_NT/build.sha1
```
---

## Progress Tracker

The badges and table report Navi Trackers (`G4SJ01_NT`) against `framework.dol`. The retail checksum also covers original objects for unfinished code.

<!-- PROGRESS_START -->
| Category | Matched Code | Matched Functions | Linked Files | Progress |
| :--- | :--- | :--- | :--- | :--- |
| **Overall** | **42.52%** (858,084 / 2,018,048 B) | **70.87%** (5,755 / 8,121 fns) | **181 / 529** | `██████░░░░░░░░░` |
| **Game Code** | **39.08%** (743,304 / 1,902,060 B) | **68.97%** (5,233 / 7,587 fns) | **104 / 452** | `██████░░░░░░░░░` |
| **SDK Code** | **100.00%** (113,600 / 113,600 B) | **100.00%** (515 / 515 fns) | **75 / 75** | `███████████████` |
| **JSystem Code** | **100.00%** (1,180 / 1,180 B) | **100.00%** (7 / 7 fns) | **2 / 2** | `███████████████` |

*Fuzzy code matching stands at **58.56%** (includes near-matches).*
<!-- PROGRESS_END -->
---

## Building

### Prerequisites

- **Python 3.10+**: Generator and configuration scripts
- **Ninja**: Build execution system (`ninja-build` or via `pip install ninja`)
- On Linux, [wibo](https://github.com/decompals/wibo) is automatically downloaded to run original Metrowerks 32-bit executables.

### Quickstart

1. **Clone the repository**:
   ```sh
   git clone https://github.com/999sian/fsa-decomp.git
   cd fsa-decomp
   ```

2. **Provide your original game disc**:
   Place an ISO, RVZ, or GCM of the USA retail release into `orig/G4SE01/`:
   ```sh
   mkdir -p orig/G4SE01
   cp /path/to/FourSwordsAdventures.iso orig/G4SE01/
   ```

3. **Configure the project**:
   ```sh
   python3 configure.py
   ```

4. **Build and verify**:
   ```sh
   ninja
   ```
   A successful build will link the executable and conclude with:
   ```text
   build/G4SE01/main.dol: OK
   ```
### Multi-Version Builds

All three retail releases configure and build cleanly to verified retail executables:

- **USA (`G4SE01`)**: `python3 configure.py --version G4SE01 && ninja` (default, links compiled C++ source files)
- **Japan (`G4SJ01`)**: `python3 configure.py --version G4SJ01 && ninja` (links assembly baseline slices)
- **Europe (`G4SP01`)**: `python3 configure.py --version G4SP01 && ninja` (links assembly baseline slices)

Each version expects its retail game disc in `orig/<VERSION>/` (e.g. `orig/G4SJ01/` or `orig/G4SP01/`).
All versions link to byte-identical retail executables (`build/<VERSION>/main.dol: OK`).

*Cross-version function correspondence and source split propagation are actively developed by the `versions` workflow (see [`docs/versions/README.md`](docs/versions/README.md)).*
---

## Diffing with objdiff

This project supports interactive diffing via [encounter/objdiff](https://github.com/encounter/objdiff):

1. Download the latest release of `objdiff` from [GitHub Releases](https://github.com/encounter/objdiff/releases).
2. Set the project directory in `objdiff` to the repository root. It will automatically load `objdiff.json`.
3. Select an object from the sidebar to inspect matched and unmatched functions with real-time rebuild on file save.

---

## Credits & Attributions

This decompilation stands on the shoulders of the wider GameCube and Zelda reverse engineering community.

### Donor Projects (Imported Source Code)

We gratefully acknowledge source code, structures, and headers adapted from the following donor projects:

- **[Mario Kart: Double Dash!! Decompilation](https://github.com/doldecomp/mkdd)** (`doldecomp/mkdd`):
  Base JSystem framework sources (`JKernel`, `JSupport`, `JUtility`), headers, and MSL C runtime.
- **[The Wind Waker Decompilation](https://github.com/zeldaret/tww)** (`zeldaret/tww`):
  GBA subsystem (`GBAJoyBoot`), JMessage processor structures, and Zelda framework architecture.
- **[Twilight Princess Decompilation](https://github.com/zeldaret/tp)** (`zeldaret/tp`):
  JAudio2 interface definitions, JParticle layout, J2DGraph (`J2DWindow`, `J2DPicture`), and J3D animator components.
- **[Pikmin 2 Decompilation](https://github.com/projectPiki/pikmin2)** (`projectPiki/pikmin2`):
  J3D (`GraphBase`, `GraphLoader`, `GraphAnimator`), Dolphin SDK / MSL runtime implementations.
- **[Dolphin SDK 2004](https://github.com/doldecomp/dolsdk2004)** (`doldecomp/dolsdk2004`):
  SDK function identification and GX/vec implementations.
- **[Animal Crossing Decompilation](https://github.com/ACreTeam/ac-decomp)** (`ACreTeam/ac-decomp`):
  GBA joybus communications (`GBAKey.c`, `GBAGetProcessStatus`).
- **[EverydaySimpleDev / FSA-Decomp](https://github.com/EverydaySimpleDev/FSA-Decomp)**:
  Actor research and game code adaptations. See the [permission record](docs/esd/README.md).

See [NOTICE](NOTICE) for attribution and file-specific terms. CC0 applies only to rights the contributors can dedicate. Retain the original notices.

### Community Research & Tooling

- **[Zelda-FSA-Modding](https://github.com/Venomalia/Zelda-FSA-Modding)** (Venomalia et al.):
  Pioneering reverse engineering research on Four Swords Adventures, including `main.dol` string dumps, disc formats, file layouts, and `framework.dol` documentation (see [`docs/community_notes.md`](docs/community_notes.md)).
- **[decomp-toolkit (dtk)](https://github.com/encounter/decomp-toolkit)** & **[dtk-template](https://github.com/encounter/dtk-template)**:
  Build generator, DOL analysis, slicing tools, and CI framework by encounter.
- **[wibo](https://github.com/decompals/wibo)**:
  Lightweight Win32 wrapper for running Metrowerks compilers seamlessly on Linux.
