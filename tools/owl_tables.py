"""Extract the EOWL path tables and emit relocatable references for the local DOL."""
import re
import struct
import sys
from pathlib import Path


def generate(dol, symbols):
    header = struct.unpack_from(">54I", dol)
    addresses = {name: int(addr, 16) for name, addr in
                 re.findall(r"^(lbl_\w+) = \.\w+:0x([0-9A-Fa-f]+);", symbols, re.M)}

    def read(name, size):
        addr = addresses[name]
        for off, start, length in zip(header, header[18:], header[36:]):
            if start <= addr and addr + size <= start + length:
                pos = off + addr - start
                if pos + size > len(dol):
                    raise ValueError(f"Truncated DOL data for {name}")
                return dol[pos:pos + size]
        raise ValueError(f"{name} outside DOL data")

    base = addresses["lbl_80472848"]
    if addresses["lbl_804742A8"] - base != 0x1A60:
        raise ValueError("Unexpected EOWL table layout")
    data = read("lbl_80472848", 0x1AAA)
    refs = struct.unpack(">66I", read("lbl_804AD900", 0x108))
    small = {addresses[name]: name for name in (f"lbl_{i:08X}" for i in range(0x805429D8, 0x805429F8, 4))}
    for name in small.values():
        yield f'extern "C" const u8 {name}[];'
    for name, start, end, kind in (
        ("owlPaths", 0, 0x1790, "u8"),
        ("owlPartnerPath", 0x1790, 0x17C0, "u8"),
        ("owlEffects", 0x17C0, 0x1A48, "u32"),
        ("owlPartnerFlags", 0x1A48, 0x1A60, "u8"),
        ("lbl_804742A8", 0x1A60, 0x1A98, "s32"),
        ("owlColors", 0x1A98, 0x1AAA, "OwlColor"),
    ):
        storage = 'extern "C"' if start in (0, 0x1A60) else 'static'
        # Six RGB entries are stored on disc. Keep a zero-initialized fallback
        # for the seventh nonzero value of the three-bit actor parameter.
        count = "7" if kind == "OwlColor" else ""
        yield f"{storage} const {kind} {name}[{count}] = {{"
        block = data[start:end]
        if kind == "u32":
            for value, in struct.iter_unpack(">I", block):
                yield f"0x{value:08X},"
        elif kind == "s32":
            for first, second in struct.iter_unpack(">ii", block):
                yield f"{first}, {second},"
        elif kind == "OwlColor":
            for rgb in struct.iter_unpack("BBB", block):
                yield "{%d, %d, %d}," % rgb
        else:
            for i in range(0, len(block), 16):
                yield ", ".join(map(str, block[i:i+16])) + ","
        yield "};"

    for i, name in enumerate(("owlPartnerScripts", "owlScripts", "owlTriggers")):
        yield f"static const u8* {name}[22] = {{"
        for value in refs[i*22:(i+1)*22]:
            if value in small:
                yield small[value] + ","
            elif base <= value < base + 0x1790:
                yield f"owlPaths + 0x{value-base:X},"
            elif base + 0x1790 <= value < base + 0x17C0:
                yield f"owlPartnerPath + 0x{value - base - 0x1790:X},"
            else:
                raise ValueError(f"Unknown EOWL path pointer 0x{value:X}")
        yield "};"


if __name__ == "__main__":
    binary, symbols, output = map(Path, sys.argv[1:])
    text = "\n".join(generate(binary.read_bytes(), symbols.read_text()))
    output.parent.mkdir(parents=True, exist_ok=True)
    output.write_text(text + "\n", encoding="ascii")
