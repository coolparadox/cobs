#include "cobs_encoder_utils.h"

#include <unistd.h>

cobs_encode_i_result cobs_encode_m(const cobs_encoder_parameters *params, cobs_encoder_egest_callback egest, void *context, const uint8_t *input, size_t ilen) {
    COBS_ENC *encoder = cobs_encoder_new(params, egest, NULL);
    cobs_encoder_ingest(encoder, input, ilen);
    cobs_encoder_release(encoder);
    return (struct cobs_encode_i_result) { .ok=true, .n_ingested=ilen, };
}

cobs_encode_i_result cobs_encode_d(const cobs_encoder_parameters *params, cobs_encoder_egest_callback egest, void *context, int input) {
    struct cobs_encode_i_result ret = { .ok=true, .n_ingested=0, };
    COBS_ENC *encoder = cobs_encoder_new(params, egest, NULL);
    uint8_t c;
    ssize_t r;
    while (r = read(input, &c, 1) > 0) {
        ret.n_ingested += 1;
        cobs_encoder_ingest(encoder, &c, 1);
    }
    ret.ok = r == 0;
    return ret;
}

cobs_encode_i_result cobs_encode_s(const cobs_encoder_parameters *params, cobs_encoder_egest_callback egest, void *context, FILE *input) {
    // FIXME: implement me
    return (struct cobs_encode_i_result) { .ok=false, .n_ingested=0, };
}

cobs_encode_io_result cobs_encode_m_m(const cobs_encoder_parameters *params, const uint8_t *input, size_t ilen, uint8_t *output, size_t olen) {
    // FIXME: implement me
    return (struct cobs_encode_io_result) { .ok=false, .n_ingested=0, .n_egested=0, };
}

cobs_encode_io_result cobs_encode_m_d(const cobs_encoder_parameters *params, const uint8_t *input, size_t ilen, int output) {
    // FIXME: implement me
    return (struct cobs_encode_io_result) { .ok=false, .n_ingested=0, .n_egested=0, };
}

cobs_encode_io_result cobs_encode_m_s(const cobs_encoder_parameters *params, const uint8_t *input, size_t ilen, FILE *output) {
    // FIXME: implement me
    return (struct cobs_encode_io_result) { .ok=false, .n_ingested=0, .n_egested=0, };
}

cobs_encode_io_result cobs_encode_d_m(const cobs_encoder_parameters *params, int input, uint8_t *output, size_t olen) {
    // FIXME: implement me
    return (struct cobs_encode_io_result) { .ok=false, .n_ingested=0, .n_egested=0, };
}

cobs_encode_io_result cobs_encode_d_d(const cobs_encoder_parameters *params, int input, int output) {
    // FIXME: implement me
    return (struct cobs_encode_io_result) { .ok=false, .n_ingested=0, .n_egested=0, };
}

cobs_encode_io_result cobs_encode_d_s(const cobs_encoder_parameters *params, int input, FILE *output) {
    // FIXME: implement me
    return (struct cobs_encode_io_result) { .ok=false, .n_ingested=0, .n_egested=0, };
}

cobs_encode_io_result cobs_encode_s_m(const cobs_encoder_parameters *params, FILE *input, uint8_t *output, size_t olen) {
    // FIXME: implement me
    return (struct cobs_encode_io_result) { .ok=false, .n_ingested=0, .n_egested=0, };
}

cobs_encode_io_result cobs_encode_s_d(const cobs_encoder_parameters *params, FILE *input, int output) {
    // FIXME: implement me
    return (struct cobs_encode_io_result) { .ok=false, .n_ingested=0, .n_egested=0, };
}

cobs_encode_io_result cobs_encode_s_s(const cobs_encoder_parameters *params, FILE *input, FILE *output) {
    // FIXME: implement me
    return (struct cobs_encode_io_result) { .ok=false, .n_ingested=0, .n_egested=0, };
}

