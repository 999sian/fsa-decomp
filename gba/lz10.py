"""GBA BIOS LZ10 streams with the alignment used by the multiboot clients."""
from struct import unpack_from


def word(data, at):
    return unpack_from('<I', data, at)[0]


def unpack(raw, offset=0):
    header = word(raw, offset)
    assert header & 255 == 0x10
    size = header >> 8
    out = bytearray()
    i = offset + 4
    while len(out) < size:
        flags = raw[i]
        i += 1
        for bit in range(7, -1, -1):
            if flags & (1 << bit):
                pair = raw[i] * 256 + raw[i + 1]
                i += 2
                for _ in range((pair >> 12) + 3):
                    out.append(out[-1 - (pair & 4095)])
            else:
                out.append(raw[i])
                i += 1
            if len(out) >= size:
                break
    assert len(out) == size and raw[i:] == bytes(-i % 4)
    return bytes(out)


def pack(data, min_distance=1):
    # Nearest longest match; VRAM-safe LZ10 excludes distance one.
    out = bytearray((len(data) << 8 | 16).to_bytes(4, 'little'))
    i = 0
    while i < len(data):
        group = len(out)
        out.append(0)
        for bit in range(7, -1, -1):
            start = max(0, i - 4096)
            length = 2
            while length < 18 and i + length < len(data):
                pos = data.rfind(data[i:i+length+1], start, max(0, i+length+1-min_distance))
                if pos < 0:
                    break
                length += 1
                distance = i - pos
            if length >= 3:
                out[group] |= 1 << bit
                out.extend(((length - 3) << 12 | (distance - 1)).to_bytes(2, 'big'))
                i += length
            else:
                out.append(data[i])
                i += 1
            if i == len(data):
                break
    out.extend(bytes(-len(out) % 4))
    return bytes(out)
