/*
 * This file is part of FFmpeg.
 *
 * FFmpeg is free software; you can redistribute it and/or
 * modify it under the terms of the GNU Lesser General Public
 * License as published by the Free Software Foundation; either
 * version 2.1 of the License, or (at your option) any later version.
 *
 * FFmpeg is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the GNU
 * Lesser General Public License for more details.
 *
 * You should have received a copy of the GNU Lesser General Public
 * License along with FFmpeg; if not, write to the Free Software
 * Foundation, Inc., 51 Franklin Street, Fifth Floor, Boston, MA 02110-1301 USA
 */

#ifndef AVFORMAT_MPEGTS_SEED_H
#define AVFORMAT_MPEGTS_SEED_H

#include "avformat.h"

typedef struct FFTSRestartSeed {
    const AVFormatContext *primary;
    int stream_index;
    int stride;
    AVPacketRawEpoch epoch;
    unsigned pat_crc;
    unsigned pmt_crc;
    int64_t position;
    int64_t pts;
    int64_t wrap_reference;
    int wrap_behavior;
    int continuity_counter;
} FFTSRestartSeed;

/* The caller must bind both contexts to the same unchanged source and verify the
 * retained packet, its observed span and the first raw transport packet. */
int avpriv_mpegts_capture_seed(const AVFormatContext *s, const AVPacket *anchor,
                              const AVPacketRawSpan *span, int continuity_counter,
                              FFTSRestartSeed *seed);
int avpriv_mpegts_apply_seed(AVFormatContext *s, const FFTSRestartSeed *seed);
/* The caller must verify this position is an aligned transport packet start. */
int avpriv_mpegts_begin_local_epoch(AVFormatContext *s, int64_t position);
int avpriv_mpegts_epoch_live(const AVFormatContext *s);
/* Returns the certified program epoch and table CRCs while the epoch is live. */
int avpriv_mpegts_get_epoch(const AVFormatContext *s, AVPacketRawEpoch *epoch,
                           unsigned *pat_crc, unsigned *pmt_crc);
int avpriv_mpegts_check_dolby_restart_packet(const AVFormatContext *s, const AVPacket *packet,
                                          const AVPacketRawSpan *span);

#endif
