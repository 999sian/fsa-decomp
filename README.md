# The Legend of Zelda: Four Swords Adventures

[![Build Status](https://github.com/999sian/fsa-decomp/actions/workflows/build.yml/badge.svg)](https://github.com/999sian/fsa-decomp/actions/workflows/build.yml)

This project targets **all three regional releases** of *The Legend of Zelda: Four Swords Adventures* for GameCube and **Navi Trackers**, a separate executable on the Japanese disc. The goal is readable C/C++ that compiles with the original Metrowerks compiler and matches each retail executable byte for byte.

## Progress Tracker

The US, Japanese and European builds share one source tree. A change can improve several releases, but each build earns progress only when its own compiled code matches. Navi Trackers has a separate executable and its own totals.

[Dashboard data](docs/target-progress.json) · [How to refresh the reports](docs/progress-reporting.md)

<!-- TARGETS_START -->
**0 of 4 targets complete.** Each target needs 100% of code bytes and functions matched, a full comparison and a verified retail build.

| Release | Code | Functions | Bytes left | Functions left | Build | Snapshot |
| --- | ---: | ---: | ---: | ---: | --- | --- |
| [USA (Rev 0)](docs/versions/G4SE01.md) | **74.66%** | 94.53% | 1,125,588 | 632 | Unverified | 2026-12-15 |
| [Japan](docs/versions/G4SJ01.md) | **≥53.71%** | ≥77.45% | ≤2,057,376 | ≤2,607 | Partial | 2026-12-15 |
| [Europe](docs/versions/G4SP01.md) | **≥45.78%** | ≥77.53% | ≤2,467,096 | ≤2,603 | Partial | 2026-12-15 |
| [Navi Trackers (Japan)](docs/versions/G4SJ01_NT.md) | **15.47%** | 51.45% | 1,705,912 | 3,943 | Unverified | 2026-10-30 |

≥ marks a lower bound and ≤ an upper bound. Partial comparisons include unmeasured functions in the totals. Unverified means the snapshot has no recorded build verification.
<!-- TARGETS_END -->

Code progress counts matched bytes, so matching a large function contributes more than matching a small one. The figures come from local reports for the regional builds and the [published Navi Trackers results](https://github.com/999sian/fsa-decomp/commit/5466fea06c5f05ea49c8d055987622d57159a6e9).

### USA breakdown (`G4SE01`)

Category snapshot from December 15, 2026.

<!-- PROGRESS_START -->
| Category | Matched Code | Matched Functions | Linked Files | Progress |
| :--- | :--- | :--- | :--- | :--- |
| **Overall** | **74.66%** (3,316,444 / 4,442,032 B) | **94.53%** (10,926 / 11,558 fns) | **455 / 1007** | `███████████░░░░` |
| **Game Code** | **69.10%** (2,467,244 / 3,570,768 B) | **91.32%** (6,186 / 6,774 fns) | **105 / 610** | `██████████░░░░░` |
| **SDK Code** | **99.94%** (237,244 / 237,392 B) | **99.91%** (1,065 / 1,066 fns) | **174 / 179** | `███████████████` |
| **JSystem Code** | **96.54%** (611,956 / 633,868 B) | **98.87%** (3,675 / 3,717 fns) | **176 / 218** | `██████████████░` |

*Fuzzy code matching stands at **98.19%** (includes near-matches).*
<!-- PROGRESS_END -->

## Target Releases

Each regional release has its own `main.dol`. The US release is the default when no version is specified.

| ID | Region | Disc SHA-1 | `main.dol` SHA-1 |
| --- | --- | --- | --- |
| **G4SE01** | USA (Rev 0) | `4bd926835dfbeaae72d01abe5fb581b527154a30` | `d86b3d9f785566e34264035e140ef3daf3cc19f0` |
| **G4SJ01** | Japan | `520d86a7b82c45aaa26cb6dd29300ccfb671cd95` | `56097356bceafde9a64abeab8501b909746ac03c` |
| **G4SP01** | Europe | `e9842565f6f39a321f28f56e621a0b6de58bc960` | `66dbc77f258a64d8bc8d7b0041c619ed70d0c00b` |

### Navi Trackers / Tetra's Trackers (JP)

The Japanese disc also includes `files/DOL/framework.dol` (SHA-1 `ab5f67bcf0687923d8dc1caf5afeb3bb9fe69011`). This executable has its own symbols, configuration and progress under `G4SJ01_NT`.

```sh
python3 configure.py --version G4SJ01_NT
ninja -j3
sha1sum -c config/G4SJ01_NT/build.sha1
```

See [`docs/versions/README.md`](docs/versions/README.md#navi-trackers-g4sj01_nt) for details.

## Building

Supply your own legally acquired disc. The build extracts firmware, font and audio tables into the local build directory. Do not distribute those files or the linked executable.

### Prerequisites

- **Python 3.10+**: Generator and configuration scripts
- **Ninja**: Build execution system (`ninja-build` or via `pip install ninja`)
- On Linux, [wibo](https://github.com/decompals/wibo) is automatically downloaded to run original Metrowerks 32-bit executables.

### Quickstart (USA example)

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

The three regional targets use the same build process. Each expects its corresponding disc in `orig/<VERSION>/`.

| Release | Configure and build |
| --- | --- |
| USA | `python3 configure.py --version G4SE01 && ninja` |
| Japan | `python3 configure.py --version G4SJ01 && ninja` |
| Europe | `python3 configure.py --version G4SP01 && ninja` |

A successful retail checksum can include assembly for unmatched functions. The [progress table](#progress-tracker) measures how much code matches from source.

See the [cross-version notes](docs/versions/README.md) for how functions and source files correspond across regions.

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
