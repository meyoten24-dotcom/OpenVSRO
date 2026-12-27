"""Compares the structures that go over the network or into a file with those of the Windows build:

    python3 Platform/Linux/check_layouts.py [program ...]

tests/expected/PacketLayouts.txt has the offset, size and kind of every field of them, as
tools/check_layouts.py wrote it. The types of the Linux programs (build/linux/bin/*) come from their
debug information, read with gdb. A structure no program has belongs to the client or a tool.

Exit code 1 with a list when something differs.
"""
import glob
import os
import subprocess
import sys

try:
    import gdb
except ImportError:
    gdb = None

EXPECTED = 'tests/expected/PacketLayouts.txt'


def expected():
    found, name = {}, None
    for line in open(EXPECTED, encoding='ascii').read().splitlines():
        if line.startswith('not in'):
            continue
        if line.startswith(' '):
            found[name].append(line.strip())
        else:
            name = line.rpartition(', ')[0]
            found[name] = [line.rpartition(', ')[2]]
    return found


def leaves(t, base=0):
    """[(offset, kind, size)] of a type."""
    t = t.strip_typedefs()
    code, size = t.code, t.sizeof
    if code == gdb.TYPE_CODE_ARRAY:
        element = t.target().strip_typedefs()
        one = leaves(element)
        count = size // element.sizeof if element.sizeof else 0
        if len(one) == 1:
            return [(base, '%s[%d]' % (one[0][1], count), one[0][2])]
        return [(base + n * element.sizeof + o, k, s) for n in range(count) for o, k, s in one]
    if code in (gdb.TYPE_CODE_STRUCT, gdb.TYPE_CODE_UNION):
        out = []
        for f in t.fields():
            if not hasattr(f, 'bitpos'):        # static
                continue
            if f.name and f.name.startswith('_vptr'):
                out.append((base + f.bitpos // 8, 'vtable pointer', 0))
            elif f.bitsize:
                # The unit of the declared type the field lies in.
                unit = f.type.strip_typedefs().sizeof
                at = f.bitpos // 8 // unit * unit
                out.append((base + at, 'bits%d:%d' % (f.bitpos - at * 8, f.bitsize), unit))
            else:
                out += leaves(f.type, base + f.bitpos // 8)
        return out
    if code in (gdb.TYPE_CODE_PTR, gdb.TYPE_CODE_REF, gdb.TYPE_CODE_MEMBERPTR, gdb.TYPE_CODE_METHODPTR):
        return [(base, 'pointer', size)]
    if code == gdb.TYPE_CODE_FLT:
        return [(base, 'f', size)]
    if code == gdb.TYPE_CODE_BOOL:
        return [(base, 'b', size)]
    # Whether an enumeration or a wide character has a sign makes no difference to the bytes.
    return [(base, 'i' if t.is_signed else 'u', size)]


def inside():
    """In gdb: prints the layout of each structure the program has."""
    for name in expected():
        try:
            t = gdb.lookup_type(name)
        except gdb.error:
            continue
        print('LAYOUT %s|%d bytes|%s' % (name, t.strip_typedefs().sizeof,
                                         '|'.join('%d %s %d' % f for f in sorted(leaves(t)))))


def main():
    programs = sys.argv[1:] or sorted(glob.glob('build/linux/bin/*'))
    want, seen, errors = expected(), set(), []
    runs = [(p, subprocess.Popen(['gdb', '-batch', '-nx', '-x', os.path.abspath(__file__), p], text=True,
                                 stdout=subprocess.PIPE, stderr=subprocess.PIPE)) for p in programs]
    for program, run in runs:
        out, err = run.communicate()
        found = [line[7:].split('|') for line in out.splitlines() if line.startswith('LAYOUT ')]
        if not found:
            errors.append('%s: nothing found %s' % (program, err.strip()[-300:]))
        for name, *layout in found:
            seen.add(name)
            layout = [x for x in layout if x]
            if layout != want[name]:
                errors.append('%s (%s): not there: %s; new: %s' % (
                    name, os.path.basename(program), [x for x in want[name] if x not in layout][:6],
                    [x for x in layout if x not in want[name]][:6]))
    print('\n'.join(errors))
    print('%d of %d structures compared, %d differences' % (len(seen), len(want), len(errors)))
    return 1 if errors or not seen else 0


if gdb:
    inside()
elif __name__ == '__main__':
    sys.exit(main())
