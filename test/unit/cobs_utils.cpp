#include <CppUTest/TestHarness.h>

extern "C" {
#include "cobs_encoder_utils.h"
}

TEST_GROUP(Utils)
{
};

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

TEST(Utils, Encode_Memory_Memory_1)
{
    uint8_t buf[sizeof(encoded)];
    cobs_encoder_parameters params = { .delimiter=' ', .append_delimiter=true, };
    cobs_encoder_statistics stats;
    cobs_encoder_status status = cobs_encode_m_m(&params, unencoded, sizeof(unencoded), buf, sizeof(buf), &stats);
    CHECK_EQUAL(COBS_ENCODER_STATUS_OK, status);
    CHECK_EQUAL(sizeof(unencoded), stats.ingestion.n_octets);
    CHECK_EQUAL(sizeof(encoded), stats.egestion.n_octets);
    MEMCMP_EQUAL(encoded, buf, sizeof(encoded));
}

