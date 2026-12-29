# Navi Trackers · GBA multiboot

The Japanese disc contains seven loaders (`L_01`–`L_07`) and twelve course programs (`RULE0/C_00`–`C_11`) under `tetora/res/Gba`. These are separate from the GameCube's `framework.dol`.

[Progress](progress.json) counts distinct C matches. A match shared by several variants counts once only when address, instruction mode and bytes agree. The filename identifies the first matching variant; the `variants` list records all copies to check. Set-aside entries are excluded from the denominator.

## Check your disc

Use Python 3.10+, `arm-none-eabi-cpp`, GNU Arm Embedded binutils and [pret/agbcc](https://github.com/pret/agbcc) (`agbcc` on PATH, release 2026-01-20). From the repository root:

```sh
python3 gba/check.py G4SJ01_NT /path/to/Japan.iso
```

Use the original **uncompressed G4SJ01 ISO**: [inputs.json](inputs.json) records byte offsets, lengths and SHA-1s for 129 files. The [extractor](../extract.py) checks each input, round-trips the compressed streams, unpacks the seven loader stages and joins each `marvbin_1.bin` to its five decompressed continuations. Code spans the first file boundary.

The [verifier](../check.py) compiles each C source file with `agbcc -mthumb-interwork -O2`, extracts the named function symbol, resolves its calls and data references against [symbols.s](symbols.s) and the original instruction stream, and checks every recorded occurrence. The loader, compressed client stage and resident stage are each checked at their own load address. This does **not** rebuild complete clients or game assets. Extracted data stays local. See [NOTICE](../../NOTICE) and [COPYING.NEWLIB](../COPYING.NEWLIB) for third-party terms.
