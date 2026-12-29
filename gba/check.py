"""Check the published GBA functions without a running decompdecomp instance."""
import argparse
import json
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


def compile_thumb(work, project, name, match):
    compiler = match.get('compiler', 'agbcc')
    flags = {'agbcc': ['-mthumb-interwork', '-O2'], 'old_agbcc': ['-O2', '-fno-builtin']}[compiler]
    commands = [
        ['arm-none-eabi-cpp', '-nostdinc', '-undef', '-include', project / 'include/common.h',
         project / 'src' / (name + '.c'), '-o', 'fn.i'],
        [compiler, *flags, 'fn.i', '-o', 'fn.s'],
        ['arm-none-eabi-as', '-mcpu=arm7tdmi', 'fn.s', '-o', 'fn.o'],
        ['arm-none-eabi-ld', '-Ttext', match['address'], '-e', name, 'fn.o',
         'symbols.o', '-o', 'fn.elf'],
        ['arm-none-eabi-objcopy', '-O', 'binary', '-j', '.text', 'fn.elf', 'fn.bin'],
    ]
    for command in commands:
        run(command, cwd=work, check=True)
    code = (work / 'fn.bin').read_bytes()
    size = match['size']
    # GAS can word-align the section with a Thumb NOP outside the function.
    if len(code) != size and not (size % 4 == 2 and code[size:] in (b'\xc0\x46', b'\x00\x00')):
        raise ValueError(f'{name}: expected {size} bytes, got {len(code)}')
    return code[:size]


def check(target, disc, work):
    is_navi = target == 'G4SJ01_NT'
    project = ROOT / ('navi-trackers' if is_navi else 'fsa')
    snapshot = json.loads((project / 'progress.json').read_text())
    matches = snapshot['matches']
    if len(matches) != snapshot['functions'][0] or set(matches) != {p.stem for p in (project / 'src').glob('*.c')}:
        raise ValueError('Mismatch between C files, match records and progress count')
    if is_navi:
        clients = navi(disc)
    else:
        clients = fsa(target, disc, work)
        startup(work, *clients[target])
    run(['arm-none-eabi-as', '-mcpu=arm7tdmi', project / 'symbols.s', '-o', 'symbols.o'],
        cwd=work, check=True)
    count = occurrences = size = 0
    for name, match in matches.items():
        if not is_navi and not name.startswith(target + '_'):
            continue
        code = compile_thumb(work, project, name, match)
        variants = match['variants'] if is_navi else [target]
        if not variants or not name.startswith(variants[0] + '_'):
            raise ValueError(f'{name}: missing or incorrect primary variant')
        for variant in variants:
            base, image = clients[variant]
            offset = int(match['address'], 16) - base
            if offset < 0 or image[offset:offset + len(code)] != code:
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
