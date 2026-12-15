#ifndef __COBS_ENCODER_UTILS_H_SEEN__
#define __COBS_ENCODER_UTILS_H_SEEN__

#include "cobs_encoder.h"

#include <stdio.h>

/**
 * Wrapper around COBS_ENC that consumes the input from a memory buffer.
 * @param params Encoding parameters. If NULL, COBS_ENC_PARAMS_DEFAULT is assumed.
 * @param egest Callback function that receives the encoded data as it gets produced.
 * @param context Arbitrary value to be provided to the egest callback.
 * @param input The data to be encoded.
 * @param ilen Amount of octets to be encoded.
 * @param stats Filled with statistics about the encoding operation. Ignored if NULL.
 */
cobs_encoder_status cobs_encode_m(const cobs_encoder_parameters *params, cobs_encoder_egest_callback egest, void *context, const uint8_t *input, size_t ilen, cobs_encoder_statistics *stats);

/**
 * Wrapper around COBS_ENC that consumes the input from a stream.
 * @param params Encoding parameters. If NULL, COBS_ENC_PARAMS_DEFAULT is assumed.
 * @param egest Callback function that receives the encoded data as it gets produced.
 * @param context Arbitrary value to be provided to the egest callback.
 * @param input An open stream suitable for reading.
 * @param stats Filled with statistics about the encoding operation. Ignored if NULL.
 */
cobs_encoder_status cobs_encode_s(const cobs_encoder_parameters *params, cobs_encoder_egest_callback egest, void *context, FILE *input, cobs_encoder_statistics *stats);

/**
 * Wrapper around cobs_encode_egest that consumes from a memory buffer and produces to a memory buffer.
 * @param params Encoding parameters. If NULL, COBS_ENC_PARAMS_DEFAULT is assumed.
 * @param input The unencoded data.
 * @param ilen Amount of octets to be encoded.
 * @param output Buffer that receives the encoded data.
 * @param olen Size of the output buffer.
 * @param stats Filled with statistics about the encoding operation. Ignored if NULL.
 */
cobs_encoder_status cobs_encode_m_m(const cobs_encoder_parameters *params, const uint8_t *input, size_t ilen, uint8_t *output, size_t olen, cobs_encoder_statistics *stats);

/**
 * Wrapper around cobs_encode_egest that consumes from a memory buffer and produces to a stream.
 * @param params Encoding parameters. If NULL, COBS_ENC_PARAMS_DEFAULT is assumed.
 * @param input The unencoded data.
 * @param ilen Amount of octets to be encoded.
 * @param output An open stream suitable for writing.
 * @param stats Filled with statistics about the encoding operation. Ignored if NULL.
 */
cobs_encoder_status cobs_encode_m_s(const cobs_encoder_parameters *params, const uint8_t *input, size_t ilen, FILE *output, cobs_encoder_statistics *stats);

/**
 * Wrapper around cobs_encode_egest that consumes from a stream and produces to a memory buffer.
 * @param params Encoding parameters. If NULL, COBS_ENC_PARAMS_DEFAULT is assumed.
 * @param input An open stream suitable for reading.
 * @param output Buffer that receives the encoded data.
 * @param olen Size of the output buffer.
 * @param stats Filled with statistics about the encoding operation. Ignored if NULL.
 */
cobs_encoder_status cobs_encode_s_m(const cobs_encoder_parameters *params, FILE *input, uint8_t *output, size_t olen, cobs_encoder_statistics *stats);

/**
 * Wrapper around cobs_encode_egest that consumes from a stream and produces to a stream.
 * @param params Encoding parameters. If NULL, COBS_ENC_PARAMS_DEFAULT is assumed.
 * @param input An open stream suitable for reading.
 * @param output An open stream suitable for writing.
 * @param stats Filled with statistics about the encoding operation. Ignored if NULL.
 */
cobs_encoder_status cobs_encode_s_s(const cobs_encoder_parameters *params, FILE *input, FILE *output, cobs_encoder_statistics *stats);

#endif //__COBS_ENCODER_UTILS_H_SEEN__
