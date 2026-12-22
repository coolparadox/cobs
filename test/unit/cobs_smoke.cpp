#include <CppUTest/TestHarness.h>

extern "C" {
#include "cobs_encoder.h"
#include "cobs_decoder.h"
}

#include <random>

TEST_GROUP(Engine_Smoke)
{
};

struct smoke_decoder_context {
    smoke_decoder_context(): gen(0), len(0) {};
    std::mt19937 gen;
    std::uniform_int_distribution<uint8_t> distrib;
    size_t len;
};

size_t smoke_decoder_egest(void *data, const uint8_t *buf, size_t len) {
    struct smoke_decoder_context *ctx = (struct smoke_decoder_context *) data;
    for (size_t i = 0; i != len; ++i) {
        uint8_t expected = ctx->distrib(ctx->gen);
        CHECK_EQUAL(expected, buf[i]);
        ctx->len += 1;
    }
    return len;
}

struct smoke_encoder_context {
    COBS_DEC *decoder;
    uint8_t delimiter;
    bool found_delimiter;
};

size_t smoke_encoder_egest(void *data, const uint8_t *buf, size_t len) {
    struct smoke_encoder_context *ctx = (struct smoke_encoder_context *) data;
    for (size_t i = 0; i != len; ++i) {
        CHECK_FALSE(ctx->found_delimiter);
        if (buf[i] == ctx->delimiter)
            ctx->found_delimiter = true;
    }
    cobs_decoder_ingest(ctx->decoder, buf, len);
    return len;
}

#define SMOKE_LEN 0x40000

TEST(Engine_Smoke, Pseudo_Random_1)
{
    for (unsigned int delimiter = 0x00; delimiter != 0x100; ++delimiter) {
        cobs_decoder_parameters dec_params = COBS_DEC_PARAMS_DEFAULT;
        dec_params.delimiter = delimiter;
        dec_params.ignore_heading_delimiters = false;
        struct smoke_decoder_context dec_ctx;
        COBS_DEC *decoder = cobs_decoder_new(dec_params, smoke_decoder_egest, &dec_ctx);
        cobs_encoder_parameters enc_params = COBS_ENC_PARAMS_DEFAULT;
        enc_params.delimiter = delimiter;
        enc_params.append_delimiter = true;
        struct smoke_encoder_context enc_ctx = { .decoder=decoder, .delimiter=(uint8_t)delimiter, .found_delimiter=false, };
        COBS_ENC *encoder = cobs_encoder_new(enc_params, smoke_encoder_egest, &enc_ctx);
        std::mt19937 gen(0);
        std::uniform_int_distribution<uint8_t> distrib;
        for (size_t i = 0; i != SMOKE_LEN; ++i) {
            uint8_t v = distrib(gen);
            cobs_encoder_status status = cobs_encoder_ingest(encoder, &v, 1);
            CHECK_EQUAL(COBS_ENCODER_STATUS_OK, status);
        }
        cobs_encoder_status enc_status = cobs_encoder_release(encoder, NULL);
        CHECK_EQUAL(COBS_ENCODER_STATUS_OK, enc_status);
        cobs_decoder_status dec_status = cobs_decoder_release(decoder, NULL);
        CHECK_EQUAL(COBS_DECODER_STATUS_OK, dec_status);
        CHECK_EQUAL(SMOKE_LEN, dec_ctx.len);
    }
}

