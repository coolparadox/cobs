#include "cobs_encoder_utils.h"

#include <string.h>

enum cobs_encoder_status cobs_encode_m(const cobs_encoder_parameters *params, cobs_encoder_egest_callback egest, void *context, const uint8_t *input, size_t ilen, cobs_encoder_statistics *stats) {
    COBS_ENC *encoder = cobs_encoder_new(params, egest, context);
    cobs_encoder_ingest(encoder, input, ilen);
    return cobs_encoder_release(encoder, stats);
}

enum cobs_encoder_status cobs_encode_s(const cobs_encoder_parameters *params, cobs_encoder_egest_callback egest, void *context, FILE *input, cobs_encoder_statistics *stats) {
    COBS_ENC *encoder = cobs_encoder_new(params, egest, context);
    uint8_t c;
    while (fread(&c, 1, 1, input)) {
        if (cobs_encoder_ingest(encoder, &c, 1) != COBS_ENCODER_STATUS_OK)
            break;
    }
    enum cobs_encoder_status ret = cobs_encoder_release(encoder, stats);
    if (ret != COBS_ENCODER_STATUS_OK)
        return ret;
    if (!feof(input))
        return COBS_ENCODER_STATUS_INGESTION_ERROR;
    return ret;
}

struct m_context {
    uint8_t *output;
    size_t len;
};

size_t encode_m_egest(void *context, const uint8_t *buf, size_t len);
size_t encode_s_egest(void *context, const uint8_t *buf, size_t len);

enum cobs_encoder_status cobs_encode_m_m(const cobs_encoder_parameters *params, const uint8_t *input, size_t ilen, uint8_t *output, size_t olen, cobs_encoder_statistics *stats) {
    struct m_context ctx = { .output=output, .len=olen, };
    return cobs_encode_m(params, encode_m_egest, &ctx, input, ilen, stats);
}

enum cobs_encoder_status cobs_encode_m_s(const cobs_encoder_parameters *params, const uint8_t *input, size_t ilen, FILE *output, cobs_encoder_statistics *stats) {
    return cobs_encode_m(params, encode_s_egest, output, input, ilen, stats);
}

enum cobs_encoder_status cobs_encode_s_m(const cobs_encoder_parameters *params, FILE *input, uint8_t *output, size_t olen, cobs_encoder_statistics *stats) {
    struct m_context ctx = { .output=output, .len=olen, };
    return cobs_encode_s(params, encode_m_egest, &ctx, input, stats);
}

enum cobs_encoder_status cobs_encode_s_s(const cobs_encoder_parameters *params, FILE *input, FILE *output, cobs_encoder_statistics *stats) {
    return cobs_encode_s(params, encode_s_egest, output, input, stats);
}

size_t encode_m_egest(void *context, const uint8_t *buf, size_t len) {
    struct m_context *ctx = (struct m_context *) context;
    size_t n_egested = len <= ctx->len ? len : ctx->len;
    memcpy(ctx->output, buf, n_egested);
    ctx->output += n_egested;
    ctx->len -= n_egested;
    return n_egested;
}

size_t encode_s_egest(void *context, const uint8_t *buf, size_t len) {
    FILE *output = (FILE *) context;
    return fwrite(buf, 1, len, output);
}

