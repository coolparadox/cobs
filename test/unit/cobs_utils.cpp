extern "C" {
#include "cobs_decoder_utils.h"
#include "cobs_encoder_utils.h"
}

#include <CppUTest/TestHarness.h>
#include <unistd.h>

uint8_t unencoded[] = {
    'T', 'H', 'E', ' ', 'Q', 'U', 'I', 'C', 'K', ' ', 'B', 'R', 'O', 'W', 'N', ' ', 'F', 'O', 'X',
    ' ', 'J', 'U', 'M', 'P', 'S', ' ', 'O', 'V', 'E', 'R', ' ', 'T', 'H', 'E', ' ',
    'L', 'A', 'Z', 'Y', ' ', 'D', 'O', 'G',
};
uint8_t encoded[] = { 4,
    'T', 'H', 'E',   6, 'Q', 'U', 'I', 'C', 'K',   6, 'B', 'R', 'O', 'W', 'N',   4, 'F', 'O', 'X',
      6, 'J', 'U', 'M', 'P', 'S',   5, 'O', 'V', 'E', 'R',   4, 'T', 'H', 'E',   5,
    'L', 'A', 'Z', 'Y',   4, 'D', 'O', 'G', ' ',
};

TEST_GROUP(Encoder_Utils)
{
};

TEST(Encoder_Utils, Encoder_Encodes_From_Memory_To_Memory)
{
    uint8_t buf[sizeof(encoded)];
    cobs_encoder_parameters params = COBS_ENC_PARAMS_DEFAULT;
    params.delimiter = ' ';
    cobs_encoder_statistics stats;
    cobs_encoder_status status = cobs_encode_m_m(params, unencoded, sizeof(unencoded), buf, sizeof(buf), &stats);
    CHECK_EQUAL(COBS_ENCODER_STATUS_OK, status);
    CHECK_EQUAL(sizeof(unencoded), stats.ingestion.n_octets);
    CHECK_EQUAL(sizeof(encoded), stats.egestion.n_octets);
    MEMCMP_EQUAL(encoded, buf, sizeof(encoded));
}

TEST(Encoder_Utils, Encoder_Detects_Output_Buffer_Overflow)
{
    uint8_t buf[sizeof(encoded)/2];
    cobs_encoder_parameters params = COBS_ENC_PARAMS_DEFAULT;
    params.delimiter = ' ';
    cobs_encoder_statistics stats;
    cobs_encoder_status status = cobs_encode_m_m(params, unencoded, sizeof(unencoded), buf, sizeof(buf), &stats);
    CHECK_EQUAL(COBS_ENCODER_STATUS_EGESTION_ERROR, status);
    CHECK_EQUAL(sizeof(buf), stats.egestion.n_octets);
    MEMCMP_EQUAL(encoded, buf, sizeof(buf));
}

TEST(Encoder_Utils, Encoder_Encodes_From_Memory_To_Stream)
{
    int ret;
    int output[2]; ret = pipe(output); CHECK_EQUAL(0, ret);
    int feedback[2]; ret = pipe(feedback); CHECK_EQUAL(0, ret);
    pid_t pid = fork(); if (pid == 0) {
        bool ok = true;
        if (close(output[1]) || close(feedback[0]))
            goto Encoder_Encodes_From_Memory_To_Stream_Fork_Fail;
        uint8_t c;
        for (size_t i = 0; i != sizeof(encoded); ++i) {
            ssize_t n = read(output[0], &c, 1);
            if (n != 1 || c != encoded[i])
                goto Encoder_Encodes_From_Memory_To_Stream_Fork_Fail;
        }
        if (read(output[0], &c, 1) != 0)
            goto Encoder_Encodes_From_Memory_To_Stream_Fork_Fail;
        goto Encoder_Encodes_From_Memory_To_Stream_Fork_Success;
Encoder_Encodes_From_Memory_To_Stream_Fork_Fail:
        ok = false;
Encoder_Encodes_From_Memory_To_Stream_Fork_Success:
        ssize_t n = write(feedback[1], &ok, sizeof(bool));
        close(feedback[1]);
        _exit(0);
    }
    CHECK(pid > 0);
    ret = close(output[0]); CHECK_EQUAL(0, ret);
    ret = close(feedback[1]); CHECK_EQUAL(0, ret);
    FILE *fout = fdopen(output[1], "w"); CHECK(fout);
    cobs_encoder_parameters params = COBS_ENC_PARAMS_DEFAULT;
    params.delimiter = ' ';
    cobs_encoder_statistics stats;
    cobs_encoder_status status = cobs_encode_m_s(params, unencoded, sizeof(unencoded), fout, &stats);
    ret = fclose(fout); CHECK_EQUAL(0, ret);
    CHECK_EQUAL(COBS_ENCODER_STATUS_OK, status);
    CHECK_EQUAL(sizeof(unencoded), stats.ingestion.n_octets);
    CHECK_EQUAL(sizeof(encoded), stats.egestion.n_octets);
    bool ok; ssize_t n = read(feedback[0], &ok, sizeof(bool)); CHECK_EQUAL(sizeof(bool), n);
    CHECK(ok);
}

