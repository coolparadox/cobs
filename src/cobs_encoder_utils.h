#ifndef __COBS_ENCODER_UTILS_H_SEEN__
#define __COBS_ENCODER_UTILS_H_SEEN__

#include "cobs_encoder.h"

#include <stdio.h>

struct cobs_encode_i_result {
    bool ok;
    size_t n_ingested;
};

typedef struct cobs_encode_i_result cobs_encode_i_result;

// Encode from memory
cobs_encode_i_result cobs_encode_m(const cobs_encoder_parameters *params, cobs_encoder_egest_callback egest, void *context, const uint8_t *input, size_t ilen);

// Encode from file descriptor
cobs_encode_i_result cobs_encode_d(const cobs_encoder_parameters *params, cobs_encoder_egest_callback egest, void *context, int input);

// Encode from stream
cobs_encode_i_result cobs_encode_s(const cobs_encoder_parameters *params, cobs_encoder_egest_callback egest, void *context, FILE *input);

struct cobs_encode_io_result {
    bool ok;
    size_t n_ingested;
    size_t n_egested;
};

typedef struct cobs_encode_io_result cobs_encode_io_result;

cobs_encode_io_result cobs_encode_m_m(const cobs_encoder_parameters *params, const uint8_t *input, size_t ilen, uint8_t *output, size_t olen);
cobs_encode_io_result cobs_encode_m_d(const cobs_encoder_parameters *params, const uint8_t *input, size_t ilen, int output);
cobs_encode_io_result cobs_encode_m_s(const cobs_encoder_parameters *params, const uint8_t *input, size_t ilen, FILE *output);

cobs_encode_io_result cobs_encode_d_m(const cobs_encoder_parameters *params, int input, uint8_t *output, size_t olen);
cobs_encode_io_result cobs_encode_d_d(const cobs_encoder_parameters *params, int input, int output);
cobs_encode_io_result cobs_encode_d_s(const cobs_encoder_parameters *params, int input, FILE *output);

cobs_encode_io_result cobs_encode_s_m(const cobs_encoder_parameters *params, FILE *input, uint8_t *output, size_t olen);
cobs_encode_io_result cobs_encode_s_d(const cobs_encoder_parameters *params, FILE *input, int output);
cobs_encode_io_result cobs_encode_s_s(const cobs_encoder_parameters *params, FILE *input, FILE *output);

#endif //__COBS_ENCODER_UTILS_H_SEEN__
