/*
 * Copyright 2008-2015 Arsen Chaloyan
 *
 * Licensed under the Apache License, Version 2.0 (the "License");
 * you may not use this file except in compliance with the License.
 * You may obtain a copy of the License at
 *
 *     http://www.apache.org/licenses/LICENSE-2.0
 *
 * Unless required by applicable law or agreed to in writing, software
 * distributed under the License is distributed on an "AS IS" BASIS,
 * WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
 * See the License for the specific language governing permissions and
 * limitations under the License.
 */

#ifndef MPF_RTP_STREAM_H
#define MPF_RTP_STREAM_H

/**
 * @file mpf_rtp_stream.h
 * @brief MPF RTP Stream
 */ 

#include "mpf_stream.h"
#include "mpf_rtp_descriptor.h"

APT_BEGIN_EXTERN_C

/**
 * Create RTP stream.
 * @param termination the back pointer to hold
 * @param config the configuration of RTP factory
 * @param settings the settings to use
 * @param pool the pool to allocate memory from
 */
MPF_DECLARE(mpf_audio_stream_t*) mpf_rtp_stream_create(mpf_termination_t *termination, mpf_rtp_config_t *config, mpf_rtp_settings_t *settings, apr_pool_t *pool);

/**
 * Add/enable RTP stream.
 * @param stream RTP stream to add
 */
MPF_DECLARE(apt_bool_t) mpf_rtp_stream_add(mpf_audio_stream_t *stream);

/**
 * Subtract/disable RTP stream.
 * @param stream RTP stream to subtract
 */
MPF_DECLARE(apt_bool_t) mpf_rtp_stream_remove(mpf_audio_stream_t *stream);

/**
 * Modify RTP stream.
 * @param stream RTP stream to modify
 * @param descriptor the descriptor to modify stream according
 */
MPF_DECLARE(apt_bool_t) mpf_rtp_stream_modify(mpf_audio_stream_t *stream, mpf_rtp_stream_descriptor_t *descriptor);


/** RTP stream statistics, snapshot taken when the receiver/transmitter is closed */
typedef struct mpf_rtp_stream_stat_t mpf_rtp_stream_stat_t;

/** RTP stream statistics */
struct mpf_rtp_stream_stat_t {
	/** Receiver statistics are available */
	apt_bool_t   rx_valid;
	/** Transmitter statistics are available */
	apt_bool_t   tx_valid;

	/** Local RTP address */
	const char  *local_ip;
	/** Local RTP port */
	apr_port_t   local_port;
	/** Remote RTP address */
	const char  *remote_ip;
	/** Remote RTP port */
	apr_port_t   remote_port;

	/** Number of received packets */
	apr_uint32_t received_packets;
	/** Number of received payload octets */
	apr_uint32_t received_octets;
	/** Number of expected packets (based on sequence numbers) */
	apr_uint32_t expected_packets;
	/** Number of lost packets */
	apr_uint32_t lost_packets;
	/** Number of discarded packets (jitter buffer) */
	apr_uint32_t discarded_packets;
	/** Number of ignored packets */
	apr_uint32_t ignored_packets;
	/** Interarrival jitter in RTP timestamp units (RFC 3550 6.4.1) */
	apr_uint32_t jitter;
	/** Jitter buffer playout delay in msec */
	apr_uint32_t playout_delay;

	/** Number of sent packets */
	apr_uint32_t sent_packets;
	/** Number of sent payload octets */
	apr_uint32_t sent_octets;

	/** Remote RTCP receiver report about our stream has been received */
	apt_bool_t   remote_rr_valid;
	/** Cumulative number of packets lost, as reported by remote RTCP RR */
	apr_uint32_t remote_lost_packets;
	/** Interarrival jitter in RTP timestamp units, as reported by remote RTCP RR */
	apr_uint32_t remote_jitter;

	/** Duration of the RTP stream in msec (from first open to last close) */
	apr_uint32_t duration_ms;

	/** Name of the codec used to decode (receive) */
	const char  *rx_codec;
	/** Sampling rate of the codec used to decode (receive) */
	apr_uint16_t rx_sampling_rate;
	/** Name of the codec used to encode (transmit) */
	const char  *tx_codec;
	/** Sampling rate of the codec used to encode (transmit) */
	apr_uint16_t tx_sampling_rate;
};

/**
 * Get RTP stream statistics.
 * @param stream the RTP stream to get statistics of
 * @return the statistics, or NULL if the stream is not an RTP stream
 */
MPF_DECLARE(const mpf_rtp_stream_stat_t*) mpf_rtp_stream_stat_get(const mpf_audio_stream_t *stream);

APT_END_EXTERN_C

#endif /* MPF_RTP_STREAM_H */
