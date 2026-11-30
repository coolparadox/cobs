#include <CppUTest/TestHarness.h>
#include "CppUTest/CommandLineTestRunner.h"

extern "C" {
#include "cobs_engine.h"
}

TEST_GROUP(CobsEngine)
{
};

#define BUF_SIZE 0x100

struct encoder_context {
    uint8_t egested[BUF_SIZE];
    size_t len;
    bool overflow;
};

void encoder_egest(void *data, const uint8_t *buf, size_t len) {
    struct encoder_context *ctx = (struct encoder_context *) data;
    while (len--) {
        if (ctx->len != BUF_SIZE) ctx->egested[ctx->len] = *buf++;
        ctx->len += 1;
    }
}

void encode_check(uint8_t *input, size_t ilen, uint8_t *output, size_t olen) {
    struct encoder_context ctx = { .len=0 };
    COBS_ENC *encoder = cobs_encoder_open(true, encoder_egest, &ctx);
    cobs_encoder_ingest(encoder, input, ilen);
    cobs_encoder_close(encoder);
    CHECK_EQUAL(ctx.len, olen);
    MEMCMP_EQUAL(ctx.egested, output, ctx.len);
}

TEST(CobsEngine, Case0)
{
    uint8_t unencoded[] = { 0x11, 0x22, 0x00, 0x33 };
    uint8_t encoded[] = { 0x03, 0x11, 0x22, 0x02, 0x33, 0x00 };
    encode_check(unencoded, sizeof(unencoded), encoded, sizeof(encoded));
}

TEST(CobsEngine, Case1)
{
    uint8_t unencoded[] = { 0x11, 0x22, 0x00, 0x33 };
    uint8_t encoded[] = { 0x03, 0x11, 0x22, 0x02, 0x33, 0x00 };
    encode_check(unencoded, sizeof(unencoded), encoded, sizeof(encoded));
}

int main(int ac, char** av)
{
    return CommandLineTestRunner::RunAllTests(ac, av);
}
