"""Format a DTK binary extract as big-endian u32 initializers."""

import struct
import sys
from pathlib import Path


if __name__ == "__main__":
    source, output = map(Path, sys.argv[1:])
    data = source.read_bytes()
    if not data or len(data) % 4:
        sys.exit(f"{source}: expected a nonempty array of 32-bit words")
    output.write_text(
        "".join(f"0x{struct.unpack_from('>I', data, i)[0]:08X},\n" for i in range(0, len(data), 4)),
        encoding="ascii",
    )
