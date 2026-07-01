# TFX format specification (revision 0x0204)

This document describes the TerraFlux Exchange archive layout used by AgriSense
field loggers. Offsets are little-endian unless noted.

## File layout

```
+-------------------+
| Header (48 bytes) |
+-------------------+
| Section directory |  section_count * 32 bytes
+-------------------+
| Section payloads  |  order arbitrary; offsets in directory
+-------------------+
```

## Header (TFX2)

| Offset | Size | Field |
|--------|------|-------|
| 0 | 4 | Magic `TFX2` |
| 4 | 2 | Format version (`0x0204`) |
| 6 | 2 | Header flags |
| 8 | 8 | Created UTC (microseconds) |
| 16 | 8 | Declared file size |
| 20 | 4 | Section count |
| 24 | 4 | Header CRC32 over bytes 4–23 |
| 28 | 16 | Reserved |

## Section directory entry (32 bytes)

| Offset | Size | Field |
|--------|------|-------|
| 0 | 4 | Section kind |
| 4 | 4 | Flags |
| 8 | 8 | Payload offset |
| 16 | 8 | Payload length |
| 24 | 4 | Section CRC32 |
| 28 | 4 | Reserved |

### Section kinds

| Value | Tag | Description |
|-------|-----|-------------|
| 1 | STRT | String table |
| 2 | FMAN | Field manifest |
| 3 | CHAN | Channel definitions |
| 4 | WINS | Sample windows |
| 5 | TRAK | Track geometry |
| 6 | PRSC | Prescription zones |
| 7 | META | Metadata blocks |
| 8 | FOOT | Footer checksum |

## STRT — string table

```
u32 count
u32 offsets[count]   # offsets relative to section start
u8  string_data[]
```

## FMAN — field manifest

```
u32 magic 'FMAN'
u32 field_id_stridx
u32 operator_stridx
u32 crop_stridx
f32 area_hectares
u32 season_year
u32 flags
```

## CHAN — channel definition

```
u32 count
repeat count times:
  u32 id
  u32 name_stridx
  u32 unit_stridx
  f32 cal_offset
  f32 cal_scale
  u32 sample_rate_hz
  u32 flags
```

## WINS — windows

```
u32 window_count
u32 payload_blob_size
repeat window_count times:
  u64 window_id
  u64 start_utc
  u64 end_utc
  u32 channel_mask
  u32 sample_count
  u32 payload_offset   # into following blob
  u32 payload_length
  u32 track_ref        # TRAK segment index
  u32 meta_ref         # META block index
u8 payload_blob[payload_blob_size]
```

## TRAK — track segment

```
u32 segment_count
repeat segment_count times:
  u32 segment_id
  u32 point_count
  repeat point_count times:
    f64 latitude
    f64 longitude
    f32 elevation_m
    u64 timestamp_utc
```

## FOOT — footer

```
u32 xor_crc   # XOR of all non-footer section CRC fields
u32 magic 'FOOT'
```

## TFX1 legacy differences

- Magic `TFX1`, 32-byte header without header CRC.
- Footer section typically absent.
- Section directory immediately follows header; offsets must not overlap directory.

## Integrity

- Header CRC covers bytes 4–23 inclusive.
- Each section carries an independent CRC32 of its payload bytes.
- Footer XOR aggregates section CRC values for a cheap whole-file check.
