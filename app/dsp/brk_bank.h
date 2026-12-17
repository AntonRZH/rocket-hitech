/* SPDX-License-Identifier: MPL-2.0 */
/* CHOPPAH's break bank v1 (PRD 8.3): how tools/prep_breaks.py lays breaks out in flash. Little-endian.
 *
 *   bank header (16 B) | slot table (nslots x 168 B) | IMA ADPCM data (each slot's, 4-byte aligned)
 *
 * The CRC-32 (IEEE, as zlib's) covers everything after the header. An upload writes the data and the slot table
 * first and the header last, so a cut upload leaves either the old bank or no valid header (PRD A-62). */
#pragma once
#include <stdint.h>

#define BANK_MAGIC 0x31424843u           /* "CHB1" */
#define BANK_VERSION 1u
#define BANK_SLOTS 16u
#define BANK_SLICES 32u
/* (17 Dec 2026) a slot's rsv bit 1: its IMA ADPCM nibbles Huffman-coded with the code of the bank it is in (the bank
 * built into the image alone: tools/prep_breaks.py --header, bank_data.h CH_BANK_HUF; adpcm.h adpcm_read), data_len
 * the coded bytes and one more. Any other bank's slots are read plain, whatever this bit says */
#define BANK_HUF 2u

typedef struct {
    uint32_t magic;
    uint16_t version;
    uint16_t nslots;
    uint32_t data_size;                  /* bytes after the header */
    uint32_t crc32;
} bank_header_t;                         /* 16 bytes */

typedef struct {
    char name[12];                       /* NUL-padded, upper case */
    uint32_t bpm_x100;
    uint32_t rate;                       /* Hz */
    uint32_t len;                        /* samples */
    uint32_t data_off;                   /* from the bank's start */
    uint32_t data_len;                   /* bytes of ADPCM: (len + 1) / 2 (Huffman-coded: fewer, BANK_HUF) */
    uint8_t bars;
    uint8_t nslices;
    uint16_t rsv;                        /* bit 0 16-bit PCM (the VST's bank), bit 1 BANK_HUF */
    uint32_t slice[BANK_SLICES + 1];     /* sample offsets, slice[nslices] = len */
} bank_slot_t;                           /* 168 bytes */

_Static_assert(sizeof(bank_header_t) == 16, "bank header");
_Static_assert(sizeof(bank_slot_t) == 168, "bank slot");
