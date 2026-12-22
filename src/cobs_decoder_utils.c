#include "cobs_decoder_utils.h"

#include <string.h>

cobs_decoder_status cobs_decode_m(cobs_decoder_parameters params, cobs_decoder_egest_callback egest, void *context, const uint8_t *input, size_t ilen, cobs_decoder_statistics *stats) {
    COBS_DEC *decoder = cobs_decoder_new(params, egest, context);
    cobs_decoder_ingest(decoder, input, ilen);
    return cobs_decoder_release(decoder, stats);
}

cobs_decoder_status cobs_decode_s(cobs_decoder_parameters params, cobs_decoder_egest_callback egest, void *context, FILE *input, cobs_decoder_statistics *stats) {
    COBS_DEC *decoder = cobs_decoder_new(params, egest, context);
    uint8_t c;
    while (fread(&c, 1, 1, input)) {
        if (cobs_decoder_ingest(decoder, &c, 1) != COBS_DECODER_STATUS_OK)
            break;
    }
    enum cobs_decoder_status ret = cobs_decoder_release(decoder, stats);
    if (ret != COBS_DECODER_STATUS_OK)
        return ret;
    if (!feof(input))
        return COBS_DECODER_STATUS_INGESTION_ERROR;
    return ret;
}

struct m_context {
    uint8_t *output;
    size_t len;
};

size_t decode_m_egest(void *context, const uint8_t *buf, size_t len);
size_t decode_s_egest(void *context, const uint8_t *buf, size_t len);

cobs_decoder_status cobs_decode_m_m(cobs_decoder_parameters params, const uint8_t *input, size_t ilen, uint8_t *output, size_t olen, cobs_decoder_statistics *stats) {
    struct m_context ctx = { .output=output, .len=olen, };
    return cobs_decode_m(params, decode_m_egest, &ctx, input, ilen, stats);
}

cobs_decoder_status cobs_decode_m_s(cobs_decoder_parameters params, const uint8_t *input, size_t ilen, FILE *output, cobs_decoder_statistics *stats) {
    return cobs_decode_m(params, decode_s_egest, output, input, ilen, stats);
}

cobs_decoder_status cobs_decode_s_m(cobs_decoder_parameters params, FILE *input, uint8_t *output, size_t olen, cobs_decoder_statistics *stats) {
    struct m_context ctx = { .output=output, .len=olen, };
    return cobs_decode_s(params, decode_m_egest, &ctx, input, stats);
}

cobs_decoder_status cobs_decode_s_s(cobs_decoder_parameters params, FILE *input, FILE *output, cobs_decoder_statistics *stats) {
    return cobs_decode_s(params, decode_s_egest, output, input, stats);
}

size_t decode_m_egest(void *context, const uint8_t *buf, size_t len) {
    struct m_context *ctx = (struct m_context *) context;
    size_t n_egested = len <= ctx->len ? len : ctx->len;
    memcpy(ctx->output, buf, n_egested);
    ctx->output += n_egested;
    ctx->len -= n_egested;
    return n_egested;
}

size_t decode_s_egest(void *context, const uint8_t *buf, size_t len) {
    FILE *output = (FILE *) context;
    return fwrite(buf, 1, len, output);
}

