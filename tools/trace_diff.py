#!/usr/bin/env python3
"""Compare fixed-width combat traces; exit 1 at first differing frame/actor/field."""
import argparse
import math
import struct
from pathlib import Path

HEADER = struct.Struct('<22I') # Input 88 bytes (last four dwords hold eight u16 axes)
ACTOR = struct.Struct('<II3f4B4h3I')
FIELDS = ['identity', 'state_va', 'x', 'y', 'z', 'state', 'previous', 'substate',
          'flags1f', 'timer_1de', 'timer_1e0', 'timer_1e2', 'hp', 'flags198', 'flags19c', 'flags1e10']

def exact(f, n):
    b = f.read(n)
    if len(b) != n: raise ValueError('truncated trace')
    return b

def frames(path):
    with Path(path).open('rb') as f:
        if exact(f,8) != b'CLTRC002': raise ValueError('bad trace magic/version')
        expected = 0
        while True:
            first = f.read(88)
            if not first: return
            if len(first) != 88: raise ValueError('truncated frame header')
            meta = HEADER.unpack(first)
            if meta[0] != expected: raise ValueError('nonsequential frame')
            expected += 1
            count, = struct.unpack('<I',exact(f,4))
            if count > 4096: raise ValueError('excess actor count')
            actors = {}
            for _ in range(count):
                a = ACTOR.unpack(exact(f,ACTOR.size))
                if a[0] in actors: raise ValueError('duplicate actor identity')
                actors[a[0]] = a
            yield meta, actors

def compare(a, b, atol=0):
    sentinel = object()
    from itertools import zip_longest
    count = 0
    for index, pair in enumerate(zip_longest(frames(a),frames(b),fillvalue=sentinel)):
        left,right = pair
        if left is sentinel or right is sentinel: return f'frame={index} field=trace_length (one trace ended)'
        lm,la = left; rm,ra = right
        for field,(x,y) in enumerate(zip(lm,rm)):
            if x != y:
                name = ['frame','rng_seed','rng_a','rng_b','held0','held1','trig0','trig1','repeat0','repeat1','axes01','axes23','axes45','axes67','angles01','angles23','hist1_0','hist1_1','hist2_0','hist2_1','hist3_0','hist3_1'][field]
                return f'frame={index} actor=global field={name} original=0x{x:08x} port=0x{y:08x}'
        for identity in sorted(la.keys() | ra.keys()):
            if identity not in la or identity not in ra:
                return f'frame={index} actor=0x{identity:08x} field=presence original={identity in la} port={identity in ra}'
            x,y=la[identity],ra[identity]
            for i,(v,w) in enumerate(zip(x,y)):
                equal = v == w
                if 2 <= i <= 4:
                    equal = math.isfinite(v) and math.isfinite(w) and abs(v-w) <= atol
                if not equal:
                    return (f'frame={index} actor=0x{identity:08x} field={FIELDS[i]} original={v!r} port={w!r} '
                            f'original_state_va=0x{x[1]:08x} port_state_va=0x{y[1]:08x}')
        count += 1
    if count == 0: raise ValueError('empty trace cannot establish agreement')
    return None

def main():
    ap=argparse.ArgumentParser(description=__doc__)
    ap.add_argument('original'); ap.add_argument('port')
    ap.add_argument('--atol',type=float,default=0,help='absolute XYZ tolerance (default exact)')
    args=ap.parse_args()
    if args.atol < 0 or not math.isfinite(args.atol): ap.error('atol must be finite and nonnegative')
    try: result=compare(args.original,args.port,args.atol)
    except (ValueError,OSError) as e: ap.exit(2,f'trace error: {e}\n')
    if result: ap.exit(1,result+'\n')
    print('traces match')
if __name__ == '__main__': main()
