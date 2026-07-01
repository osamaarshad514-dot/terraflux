#!/usr/bin/env python3
"""Generate valid TFX2/TFX1 seed archives for fuzzing and tests."""

import struct
import os
import sys
import zlib

TFX2 = b"TFX2"
TFX1 = b"TFX1"

def u32(x): return struct.pack("<I", x)
def u64(x): return struct.pack("<Q", x)
def u16(x): return struct.pack("<H", x)
def f32(x): return struct.pack("<f", x)

def crc32(data):
    return zlib.crc32(data) & 0xffffffff

def build_strtab(strings):
    count = len(strings)
    blob = b""
    offsets = []
    for s in strings:
        offsets.append(4 + count * 4 + len(blob))
        blob += s.encode("utf-8") + b"\x00"
    out = u32(count)
    for off in offsets:
        out += u32(off)
    out += blob
    return out

def build_manifest(field_idx=0, op_idx=1, crop_idx=2):
    return u32(0x464D414E) + u32(field_idx) + u32(op_idx) + u32(crop_idx) + f32(42.5) + u32(2024) + u32(0)

def build_channels():
    out = u32(2)
    for cid, nidx, uidx in [(1, 3, 4), (2, 5, 6)]:
        out += u32(cid) + u32(nidx) + u32(uidx) + f32(0.0) + f32(1.0) + u32(10) + u32(0)
    return out

def build_windows(n=4):
    payload = b"".join(f32(1.0 + i * 0.1) for i in range(n * 8))
    out = u32(n) + u32(len(payload))
    off = 0
    for i in range(n):
        wid = 1000 + i
        start = 1700000000 + i * 60
        end = start + 30
        plen = 8
        out += u64(wid) + u64(start) + u64(end) + u32(0x3) + u32(2) + u32(off) + u32(plen) + u32(0) + u32(0)
        off += plen
    out += payload
    return out

def build_track():
    out = u32(1) + u32(0) + u32(2)
    for lat, lon in [(48.1, 11.5), (48.11, 11.51)]:
        out += struct.pack("<ddfQ", lat, lon, 450.0, 1700000000)
    return out

def build_meta():
    out = u32(1) + u32(7) + u32(8) + u32(0)
    return out

def build_footer(xor_crc):
    return u32(xor_crc) + u32(0x464F4F54)

def section_entry(kind, offset, length, crc):
    return u32(kind) + u32(0) + u64(offset) + u64(length) + u32(crc) + u32(0)

def assemble_v2(sections, created=1700000000):
    strtab = build_strtab([
        "north-40", "AgriSense Demo", "wheat",
        "soil_moisture", "%", "yield", "t/ha",
        "operator", "v2.4"
    ])
    fman = build_manifest()
    chan = build_channels()
    wins = build_windows()
    trak = build_track()
    meta = build_meta()

    parts = [
        (1, strtab), (2, fman), (3, chan), (4, wins), (5, trak), (7, meta)
    ]
    if sections is not True and sections:
        parts = [(k, d) for k, d in parts if k in sections]

    body = b""
    dir_entries = []
    xor_crc = 0
    hdr_size = 48
    num_sections = len(parts) + 1
    pos = hdr_size + num_sections * 32

    for kind, data in parts:
        crc = crc32(data)
        xor_crc ^= crc
        dir_entries.append(section_entry(kind, pos, len(data), crc))
        body += data
        pos += len(data)

    foot = build_footer(xor_crc)
    foot_crc = crc32(foot)
    xor_crc ^= foot_crc
    dir_entries.append(section_entry(8, pos, len(foot), foot_crc))
    body += foot

    hdr_body = bytearray(44)
    struct.pack_into("<H", hdr_body, 0, 0x0204)
    struct.pack_into("<H", hdr_body, 2, 0)
    struct.pack_into("<Q", hdr_body, 4, created)
    struct.pack_into("<Q", hdr_body, 12, hdr_size + 32 * len(dir_entries) + len(body))
    struct.pack_into("<I", hdr_body, 20, len(dir_entries))
    hdr_crc = crc32(bytes(hdr_body[:24]))
    struct.pack_into("<I", hdr_body, 24, hdr_crc)
    header = TFX2 + bytes(hdr_body)

    sec_dir = b"".join(dir_entries)
    return header + sec_dir + body

def assemble_v1():
    strtab = build_strtab(["legacy-field", "operator", "corn"])
    fman = build_manifest(0, 1, 2)
    chan = build_channels()
    wins = build_windows(2)

    parts = [(1, strtab), (2, fman), (3, chan), (4, wins)]
    hdr_size = 32
    pos = hdr_size + len(parts) * 32
    body = b""
    entries = []
    for kind, data in parts:
        entries.append(section_entry(kind, pos, len(data), crc32(data)))
        body += data
        pos += len(data)

    hdr = TFX1 + u16(0x0102) + u16(0) + u64(1600000000) + u64(0) + u32(len(entries))
    return hdr + b"".join(entries) + body

def main():
    outdir = sys.argv[1] if len(sys.argv) > 1 else "corpus"
    os.makedirs(outdir, exist_ok=True)
    os.makedirs(os.path.join(outdir, "shared"), exist_ok=True)

    seeds = {
        "shared/minimal_v2.tfx": assemble_v2(True),
        "shared/multi_window_v2.tfx": assemble_v2(True),
        "shared/legacy_v1.tfx": assemble_v1(),
    }
    for name, data in seeds.items():
        path = os.path.join(outdir, name)
        os.makedirs(os.path.dirname(path), exist_ok=True)
        with open(path, "wb") as f:
            f.write(data)
        print("wrote", path, len(data), "bytes")

    for target in ["session", "stream", "serialize", "recover", "legacy"]:
        tdir = os.path.join(outdir, target)
        os.makedirs(tdir, exist_ok=True)
        with open(os.path.join(tdir, "seed.tfx"), "wb") as f:
            f.write(assemble_v2(True))

if __name__ == "__main__":
    main()
