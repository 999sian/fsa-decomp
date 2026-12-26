"""Format consecutive DTK binary extracts as big-endian u32 or byte initializers."""

import argparse
import struct
from pathlib import Path


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--bytes", action="store_true", help="emit u8 instead of u32")
    parser.add_argument("--prefix", type=int, help="use only the first N bytes")
    parser.add_argument("sources", type=Path, nargs="+")
    parser.add_argument("output", type=Path)
    args = parser.parse_args()

    data = b"".join(source.read_bytes() for source in args.sources)
    if args.prefix is not None:
        if not 0 < args.prefix <= len(data):
            parser.error(f"cannot extract {args.prefix} bytes from {len(data)} bytes")
        data = data[:args.prefix]
    if args.bytes:
        text = "".join(f"0x{value:02X},\n" for value in data)
    else:
        if not data or len(data) % 4:
            parser.error("expected a nonempty array of 32-bit words")
        text = "".join(f"0x{value:08X},\n" for (value,) in struct.iter_unpack(">I", data))
    args.output.write_text(text, encoding="ascii")
