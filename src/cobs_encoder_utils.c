#include "cobs_encoder_utils.h"

cobs_encode_result cobs_encode_from_memory(bool append_zero, cobs_encoder_egest_callback egest, void *context, const uint8_t *input, size_t len) {
    // FIXME: implement me
    return (struct cobs_encode_result) { .ok=false, .n_ingested=0};
}

cobs_encode_result cobs_encode_from_descriptor(bool append_zero, cobs_encoder_egest_callback egest, void *context, int input) {
    // FIXME: implement me
    return (struct cobs_encode_result) { .ok=false, .n_ingested=0};
}

cobs_encode_result cobs_encode_from_stream(bool append_zero, cobs_encoder_egest_callback egest, void *context, FILE *input) {
    // FIXME: implement me
    return (struct cobs_encode_result) { .ok=false, .n_ingested=0};
}

