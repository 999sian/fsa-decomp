"""Check the published GBA functions without a running decompdecomp instance."""
import argparse
import hashlib
import json
import re
from pathlib import Path
from subprocess import run
from tempfile import TemporaryDirectory

from extract import ARCHIVES, ROOT, fsa, navi
from lz10 import pack, word


def startup(work, base, stage):
    run(['arm-none-eabi-as', '-mcpu=arm7tdmi', '--defsym', f'clientBase={base}',
         '--defsym', f'irqHandlers={word(stage, 0x208)}', ROOT / 'fsa/startup.s',
         '-o', 'boot.o'], cwd=work, check=True)
    for section in ('loader', 'startup'):
        run(['arm-none-eabi-objcopy', '-O', 'binary', '-j', '.' + section,
             'boot.o', section], cwd=work, check=True)
    loader = (work / 'loader').read_bytes()
    start = (work / 'startup').read_bytes()
    raw = (work / 'client_thread.bin').read_bytes()
    if loader != raw[:0x268] or start != stage[:0x20c] or loader + pack(start + stage[0x20c:]) != raw:
        raise ValueError('ARM startup or client LZ10 round trip differs')


def symbols(project):
    manifest = json.loads((project / 'progress.json').read_text())
    found = {name: int(match['address'], 16) for name, match in manifest['matches'].items()}
    for line in (project / 'symbols.s').read_text().splitlines():
        pair = re.match(r'\.(?:thumb_set|set)\s+(\w+),\s*0x([0-9A-Fa-f]+)', line)
        if pair:
            found[pair.group(1)] = int(pair.group(2), 16)
    return manifest, found


def object_symbols(obj):
    found = {}
    for line in run(['arm-none-eabi-nm', '-S', '--defined-only', obj], capture_output=True,
                    text=True, check=True).stdout.splitlines():
        row = line.split()
        if len(row) >= 4:
            try:
                found[row[3]] = (int(row[0], 16), int(row[1], 16))
            except ValueError:
                pass
    return found


def relocations(obj):
    found = []
    text = run(['arm-none-eabi-readelf', '-rW', obj], capture_output=True, text=True, check=True).stdout
    for line in text.splitlines():
        row = re.match(r'^\s*([0-9a-fA-F]+)\s+[0-9a-fA-F]+\s+(R_ARM_\w+)\s+[0-9a-fA-F]+\s+(.*)$', line)
        if row:
            found.append((int(row.group(1), 16), row.group(2), row.group(3).strip()))
    return found


def thumb_bl_dest(code, at, pc):
    h1 = int.from_bytes(code[at:at + 2], 'little')
    h2 = int.from_bytes(code[at + 2:at + 4], 'little')
    if (h1 & 0xF800) != 0xF000 or (h2 & 0xE800) != 0xE800:
        return None
    hi = h1 & 0x7FF
    if hi & 0x400:
        hi -= 0x800
    return (pc + 4 + (hi << 12) + ((h2 & 0x7FF) << 1)) & 0xFFFFFFFF


def arm_b_dest(code, at, pc):
    word32 = int.from_bytes(code[at:at + 4], 'little')
    if (word32 >> 25) & 7 != 5:
        return None
    imm = word32 & 0xFFFFFF
    if imm & 0x800000:
        imm -= 0x1000000
    return (pc + 8 + (imm << 2)) & 0xFFFFFFFF


def compiled_object(project, name, compiler, cache, work):
    source = (project / 'src' / (name + '.c')).read_bytes()
    key = (compiler, hashlib.sha256(source).hexdigest())
    if key in cache:
        return cache[key]
    folder = work / 'objects' / key[1]
    folder.mkdir(parents=True, exist_ok=True)
    src, obj, binary = folder / 'fn.c', folder / 'fn.o', folder / 'fn.bin'
    src.write_bytes(source)
    run(['arm-none-eabi-cpp', '-nostdinc', '-undef', '-include', project / 'include/common.h',
         src, '-o', folder / 'fn.i'], check=True)
    flags = {'agbcc': ['-mthumb-interwork', '-O2'], 'old_agbcc': ['-O2', '-fno-builtin']}[compiler]
    run([compiler, *flags, folder / 'fn.i', '-o', folder / 'fn.s'], check=True)
    run(['arm-none-eabi-as', '-mcpu=arm7tdmi', folder / 'fn.s', '-o', obj], check=True)
    run(['arm-none-eabi-objcopy', '-O', 'binary', '-j', '.text', obj, binary], check=True)
    result = (object_symbols(obj), binary.read_bytes(), relocations(obj))
    cache[key] = result
    return result


def resolve(found, name, obj_syms, region):
    if region and name.partition('_')[0] in ARCHIVES and not name.startswith(region + '_'):
        raise ValueError(f'{region}: cross-region reference to {name}')
    if name in found:
        return found[name]
    if name.startswith('_call_via_r') and region:
        alias = region + '_' + name
        if alias in found:
            return found[alias]
    return None


