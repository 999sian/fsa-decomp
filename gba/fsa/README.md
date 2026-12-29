# Four Swords Adventures · GBA multiboot

The GameCube sends `agb/client_thread.bin` from `Agb/client_thread.arc` to a connected GBA. Each region has its own client. Addresses overlap, so the `G4SE01`, `G4SJ01` and `G4SP01` source prefixes matter. [Progress](progress.json) counts each regional match separately. Set-aside entries (including assembly) do not count as matched C.

## Check your disc

Use Python 3.10+, [decomp-toolkit](https://github.com/encounter/decomp-toolkit) 1.8.3 (`build/tools/dtk` or `dtk` on PATH), `arm-none-eabi-cpp`, GNU Arm Embedded binutils, and [pret/agbcc](https://github.com/pret/agbcc) (`agbcc` and `old_agbcc` on PATH, release 2026-01-20). From the repository root run the command for each disc you own:

```sh
python3 gba/check.py G4SE01 /path/to/USA.iso
python3 gba/check.py G4SJ01 /path/to/Japan.iso
python3 gba/check.py G4SP01 /path/to/Europe.ciso
```

The [extractor](../extract.py) checks the untouched client and unpacked stage against [regions.json](regions.json). The [verifier](../check.py) assembles [startup.s](startup.s), reads the two embedded headers from your disc, and checks the LZ10 round trip using the original remaining body. It compiles each C source file, extracts the named function symbol, resolves its calls and data references against [symbols.s](symbols.s) and the original instruction stream, and compares the bytes. Most functions use `agbcc -mthumb-interwork -O2`; the marked runtime routines use `old_agbcc -O2 -fno-builtin`.

This is **not a complete client rebuild**. The boot-time disc ID, tick and checksum patches are not applied to the reference inputs. No disc, extracted archive, handheld binary or compiler is distributed. See [COPYING.NEWLIB](../COPYING.NEWLIB) and [NOTICE](../../NOTICE) for the adapted runtime functions.
