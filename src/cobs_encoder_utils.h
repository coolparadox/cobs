#ifndef __COBS_ENCODER_UTILS_H_SEEN__
#define __COBS_ENCODER_UTILS_H_SEEN__

#include "cobs_encoder.h"

#include <stdio.h>

struct cobs_encode_result {
    bool ok;
    size_t n_ingested;
};

typedef struct cobs_encode_result cobs_encode_result;

// memory
cobs_encode_result cobs_encode_m(bool append_delimiter, cobs_encoder_egest_callback egest, void *context, const uint8_t *input, size_t len);

// descriptor
cobs_encode_result cobs_encode_d(bool append_delimiter, cobs_encoder_egest_callback egest, void *context, int input);

// stream
cobs_encode_result cobs_encode_s(bool append_delimiter, cobs_encoder_egest_callback egest, void *context, FILE *input);

#endif //__COBS_ENCODER_UTILS_H_SEEN__
