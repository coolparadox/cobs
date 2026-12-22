#ifndef __COBS_DECODER_UTILS_H_SEEN__
#define __COBS_DECODER_UTILS_H_SEEN__

#include "cobs_decoder.h"

#include <stdio.h>

/**
 * Decode from a memory buffer.
 * @param params Decoding parameters.
 * @param egest Callback function that receives the decoded data as it gets produced.
 * @param context Arbitrary value to be provided to the egest callback.
 * @param input The data to be decoded.
 * @param ilen Amount of octets to be decoded.
 * @param stats Filled with statistics about the decoding operation. Ignored if NULL.
 */
cobs_decoder_status cobs_decode_m(cobs_decoder_parameters params, cobs_decoder_egest_callback egest, void *context, const uint8_t *input, size_t ilen, cobs_decoder_statistics *stats);

/**
 * Decode from a stream.
 * @param params Decoding parameters.
 * @param egest Callback function that receives the decoded data as it gets produced.
 * @param context Arbitrary value to be provided to the egest callback.
 * @param input An open stream suitable for reading.
 * @param stats Filled with statistics about the decoding operation. Ignored if NULL.
 */
cobs_decoder_status cobs_decode_s(cobs_decoder_parameters params, cobs_decoder_egest_callback egest, void *context, FILE *input, cobs_decoder_statistics *stats);

/**
 * Decode from a memory buffer to a memory buffer.
 * @param params Decoding parameters.
 * @param input The unencoded data.
 * @param ilen Amount of octets to be decoded.
 * @param output Buffer that receives the decoded data.
 * @param olen Size of the output buffer.
 * @param stats Filled with statistics about the decoding operation. Ignored if NULL.
 */
cobs_decoder_status cobs_decode_m_m(cobs_decoder_parameters params, const uint8_t *input, size_t ilen, uint8_t *output, size_t olen, cobs_decoder_statistics *stats);

/**
 * Decode from a memory buffer to a stream.
 * @param params Decoding parameters.
 * @param input The unencoded data.
 * @param ilen Amount of octets to be decoded.
 * @param output An open stream suitable for writing.
 * @param stats Filled with statistics about the decoding operation. Ignored if NULL.
 */
cobs_decoder_status cobs_decode_m_s(cobs_decoder_parameters params, const uint8_t *input, size_t ilen, FILE *output, cobs_decoder_statistics *stats);

/**
 * Decode from a stream to a memory buffer.
 * @param params Decoding parameters.
 * @param input An open stream suitable for reading.
 * @param output Buffer that receives the decoded data.
 * @param olen Size of the output buffer.
 * @param stats Filled with statistics about the decoding operation. Ignored if NULL.
 */
cobs_decoder_status cobs_decode_s_m(cobs_decoder_parameters params, FILE *input, uint8_t *output, size_t olen, cobs_decoder_statistics *stats);

/**
 * Decode from a stream to a stream.
 * @param params Decoding parameters.
 * @param input An open stream suitable for reading.
 * @param output An open stream suitable for writing.
 * @param stats Filled with statistics about the decoding operation. Ignored if NULL.
 */
cobs_decoder_status cobs_decode_s_s(cobs_decoder_parameters params, FILE *input, FILE *output, cobs_decoder_statistics *stats);

#endif //__COBS_DECODER_UTILS_H_SEEN__