def locate(clients, variant, address, size):
    segments = clients[variant]
    if isinstance(segments, tuple):
        segments = [segments]
    for base, image in segments:
        offset = address - base
        if 0 <= offset and offset + size <= len(image):
            return offset, image
    raise ValueError(f'address 0x{address:08X} is outside {variant}')


def verify_function(project, name, match, found, target, work, cache, region):
    obj_syms, text, reloc_list = compiled_object(project, name, match.get('compiler', 'agbcc'), cache, work)
    if name not in obj_syms:
        raise ValueError(f'{name}: the object has no function named {name}')
    start, size = obj_syms[name]
    if size != match['size']:
        raise ValueError(f'{name}: compiled size {size} != recorded {match["size"]}')
    code = bytearray(text[start:start + size])
    addr = int(match['address'], 16)
    for offset, kind, symname in reloc_list:
        if not start <= offset < start + size:
            continue
        at = offset - start
        if at + 4 > len(code):
            raise ValueError(f'{name}: relocation at end of function')
        if kind == 'R_ARM_V4BX':
            continue
        base = resolve(found, symname, obj_syms, region)
        if kind == 'R_ARM_THM_CALL':
            dest = thumb_bl_dest(target, at, addr + at)
            if base is None or dest is None or (dest & ~1) != (base & ~1):
                raise ValueError(f'{name}: call to {symname} differs at +0x{at:X}')
            code[at:at + 4] = target[at:at + 4]
        elif kind in ('R_ARM_CALL', 'R_ARM_JUMP24', 'R_ARM_PC24'):
            dest = arm_b_dest(target, at, addr + at)
            if base is None or dest is None or (dest & ~1) != (base & ~1):
                raise ValueError(f'{name}: branch to {symname} differs at +0x{at:X}')
            code[at:at + 4] = target[at:at + 4]
        elif kind == 'R_ARM_ABS32':
            original = int.from_bytes(target[at:at + 4], 'little')
            addend = int.from_bytes(code[at:at + 4], 'little')
            if base is not None:
                expected = (base + addend) & 0xFFFFFFFF
                if expected != original and ((expected | 1) & 0xFFFFFFFF) != original:
                    raise ValueError(f'{name}: data reference to {symname} differs at +0x{at:X}')
            elif symname == '.text' or symname in obj_syms:
                local = (0 if symname == '.text' else obj_syms[symname][0] & ~1) + addend - start
                expected = (addr + local) & 0xFFFFFFFF
                if (expected & ~1) != (original & ~1) and expected != original:
                    raise ValueError(f'{name}: local reference to {symname} differs at +0x{at:X}')
            else:
                raise ValueError(f'{name}: unknown symbol {symname} at +0x{at:X}')
            code[at:at + 4] = target[at:at + 4]
        else:
            raise ValueError(f'{name}: unsupported relocation {kind} to {symname}')
    if bytes(code) != target:
        pos = next(i for i in range(min(len(code), len(target))) if code[i] != target[i]) if code != target else -1
        raise ValueError(f'{name}: modified bytes differ from the original at +0x{pos:X}')
    return bytes(code)


def check(target, disc, work):
    is_navi = target == 'G4SJ01_NT'
    project = ROOT / ('navi-trackers' if is_navi else 'fsa')
    manifest, found = symbols(project)
    matches = manifest['matches']
    if len(matches) != manifest['functions'][0] or set(matches) != {p.stem for p in (project / 'src').glob('*.c')}:
        raise ValueError('Mismatch between C files, match records and progress count')
    if is_navi:
        clients = navi(disc)
    else:
        clients = fsa(target, disc, work)
        startup(work, *clients[target])
    run(['arm-none-eabi-as', '-mcpu=arm7tdmi', project / 'symbols.s', '-o', work / 'symbols.o'], check=True)
    cache, count, occurrences, size = {}, 0, 0, 0
    for name, match in matches.items():
        if not is_navi and not name.startswith(target + '_'):
            continue
        variants = match['variants'] if is_navi else [target]
        if not variants or not name.startswith(variants[0] + '_'):
            raise ValueError(f'{name}: missing or incorrect primary variant')
        offset, image = locate(clients, variants[0], int(match['address'], 16), match['size'])
        original = image[offset:offset + match['size']]
        code = verify_function(project, name, match, found, original, work, cache, target if not is_navi else None)
        for variant in variants:
            offset, image = locate(clients, variant, int(match['address'], 16), len(code))
            if image[offset:offset + len(code)] != code:
                raise ValueError(f'{name}: linked bytes differ in {variant} at {match["address"]}')
            occurrences += 1
        count += 1
        size += len(code)
    if not count:
        raise ValueError(f'No source matches for {target}')
    print(f'{target}: {len(clients)} client(s), {count} C matches, {size} bytes, {occurrences} occurrences verified')


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('target', choices=[*ARCHIVES, 'G4SJ01_NT'])
    parser.add_argument('disc', type=Path, help='Original disc image (uncompressed ISO for G4SJ01_NT)')
    args = parser.parse_args()
    with TemporaryDirectory() as tmp:
        check(args.target, args.disc.resolve(), Path(tmp))
