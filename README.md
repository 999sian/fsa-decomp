# The Legend of Zelda: Four Swords Adventures

[![Build Status](https://github.com/999sian/fsa-decomp/actions/workflows/build.yml/badge.svg)](https://github.com/999sian/fsa-decomp/actions/workflows/build.yml)

This project targets **all three regional releases** of *The Legend of Zelda: Four Swords Adventures* for GameCube and **Navi Trackers**, a separate executable on the Japanese disc. The GameCube goal is readable C/C++ that compiles with the original Metrowerks compiler and matches each retail executable byte for byte.

The discs also contain **Game Boy Advance (GBA) programs**. The GameCube sends them over the link cable into the handheld’s RAM, where they run without a cartridge. We’re decompiling both sides of that connection.

[Progress](#progress-tracker) · [Build the GameCube executables](#building) · [Verify the GBA clients](#verifying-the-gba-clients)

## Progress Tracker

The three regional GameCube builds share one source tree. A change can improve several releases, but each build earns progress only when its own compiled code matches. Navi Trackers has a separate executable and its own totals. GBA matches do not count toward GameCube completion.

[GameCube data](docs/target-progress.json) · [FSA GBA data](gba/fsa/progress.json) · [Navi Trackers GBA data](gba/navi-trackers/progress.json) · [How to refresh the reports](docs/progress-reporting.md)

<!-- TARGETS_START -->
### Game Boy Advance (GBA) clients

| Project | Matched C functions | Match rate | Set aside | Snapshot |
| --- | ---: | ---: | ---: | --- |
| [Four Swords Adventures (3 regions)](gba/fsa/README.md) | 477 / 498 | **95.78%** | 87 | 2026-12-30 |
| [Navi Trackers (19 variants)](gba/navi-trackers/README.md) | 1,249 / 5,464 | **22.86%** | 302 | 2026-12-29 |

These are individual compiler matches, not fully linked clients. FSA counts each region separately. Navi counts identical functions shared across variants once. Both exclude set-aside functions from the match rate.

### GameCube executables

**0 of 4 targets complete.** Each target needs 100% of code bytes and functions matched, a full comparison and a verified retail build.

| Release | Code | Functions | Bytes left | Functions left | Build | Snapshot |
| --- | ---: | ---: | ---: | ---: | --- | --- |
| [USA (Rev 0)](docs/versions/G4SE01.md) | **97.92%** | 99.71% | 92,376 | 34 | Verified | 2026-12-30 |
| [Japan](docs/versions/G4SJ01.md) | **89.46%** | 97.69% | 468,368 | 267 | Verified | 2026-12-30 |
| [Europe](docs/versions/G4SP01.md) | **88.70%** | 97.18% | 514,032 | 327 | Verified | 2026-12-30 |
| [Navi Trackers (Japan)](docs/versions/G4SJ01_NT.md) | **42.52%** | 70.87% | 1,159,964 | 2,366 | Verified | 2026-12-30 |

≥ marks a lower bound and ≤ an upper bound. Partial comparisons include unmeasured functions in the totals. Unverified means the snapshot has no recorded build verification.
<!-- TARGETS_END -->

GameCube code progress counts matched bytes, so matching a large function contributes more than matching a small one. Each GameCube target is measured against its own executable with objdiff. A verified retail checksum can include original objects for unfinished code.

### USA breakdown (`G4SE01`)

Category snapshot from December 30, 2026.

<!-- PROGRESS_START -->
| Category | Matched Code | Matched Functions | Linked Files | Progress |
| :--- | :--- | :--- | :--- | :--- |
| **Overall** | **97.92%** (4,349,656 / 4,442,032 B) | **99.71%** (11,524 / 11,558 fns) | **497 / 970** | `███████████████` |
| **Game Code** | **97.43%** (3,479,100 / 3,570,768 B) | **99.54%** (6,743 / 6,774 fns) | **141 / 575** | `███████████████` |
| **SDK Code** | **99.94%** (237,244 / 237,392 B) | **99.91%** (1,065 / 1,066 fns) | **174 / 178** | `███████████████` |
| **JSystem Code** | **99.91%** (633,312 / 633,868 B) | **99.97%** (3,716 / 3,717 fns) | **182 / 217** | `███████████████` |

*Fuzzy code matching stands at **99.95%** (includes near-matches).*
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

Supply your own legally acquired copy of the corresponding release. The build reads the original executable to recover data and unfinished code. Keep disc images, generated includes, extracted files, compiler packages and linked binaries local. A successful comparison verifies the build, not redistribution rights.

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

## Verifying the GBA clients

The GBA projects use ARM and Thumb code, not the GameCube’s PowerPC code. Run their checks separately from `ninja` using your own disc image.

- **[Four Swords Adventures](gba/fsa/README.md)** — The US, Japanese and European releases each have a `client_thread.bin`. The [regional sources](gba/fsa/src/) include link-cable communication, button input and graphics setup.
- **[Navi Trackers](gba/navi-trackers/README.md)** — The Japanese disc contains seven loaders and twelve course programs. The [shared sources](gba/navi-trackers/src/) are checked against every recorded variant that uses them.

Follow the linked setup instructions, then run the command for your disc from the repository root. The Japanese disc supports both checks; Navi Trackers requires an uncompressed ISO.

```sh
python3 gba/check.py G4SE01 /path/to/USA.iso
python3 gba/check.py G4SJ01 /path/to/Japan.iso
python3 gba/check.py G4SP01 /path/to/Europe.ciso
python3 gba/check.py G4SJ01_NT /path/to/Japan.iso
```

The [verifier](gba/check.py) compiles each published C function, resolves its references at the original GBA address and compares the resulting bytes with the disc. A passing check verifies those functions, not a complete rebuild of the handheld program.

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
  Actor research and game code adaptations. See the [recorded permission and scope](docs/esd/README.md).

See [NOTICE](NOTICE) for attribution and file-specific terms. [CC0](LICENSE) applies only to rights the contributors can dedicate. It does not replace other licences or grant rights to Nintendo's game, SDK, content or trademarks. Retain original notices.

**Before redistribution:** review the SDK ports identified in NOTICE, including GX and `vec`, and the provenance of any generated source. A public repository or attribution alone does not establish permission. The [decompdecomp usage guidance](https://github.com/decompteam/decompdecomp#use-it-responsibly) advises against publishing game code it produces. Keep that output private.

### Community Research & Tooling

- **[sh1ftmaker / fsa](https://github.com/sh1ftmaker/fsa)**: Shared their work with permission to reuse it. Their section layouts, function names and compiler matching research helped identify source-link and code-generation improvements.

- **[Zelda-FSA-Modding](https://github.com/Venomalia/Zelda-FSA-Modding)** (Venomalia et al.):
  Pioneering reverse engineering research on Four Swords Adventures, including `main.dol` string dumps, disc formats, file layouts, and `framework.dol` documentation (see [`docs/community_notes.md`](docs/community_notes.md)).
- **[decomp-toolkit (dtk)](https://github.com/encounter/decomp-toolkit)** & **[dtk-template](https://github.com/encounter/dtk-template)**:
  Build generator, DOL analysis, slicing tools, and CI framework by encounter.
- **[wibo](https://github.com/decompals/wibo)**:
  Lightweight Win32 wrapper for running Metrowerks compilers seamlessly on Linux.
