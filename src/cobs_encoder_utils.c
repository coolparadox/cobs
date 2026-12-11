#include "cobs_encoder_utils.h"

#include <unistd.h>

cobs_encode_i_result cobs_encode_m(const cobs_encoder_parameters *params, cobs_encoder_egest_callback egest, void *context, const uint8_t *input, size_t ilen) {
    COBS_ENC *encoder = cobs_encoder_new(params, egest, NULL);
    bool ok = cobs_encoder_ingest(encoder, input, ilen);
    ok = cobs_encoder_release(encoder) && ok;
    return (struct cobs_encode_i_result) { .ok=ok, .n_ingested=ilen, };
}

cobs_encode_i_result cobs_encode_d(const cobs_encoder_parameters *params, cobs_encoder_egest_callback egest, void *context, int input) {
    struct cobs_encode_i_result ret = { .ok=true, .n_ingested=0, };
    COBS_ENC *encoder = cobs_encoder_new(params, egest, NULL);
    uint8_t c;
    ssize_t r;
    while (ret.ok && (r = read(input, &c, 1)) > 0) {
        ret.n_ingested += 1;
        ret.ok = cobs_encoder_ingest(encoder, &c, 1);
    }
    ret.ok = cobs_encoder_release(encoder) && ret.ok && !r;
    return ret;
}

cobs_encode_i_result cobs_encode_s(const cobs_encoder_parameters *params, cobs_encoder_egest_callback egest, void *context, FILE *input) {
    struct cobs_encode_i_result ret = { .ok=true, .n_ingested=0, };
    COBS_ENC *encoder = cobs_encoder_new(params, egest, NULL);
    uint8_t c;
    while (ret.ok && fread(&c, 1, 1, input)) {
        ret.n_ingested += 1;
        ret.ok = cobs_encoder_ingest(encoder, &c, 1);
    }
    ret.ok = cobs_encoder_release(encoder) && ret.ok && feof(input);
    return ret;
}

struct m_context {
    bool ok;
    uint8_t *output;
    size_t len;
    size_t n_egested;
};

struct d_context {
    bool ok;
    int output;
    size_t n_egested;
};

struct s_context {
    bool ok;
    FILE *output;
    size_t n_egested;
};

bool encode_m_egest(void *context, const uint8_t *buf, size_t len);
bool encode_d_egest(void *context, const uint8_t *buf, size_t len);
bool encode_s_egest(void *context, const uint8_t *buf, size_t len);

cobs_encode_io_result cobs_encode_m_m(const cobs_encoder_parameters *params, const uint8_t *input, size_t ilen, uint8_t *output, size_t olen) {
    struct m_context ctx = { .ok=true, .output=output, .len=olen, .n_egested=0, };
    cobs_encode_i_result res = cobs_encode_m(params, encode_m_egest, &ctx, input, ilen);
    return (struct cobs_encode_io_result) {
        .ok = res.ok && ctx.ok,
        .n_ingested = res.n_ingested,
        .n_egested = ctx.n_egested,
    };
}

cobs_encode_io_result cobs_encode_m_d(const cobs_encoder_parameters *params, const uint8_t *input, size_t ilen, int output) {
    struct d_context ctx = { .ok=true, .output=output, .n_egested=0, };
    cobs_encode_i_result res = cobs_encode_m(params, encode_d_egest, &ctx, input, ilen);
    return (struct cobs_encode_io_result) {
        .ok = res.ok && ctx.ok,
        .n_ingested = res.n_ingested,
        .n_egested = ctx.n_egested,
    };
}

cobs_encode_io_result cobs_encode_m_s(const cobs_encoder_parameters *params, const uint8_t *input, size_t ilen, FILE *output) {
    struct s_context ctx = { .ok=true, .output=output, .n_egested=0, };
    cobs_encode_i_result res = cobs_encode_m(params, encode_s_egest, &ctx, input, ilen);
    return (struct cobs_encode_io_result) {
        .ok = res.ok && ctx.ok,
        .n_ingested = res.n_ingested,
        .n_egested = ctx.n_egested,
    };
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

bool encode_m_egest(void *context, const uint8_t *buf, size_t len) {
    struct m_context *ctx = (struct m_context *) context;
    if (!ctx->ok)
        return false;
    while (len--) {
        ctx->n_egested += 1;
        if (!ctx->len) {
            // Output buffer overflow.
            return ctx->ok = false;
        }
        ctx->len -= 1;
        *ctx->output++ = *buf++;
    }
    return true;
}

bool encode_d_egest(void *context, const uint8_t *buf, size_t len) {
    struct d_context *ctx = (struct d_context *) context;
    ssize_t r;
    while (ctx->ok && len && (r = write(ctx->output, buf, len) > 0)) {
        ctx->n_egested += r;
        len -= r;
        buf += r;
    }
    if (len) {
        // Not all output was written.
        ctx->ok = false;
    }
}

bool encode_s_egest(void *context, const uint8_t *buf, size_t len) {
    struct s_context *ctx = (struct s_context *) context;
    if (!ctx->ok)
        return false;
    if (fwrite(buf, 1, len, ctx->output) != len) {
        // Not all output was written.
        return ctx->ok = false;
    }
    ctx->n_egested += len;
    return true;
}

