#!/usr/bin/env python3
"""Regression checks for evidence scanner (no game/data installation needed)."""
import struct
import contextlib
import io
from pathlib import Path
import tempfile
from unittest.mock import patch
import check_data_tables as scanner
import unittest
from check_data_tables import arrays, encode, number, consumer_checks

class DataTables(unittest.TestCase):
    def table(self, s): return next(arrays(s))
    def test_hex_suffix_and_float_rounding(self):
        self.assertEqual(number('0x1f'),31)
        self.assertEqual(number('0xffU'),255)
        self.assertEqual(number('0xdeadbeef'),0xdeadbeef)
        self.assertEqual(number('-1.25f'),-1.25)
        t=self.table('const float kUnk005c562c[2]={0.1f,-1.25f};')
        self.assertEqual(encode(t)[0],struct.pack('<ff',0.1,-1.25))
    def test_partial_row_zero_fill(self):
        t=self.table('const uint8_t kRows_005d2fa8[3][2]={{1},{2,3}};')
        self.assertEqual(encode(t),(bytes([1,0,2,3,0,0]),[3,2]))
    def test_inferred_and_string_extents(self):
        t=self.table('const char kText_005d0000[]="ab";')
        self.assertEqual(encode(t),(b'ab\0',[3]))
        t=self.table('const uint16_t kRows_005d0000[][2]={{1,2},{3}};')
        self.assertEqual(encode(t),(struct.pack('<4H',1,2,3,0),[2,2]))
    def test_annotations_do_not_leak(self):
        self.assertEqual(list(arrays('// 0x005d0000\nvoid f(){\nfloat local[2]={1,2};\n}')),[])
        t=self.table('// 0x005d0000: original table\nstatic const uint8_t values[2]={1,2};')
        self.assertEqual(t['va'],0x5d0000)
    def test_unknown_not_evaluated(self):
        with self.assertRaises(ValueError):
            encode(self.table('const uint32_t kUnk005d0000[2]={evil(),0};'))
    def test_dimension_overrun(self):
        s='const uint8_t kUnk005d0000[2]={1,2};\nvoid f(){ for(int i=0;i<3;++i){use(kUnk005d0000[i]);}}'
        t=self.table(s); self.assertEqual(len(consumer_checks(t,s,[2])[0]),1)
    def test_declaration_not_consumer(self):
        s='const uint8_t kUnk005d0000[2]={1,2};\nuse(kUnk005d0000[1]);'
        t=self.table(s); self.assertEqual(consumer_checks(t,s,[2])[0],[])
    def test_pe_virtual_zero_fill(self):
        class VirtualPE:
            sections={'.data':(0x500000,b'\x12\x34',16)}
        self.assertEqual(scanner.image_bytes(VirtualPE(),0x500001,4),b'\x34\0\0\0')
        self.assertEqual(scanner.image_bytes(VirtualPE(),0x500010,1),b'')
    def test_signed_bits(self):
        t=self.table('const int16_t kUnk005d0000[2]={-1,0x8000U};')
        self.assertEqual(encode(t)[0],b'\xff\xff\x00\x80')

    def run_gate(self, source, va, data):
        class FakePE:
            sections = {'.rdata': (va, data, len(data))}
            def at(self, address, size=1):
                off=address-va
                return data[off:off+size] if 0<=off and off+size<=len(data) else b''
        with tempfile.TemporaryDirectory() as folder:
            root=Path(folder); (root/'decomp/src/sound').mkdir(parents=True)
            (root/'decomp/src/sound/fixture.cpp').write_text(source)
            report=root/'report.md'
            with patch.object(scanner,'PE',return_value=FakePE()), patch.object(scanner.subprocess,'check_output',return_value=''), patch.object(scanner.sys,'argv',['scanner','--root',str(root),'--exe','unused','--report',str(report),'--check']), contextlib.redirect_stdout(io.StringIO()):
                code=scanner.main()
            return code,report.read_text()
    def test_short_gate_and_restored_extent(self):
        code,report=self.run_gate('const uint8_t kUnk005d2fa8[32][4]={};',0x5d2fa8,bytes(160))
        self.assertEqual(code,1); self.assertIn('SHORT',report); self.assertIn('INDEX-OOB',report)
        code,_=self.run_gate('const uint8_t kUnk005d2fa8[40][4]={};',0x5d2fa8,bytes(160))
        self.assertEqual(code,0)
    def test_projection_still_checks_bytes(self):
        original=struct.pack('<4I',0,64,80,96)
        code,_=self.run_gate('// 0x005ce9a4\nconst uint8_t kFloorSurfaceSeOff[4]={0,64,80,96};',0x5ce9a4,original)
        self.assertEqual(code,0)
        code,report=self.run_gate('// 0x005ce9a4\nconst uint8_t kFloorSurfaceSeOff[4]={0,65,80,96};',0x5ce9a4,original)
        self.assertEqual(code,1); self.assertIn('MISMATCH',report)
    def test_zero_constant_mismatch_is_not_runtime_init(self):
        code,report=self.run_gate('const uint8_t kUnk005d0000[2]={};',0x5d0000,b'\x01\x02')
        self.assertEqual(code,1); self.assertIn('MISMATCH',report)
    def test_pointer_array_and_trailing_annotation(self):
        t=self.table('const char* const text[2]={nullptr,nullptr}; // 0x005d0000')
        self.assertEqual(t['va'],0x5d0000)
        with self.assertRaises(ValueError): encode(t)
    def test_negative_subscript(self):
        s='const uint8_t kUnk005d0000[2]={1,2};\nuse(kUnk005d0000[-1]);'
        t=self.table(s); self.assertEqual(len(consumer_checks(t,s,[2])[0]),1)

if __name__=='__main__': unittest.main()