TEST(Encoder_Utils, Encoder_Encodes_From_Stream_To_Memory)
{
    int ret;
    int input[2]; ret = pipe(input); CHECK_EQUAL(0, ret);
    pid_t pid = fork(); if (pid == 0) {
        close(input[0]);
        size_t len = sizeof(unencoded);
        while (len) {
            ssize_t n = write(input[1], &unencoded[sizeof(unencoded) - len], len);
            if (n < 1) _exit(1);
            len -= n;
        }
        close(input[1]);
        _exit(0);
    }
    CHECK(pid > 0);
    ret = close(input[1]); CHECK_EQUAL(0, ret);
    FILE *fin = fdopen(input[0], "r"); CHECK(fin);
    uint8_t buf[sizeof(encoded)];
    cobs_encoder_parameters params = COBS_ENC_PARAMS_DEFAULT;
    params.delimiter = ' ';
    cobs_encoder_statistics stats;
    cobs_encoder_status status = cobs_encode_s_m(params, fin, buf, sizeof(buf), &stats);
    CHECK_EQUAL(COBS_ENCODER_STATUS_OK, status);
    CHECK_EQUAL(sizeof(unencoded), stats.ingestion.n_octets);
    CHECK_EQUAL(sizeof(encoded), stats.egestion.n_octets);
    MEMCMP_EQUAL(encoded, buf, sizeof(encoded));
}

TEST(Encoder_Utils, Encoder_Encodes_From_Stream_To_Stream)
{
    int ret;
    int input[2]; ret = pipe(input); CHECK_EQUAL(0, ret);
    pid_t pid = fork(); if (pid == 0) {
        close(input[0]);
        size_t len = sizeof(unencoded);
        while (len) {
            ssize_t n = write(input[1], &unencoded[sizeof(unencoded) - len], len);
            if (n < 1) _exit(1);
            len -= n;
        }
        close(input[1]);
        _exit(0);
    }
    CHECK(pid > 0);
    ret = close(input[1]); CHECK_EQUAL(0, ret);
    FILE *fin = fdopen(input[0], "r"); CHECK(fin);
    int output[2]; ret = pipe(output); CHECK_EQUAL(0, ret);
    int feedback[2]; ret = pipe(feedback); CHECK_EQUAL(0, ret);
    pid = fork(); if (pid == 0) {
        bool ok = true;
        if (close(output[1]) || close(feedback[0]))
            goto Encoder_Encodes_From_Stream_To_Stream_Fork_Fail;
        uint8_t c;
        for (size_t i = 0; i != sizeof(encoded); ++i) {
            ssize_t n = read(output[0], &c, 1);
            if (n != 1 || c != encoded[i])
                goto Encoder_Encodes_From_Stream_To_Stream_Fork_Fail;
        }
        if (read(output[0], &c, 1) != 0)
            goto Encoder_Encodes_From_Stream_To_Stream_Fork_Fail;
        goto Encoder_Encodes_From_Stream_To_Stream_Fork_Success;
Encoder_Encodes_From_Stream_To_Stream_Fork_Fail:
        ok = false;
Encoder_Encodes_From_Stream_To_Stream_Fork_Success:
        ssize_t n = write(feedback[1], &ok, sizeof(bool));
        close(feedback[1]);
        _exit(0);
    }
    ret = close(output[0]); CHECK_EQUAL(0, ret);
    ret = close(feedback[1]); CHECK_EQUAL(0, ret);
    FILE *fout = fdopen(output[1], "w"); CHECK(fout);
    cobs_encoder_parameters params = COBS_ENC_PARAMS_DEFAULT;
    params.delimiter = ' ';
    cobs_encoder_statistics stats;
    cobs_encoder_status status = cobs_encode_s_s(params, fin, fout, &stats);
    ret = fclose(fout); CHECK_EQUAL(0, ret);
    CHECK_EQUAL(COBS_ENCODER_STATUS_OK, status);
    CHECK_EQUAL(sizeof(unencoded), stats.ingestion.n_octets);
    CHECK_EQUAL(sizeof(encoded), stats.egestion.n_octets);
    bool ok; ssize_t n = read(feedback[0], &ok, sizeof(bool)); CHECK_EQUAL(sizeof(bool), n);
    CHECK(ok);
}

