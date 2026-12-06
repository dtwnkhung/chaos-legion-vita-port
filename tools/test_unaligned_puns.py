#!/usr/bin/env python3
"""Check byte offsets, DWORD scaling, and comments in the alignment gate."""
import unittest
from check_unaligned_puns import violations


class AlignmentLint(unittest.TestCase):
    def test_byte_offsets(self):
        for offset in ('2', '0x12U', '0x16', '10', '0x0e'):
            with self.subTest(offset=offset):
                self.assertEqual(len(list(violations(
                    f'const uint8_t* buf; reinterpret_cast<const uint32_t*>(buf + {offset});'))), 1)

    def test_scaled_offsets_and_aligned_fields(self):
        self.assertFalse(list(violations('''
            uint32_t* s; reinterpret_cast<int32_t*>(s + 0xa93a);
            uint32_t* cur; reinterpret_cast<int32_t*>(cur + 0x81);
            uint8_t* buf; reinterpret_cast<uint32_t*>(buf + 4);
        ''')))

    def test_ignores_comments_and_strings(self):
        self.assertFalse(list(violations('''uint8_t* p;
            // reinterpret_cast<float*>(p + 1)
            /* reinterpret_cast<float*>(p + 1) */
            "reinterpret_cast<float*>(p + 1)";
        ''')))

    def test_array_and_other_widths(self):
        self.assertEqual(len(list(violations('''uint8_t data[64];
            reinterpret_cast<uint16_t*>(data + 1);
            reinterpret_cast<double*>(data + 4);
            reinterpret_cast<float*>(data + 3);
        '''))), 3)


if __name__ == '__main__':
    unittest.main()
