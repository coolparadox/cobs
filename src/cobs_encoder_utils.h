#ifndef __COBS_ENCODER_UTILS_H_SEEN__
#define __COBS_ENCODER_UTILS_H_SEEN__

#include "cobs_encoder.h"

#include <stdio.h>

/// Result type for the wrappers around COBS_ENC.
struct cobs_encode_i_result {
    bool ok; /// Whether all input was successfully encoded.
    size_t n_ingested; /// Amount of unencoded octets consumed.
};

typedef struct cobs_encode_i_result cobs_encode_i_result;

/**
 * Wrapper around COBS_ENC that consumes the input from a memory buffer.
 * @param params Encoding parameters. If NULL, COBS_ENC_PARAMS_DEFAULT is assumed.
 * @param egest Callback function that receives the encoded data as it gets produced.
 * @param context Arbitrary value to be provided to the egest callback.
 * @param input The data to be encoded.
 * @param ilen Amount of octets to be encoded.
 */
cobs_encode_i_result cobs_encode_m(const cobs_encoder_parameters *params, cobs_encoder_egest_callback egest, void *context, const uint8_t *input, size_t ilen);

/**
 * Wrapper around COBS_ENC that consumes the input from a file descriptor.
 * @param params Encoding parameters. If NULL, COBS_ENC_PARAMS_DEFAULT is assumed.
 * @param egest Callback function that receives the encoded data as it gets produced.
 * @param context Arbitrary value to be provided to the egest callback.
 * @param input An open file descriptor suitable for reading.
 */
cobs_encode_i_result cobs_encode_d(const cobs_encoder_parameters *params, cobs_encoder_egest_callback egest, void *context, int input);

/**
 * Wrapper around COBS_ENC that consumes the input from a stream.
 * @param params Encoding parameters. If NULL, COBS_ENC_PARAMS_DEFAULT is assumed.
 * @param egest Callback function that receives the encoded data as it gets produced.
 * @param context Arbitrary value to be provided to the egest callback.
 * @param input An open stream suitable for reading.
 */
cobs_encode_i_result cobs_encode_s(const cobs_encoder_parameters *params, cobs_encoder_egest_callback egest, void *context, FILE *input);

/// Result type for the wrappers around cobs_encoder_egest.
struct cobs_encode_io_result {
    bool ok; /// Whether all input was successfully encoded.
    size_t n_ingested; /// Amount of unencoded octets consumed.
    size_t n_egested; /// Amount of encoded octets produced.
};

typedef struct cobs_encode_io_result cobs_encode_io_result;

/**
 * Wrapper around cobs_encode_egest that consumes from a memory buffer and produces to a memory buffer.
 * @param params Encoding parameters. If NULL, COBS_ENC_PARAMS_DEFAULT is assumed.
 * @param input The unencoded data.
 * @param ilen Amount of octets to be encoded.
 * @param output Buffer that receives the encoded data.
 * @param olen Size of the output buffer.
 */
cobs_encode_io_result cobs_encode_m_m(const cobs_encoder_parameters *params, const uint8_t *input, size_t ilen, uint8_t *output, size_t olen);

/**
 * Wrapper around cobs_encode_egest that consumes from a memory buffer and produces to a file descriptor.
 * @param params Encoding parameters. If NULL, COBS_ENC_PARAMS_DEFAULT is assumed.
 * @param input The unencoded data.
 * @param ilen Amount of octets to be encoded.
 * @param output An open file descriptor suitable for writing.
 */
cobs_encode_io_result cobs_encode_m_d(const cobs_encoder_parameters *params, const uint8_t *input, size_t ilen, int output);

/**
 * Wrapper around cobs_encode_egest that consumes from a memory buffer and produces to a stream.
 * @param params Encoding parameters. If NULL, COBS_ENC_PARAMS_DEFAULT is assumed.
 * @param input The unencoded data.
 * @param ilen Amount of octets to be encoded.
 * @param output An open stream suitable for writing.
 */
cobs_encode_io_result cobs_encode_m_s(const cobs_encoder_parameters *params, const uint8_t *input, size_t ilen, FILE *output);

/**
 * Wrapper around cobs_encode_egest that consumes from a file descriptor and produces to a memory buffer.
 * @param params Encoding parameters. If NULL, COBS_ENC_PARAMS_DEFAULT is assumed.
 * @param input An open file descriptor suitable for reading.
 * @param output Buffer that receives the encoded data.
 * @param olen Size of the output buffer.
 */
cobs_encode_io_result cobs_encode_d_m(const cobs_encoder_parameters *params, int input, uint8_t *output, size_t olen);

/**
 * Wrapper around cobs_encode_egest that consumes from a file descriptor and produces to a file descriptor.
 * @param params Encoding parameters. If NULL, COBS_ENC_PARAMS_DEFAULT is assumed.
 * @param input An open file descriptor suitable for reading.
 * @param output An open file descriptor suitable for writing.
 */
cobs_encode_io_result cobs_encode_d_d(const cobs_encoder_parameters *params, int input, int output);

/**
 * Wrapper around cobs_encode_egest that consumes from a file descriptor and produces to a stream.
 * @param params Encoding parameters. If NULL, COBS_ENC_PARAMS_DEFAULT is assumed.
 * @param input An open file descriptor suitable for reading.
 * @param output An open stream suitable for writing.
 */
cobs_encode_io_result cobs_encode_d_s(const cobs_encoder_parameters *params, int input, FILE *output);

/**
 * Wrapper around cobs_encode_egest that consumes from a stream and produces to a memory buffer.
 * @param params Encoding parameters. If NULL, COBS_ENC_PARAMS_DEFAULT is assumed.
 * @param input An open stream suitable for reading.
 * @param output Buffer that receives the encoded data.
 * @param olen Size of the output buffer.
 */
cobs_encode_io_result cobs_encode_s_m(const cobs_encoder_parameters *params, FILE *input, uint8_t *output, size_t olen);

/**
 * Wrapper around cobs_encode_egest that consumes from a stream and produces to a file descriptor.
 * @param params Encoding parameters. If NULL, COBS_ENC_PARAMS_DEFAULT is assumed.
 * @param input An open stream suitable for reading.
 * @param output An open file descriptor suitable for writing.
 */
cobs_encode_io_result cobs_encode_s_d(const cobs_encoder_parameters *params, FILE *input, int output);

/**
 * Wrapper around cobs_encode_egest that consumes from a stream and produces to a stream.
 * @param params Encoding parameters. If NULL, COBS_ENC_PARAMS_DEFAULT is assumed.
 * @param input An open stream suitable for reading.
 * @param output An open stream suitable for writing.
 */
cobs_encode_io_result cobs_encode_s_s(const cobs_encoder_parameters *params, FILE *input, FILE *output);

#endif //__COBS_ENCODER_UTILS_H_SEEN__