TEST_GROUP(Decoder_Utils)
{
};

TEST(Decoder_Utils, Decoder_Decodes_From_Memory_To_Memory)
{
    uint8_t buf[sizeof(unencoded)];
    cobs_decoder_parameters params = COBS_DEC_PARAMS_DEFAULT;
    params.delimiter = ' ';
    cobs_decoder_statistics stats;
    cobs_decoder_status status = cobs_decode_m_m(params, encoded, sizeof(encoded), buf, sizeof(buf), &stats);
    CHECK_EQUAL(COBS_DECODER_STATUS_OK, status);
    CHECK_EQUAL(sizeof(encoded), stats.ingestion.n_octets);
    CHECK_EQUAL(sizeof(unencoded), stats.egestion.n_octets);
    MEMCMP_EQUAL(unencoded, buf, sizeof(unencoded));
}

TEST(Decoder_Utils, Decoder_Detects_Output_Buffer_Overflow)
{
    uint8_t buf[sizeof(unencoded)/2];
    cobs_decoder_parameters params = COBS_DEC_PARAMS_DEFAULT;
    params.delimiter = ' ';
    cobs_decoder_statistics stats;
    cobs_decoder_status status = cobs_decode_m_m(params, encoded, sizeof(encoded), buf, sizeof(buf), &stats);
    CHECK_EQUAL(COBS_DECODER_STATUS_EGESTION_ERROR, status);
    CHECK_EQUAL(sizeof(buf), stats.egestion.n_octets);
    MEMCMP_EQUAL(unencoded, buf, sizeof(buf));
}

TEST(Decoder_Utils, Decoder_Decodes_From_Memory_To_Stream)
{
    int ret;
    int output[2]; ret = pipe(output); CHECK_EQUAL(0, ret);
    int feedback[2]; ret = pipe(feedback); CHECK_EQUAL(0, ret);
    pid_t pid = fork(); if (pid == 0) {
        bool ok = true;
        if (close(output[1]) || close(feedback[0]))
            goto Decoder_Decodes_From_Memory_To_Stream_Fork_Fail;
        uint8_t c;
        for (size_t i = 0; i != sizeof(unencoded); ++i) {
            ssize_t n = read(output[0], &c, 1);
            if (n != 1 || c != unencoded[i])
                goto Decoder_Decodes_From_Memory_To_Stream_Fork_Fail;
        }
        if (read(output[0], &c, 1) != 0)
            goto Decoder_Decodes_From_Memory_To_Stream_Fork_Fail;
        goto Decoder_Decodes_From_Memory_To_Stream_Fork_Success;
Decoder_Decodes_From_Memory_To_Stream_Fork_Fail:
        ok = false;
Decoder_Decodes_From_Memory_To_Stream_Fork_Success:
        ssize_t n = write(feedback[1], &ok, sizeof(bool));
        close(feedback[1]);
        _exit(0);
    }
    CHECK(pid > 0);
    ret = close(output[0]); CHECK_EQUAL(0, ret);
    ret = close(feedback[1]); CHECK_EQUAL(0, ret);
    FILE *fout = fdopen(output[1], "w"); CHECK(fout);
    cobs_decoder_parameters params = COBS_DEC_PARAMS_DEFAULT;
    params.delimiter = ' ';
    cobs_decoder_statistics stats;
    cobs_decoder_status status = cobs_decode_m_s(params, encoded, sizeof(encoded), fout, &stats);
    ret = fclose(fout); CHECK_EQUAL(0, ret);
    CHECK_EQUAL(COBS_DECODER_STATUS_OK, status);
    CHECK_EQUAL(sizeof(encoded), stats.ingestion.n_octets);
    CHECK_EQUAL(sizeof(unencoded), stats.egestion.n_octets);
    bool ok; ssize_t n = read(feedback[0], &ok, sizeof(bool)); CHECK_EQUAL(sizeof(bool), n);
    CHECK(ok);
}

