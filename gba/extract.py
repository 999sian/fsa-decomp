"""Read only the multiboot clients from owner-supplied GameCube discs."""
import json
from hashlib import sha1
from pathlib import Path
from subprocess import run

from lz10 import pack, unpack, word

ROOT = Path(__file__).resolve().parent
ARCHIVES = {'G4SE01': 'GC4Sword_usa', 'G4SJ01': 'GC4Sword', 'G4SP01': 'GC4Sword_pal'}


def fsa(region, disc, work):
    info = json.loads((ROOT / 'fsa/regions.json').read_text())[region]
    archive = f'{disc}:files/{ARCHIVES[region]}/Agb/client_thread.arc'
    client = work / 'client_thread.bin'
    dtk = ROOT.parent / 'build/tools/dtk'
    run([dtk if dtk.is_file() else 'dtk', 'vfs', 'cp', '-q',
         archive + ':agb/client_thread.bin', client], check=True)
    raw = client.read_bytes()
    if sha1(raw).hexdigest() != info['sha1']:
        raise ValueError(f'Wrong {region} client_thread.bin')
    stage = unpack(raw, info['stage2_offset'])
    if sha1(stage).hexdigest() != info['stage2_sha1'] or word(raw, 0x164) != info['stage2_base']:
        raise ValueError(f'Wrong {region} decompressed client or load address')
    (work / 'stage2.bin').write_bytes(stage)
    return {region: (info['stage2_base'], stage)}


def navi(disc):
    # Offsets in the uncompressed Japanese disc image, not file-system paths.
    files = json.loads((ROOT / 'navi-trackers/inputs.json').read_text())['files']
    data = {}
    with disc.open('rb') as image:
        for name, info in files.items():
            image.seek(info['offset'])
            raw = image.read(info['size'])
            if sha1(raw).hexdigest() != info['sha1']:
                raise ValueError(f'{name}: expected the original uncompressed G4SJ01 ISO')
            if raw[0] == 0x10:
                decoded = unpack(raw)
                if pack(decoded, min_distance=2) != raw:
                    raise ValueError(f'{name}: LZ10 round trip failed')
                raw = decoded
            data[name] = raw

    clients = {}
    for i in range(1, 8):
        key = f'L_{i:02}'
        raw = data[f'Navi/{key}/marv_load.bin']
        table, start = (0x190, 0x1a4) if i == 7 else (0x1ac, 0x1cc)
        end = word(raw, table) - 0x02000000
        stop = word(raw, table + 8) - 0x02000000
        stage = unpack(raw[:end], start)
        if pack(stage) != raw[start:end]:
            raise ValueError(f'{key}: loader LZ10 round trip failed')
        if word(raw, start - 8) != 0x02000000 + start or word(raw, table + 4) != 0x0203E000:
            raise ValueError(f'{key}: unexpected loader layout')
        # The variant runs from the loader blob, a compressed client stage and a
        # separately loaded resident stage. Keep the three address ranges.
        clients[key] = [(0x02000000, raw), (word(raw, start - 4), stage), (word(raw, table + 4), raw[end:stop])]
    for i in range(12):
        key = f'C_{i:02}'
        # Code crosses the end of part 1. Parts 2–6 are LZ10 continuations.
        course = b''.join(data[f'Navi/RULE0/{key}/marvbin_{n}.bin'] for n in range(1, 7))
        if len(course) != 0x35000:
            raise ValueError(f'{key}: incomplete course')
        clients[key] = [(0x02000000, course)]
    return clients
