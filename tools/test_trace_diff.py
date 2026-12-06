#!/usr/bin/env python3
import tempfile
from pathlib import Path
import unittest
from trace_diff import ACTOR, HEADER, compare

class TraceDiffTests(unittest.TestCase):
    def setUp(self):
        self.temp=tempfile.TemporaryDirectory()
        self.addCleanup(self.temp.cleanup)
        self.a=Path(self.temp.name)/'a'; self.b=Path(self.temp.name)/'b'
    def write(self, path, x=1.0, frame=0):
        import struct
        actor=[0x01010000,0x004779b0,x,2.,3.,1,0,0,0,0,0,0,100,0,0,0]
        path.write_bytes(b'CLTRC002'+HEADER.pack(frame,*([0]*21))+struct.pack('<I',1)+ACTOR.pack(*actor))
    def test_first_field_and_va(self):
        self.write(self.a); self.write(self.b,x=2.)
        report=compare(self.a,self.b)
        self.assertIn('frame=0 actor=0x01010000 field=x',report)
        self.assertIn('state_va=0x004779b0',report)
    def test_agreement_and_tolerance(self):
        self.write(self.a); self.write(self.b)
        self.assertIsNone(compare(self.a,self.b))
        self.write(self.b,x=1.01)
        self.assertIsNone(compare(self.a,self.b,0.02))
    def test_truncation_rejected(self):
        self.write(self.a); self.b.write_bytes(self.a.read_bytes()[:-1])
        with self.assertRaisesRegex(ValueError,'truncated'): compare(self.a,self.b)
    def test_nonfinite_rejected(self):
        self.write(self.a,x=float('nan')); self.write(self.b,x=float('nan'))
        self.assertIn('field=x',compare(self.a,self.b))
    def test_empty_rejected(self):
        self.a.write_bytes(b'CLTRC002'); self.b.write_bytes(b'CLTRC002')
        with self.assertRaisesRegex(ValueError,'empty'): compare(self.a,self.b)

if __name__ == '__main__': unittest.main()
