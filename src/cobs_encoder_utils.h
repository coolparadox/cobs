#ifndef __COBS_ENCODER_UTILS_H_SEEN__
#define __COBS_ENCODER_UTILS_H_SEEN__

#include "cobs_encoder.h"

#include <stdio.h>

struct cobs_encode_result {
    bool ok;
    size_t n_ingested;
};

typedef struct cobs_encode_result cobs_encode_result;

cobs_encode_result cobs_encode_from_memory(bool append_zero, cobs_encoder_egest_callback egest, void *context, const uint8_t *input, size_t len);
cobs_encode_result cobs_encode_from_descriptor(bool append_zero, cobs_encoder_egest_callback egest, void *context, int input);
cobs_encode_result cobs_encode_from_stream(bool append_zero, cobs_encoder_egest_callback egest, void *context, FILE *input);

#endif //__COBS_ENCODER_UTILS_H_SEEN__