TEST(Decoder_Utils, Decoder_Decodes_From_Stream_To_Memory)
{
    int ret;
    int input[2]; ret = pipe(input); CHECK_EQUAL(0, ret);
    pid_t pid = fork(); if (pid == 0) {
        close(input[0]);
        size_t len = sizeof(encoded);
        while (len) {
            ssize_t n = write(input[1], &encoded[sizeof(encoded) - len], len);
            if (n < 1) _exit(1);
            len -= n;
        }
        close(input[1]);
        _exit(0);
    }
    CHECK(pid > 0);
    ret = close(input[1]); CHECK_EQUAL(0, ret);
    FILE *fin = fdopen(input[0], "r"); CHECK(fin);
    uint8_t buf[sizeof(unencoded)];
    cobs_decoder_parameters params = COBS_DEC_PARAMS_DEFAULT;
    params.delimiter = ' ';
    cobs_decoder_statistics stats;
    cobs_decoder_status status = cobs_decode_s_m(params, fin, buf, sizeof(buf), &stats);
    CHECK_EQUAL(COBS_DECODER_STATUS_OK, status);
    CHECK_EQUAL(sizeof(encoded), stats.ingestion.n_octets);
    CHECK_EQUAL(sizeof(unencoded), stats.egestion.n_octets);
    MEMCMP_EQUAL(unencoded, buf, sizeof(unencoded));
}

TEST(Decoder_Utils, Decoder_Decodes_From_Stream_To_Stream)
{
    int ret;
    int input[2]; ret = pipe(input); CHECK_EQUAL(0, ret);
    pid_t pid = fork(); if (pid == 0) {
        close(input[0]);
        size_t len = sizeof(encoded);
        while (len) {
            ssize_t n = write(input[1], &encoded[sizeof(encoded) - len], len);
            if (n < 1) _exit(1);
            len -= n;
        }
        close(input[1]);
        _exit(0);
    }
    CHECK(pid > 0);
    ret = close(input[1]); CHECK_EQUAL(0, ret);
    FILE *fin = fdopen(input[0], "r"); CHECK(fin);
    int output[2]; ret = pipe(output); CHECK_EQUAL(0, ret);
    int feedback[2]; ret = pipe(feedback); CHECK_EQUAL(0, ret);
    pid = fork(); if (pid == 0) {
        bool ok = true;
        if (close(output[1]) || close(feedback[0]))
            goto Decoder_Decodes_From_Stream_To_Stream_Fork_Fail;
        uint8_t c;
        for (size_t i = 0; i != sizeof(unencoded); ++i) {
            ssize_t n = read(output[0], &c, 1);
            if (n != 1 || c != unencoded[i])
                goto Decoder_Decodes_From_Stream_To_Stream_Fork_Fail;
        }
        if (read(output[0], &c, 1) != 0)
            goto Decoder_Decodes_From_Stream_To_Stream_Fork_Fail;
        goto Decoder_Decodes_From_Stream_To_Stream_Fork_Success;
Decoder_Decodes_From_Stream_To_Stream_Fork_Fail:
        ok = false;
Decoder_Decodes_From_Stream_To_Stream_Fork_Success:
        ssize_t n = write(feedback[1], &ok, sizeof(bool));
        close(feedback[1]);
        _exit(0);
    }
    ret = close(output[0]); CHECK_EQUAL(0, ret);
    ret = close(feedback[1]); CHECK_EQUAL(0, ret);
    FILE *fout = fdopen(output[1], "w"); CHECK(fout);
    cobs_decoder_parameters params = COBS_DEC_PARAMS_DEFAULT;
    params.delimiter = ' ';
    cobs_decoder_statistics stats;
    cobs_decoder_status status = cobs_decode_s_s(params, fin, fout, &stats);
    ret = fclose(fout); CHECK_EQUAL(0, ret);
    CHECK_EQUAL(COBS_DECODER_STATUS_OK, status);
    CHECK_EQUAL(sizeof(encoded), stats.ingestion.n_octets);
    CHECK_EQUAL(sizeof(unencoded), stats.egestion.n_octets);
    bool ok; ssize_t n = read(feedback[0], &ok, sizeof(bool)); CHECK_EQUAL(sizeof(bool), n);
    CHECK(ok);
}

