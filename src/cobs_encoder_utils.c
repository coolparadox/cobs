#include "cobs_encoder_utils.h"

cobs_encode_i_result cobs_encode_m(const cobs_encoder_parameters *params, cobs_encoder_egest_callback egest, void *context, const uint8_t *input, size_t ilen) {
    // FIXME: implement me
    return (struct cobs_encode_i_result) { .ok=false, .n_ingested=0};
}

cobs_encode_i_result cobs_encode_d(const cobs_encoder_parameters *params, cobs_encoder_egest_callback egest, void *context, int input) {
    // FIXME: implement me
    return (struct cobs_encode_i_result) { .ok=false, .n_ingested=0};
}

cobs_encode_i_result cobs_encode_s(const cobs_encoder_parameters *params, cobs_encoder_egest_callback egest, void *context, FILE *input) {
    // FIXME: implement me
    return (struct cobs_encode_i_result) { .ok=false, .n_ingested=0};
}

