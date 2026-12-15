#include "cobs_encoder.h"

#include <stdlib.h>
#include <string.h>

struct cobs_encoder_handle {
    bool ok;
    uint8_t delimiter;
    bool append_delimiter;
    cobs_encoder_egest_callback egest;
    void *context;
    uint8_t buf[0x100];
    bool flip;  // whether a large chunk of input data without delimiters was detected
    struct cobs_encoder_statistics stats;
};

struct cobs_encoder_handle *cobs_encoder_new(const cobs_encoder_parameters *params, cobs_encoder_egest_callback egest, void *context) {
    cobs_encoder_parameters _p;
    if (!params) {
        _p = COBS_ENC_PARAMS_DEFAULT;
        params = &_p;
    }
    struct cobs_encoder_handle *handle = malloc(sizeof(*handle));
    if (!handle) return NULL;
    handle->ok = true;
    handle->delimiter = params->delimiter;
    handle->append_delimiter = params->append_delimiter;
    handle->egest = egest;
    handle->context = context;
    handle->flip = true; // to behave correctly in case of null input
    handle->buf[0] = 0; // the first posision of buf holds the amount of octets to be egested
    handle->stats.ingestion.n_calls = handle->stats.ingestion.n_octets = 0;
    handle->stats.egestion = handle->stats.ingestion;
    return handle;
}

enum cobs_encoder_status cobs_encoder_ingest(struct cobs_encoder_handle *handle, const uint8_t *input, size_t len) {
    if (!handle->ok)
        return COBS_ENCODER_STATUS_EGESTION_ERROR;
    handle->stats.ingestion.n_calls += 1;
    while (handle->ok && len--) {
        handle->stats.ingestion.n_octets += 1;
        uint8_t c = *input++;
        if (c != handle->delimiter)
            // A non delimiter octet was received --> remember it for the next egestion.
            handle->buf[++handle->buf[0]] = c;
        handle->flip = handle->buf[0] == 0xFE;
        if (c == handle->delimiter || handle->flip) {
            // Ether the octet is a delimiter, or no more octets can be remembered --> egest
            size_t n_egest = ++handle->buf[0];
            if (handle->buf[0] == handle->delimiter) {
                // Refrain egesting a delimiter disguised as the counter to the next control value.
                handle->buf[0] = 0x00;
            }
            // Egest the next chunk of encoded data.
            size_t n_egested = handle->egest(handle->context, handle->buf, n_egest);
            handle->stats.egestion.n_calls += 1;
            handle->stats.egestion.n_octets += n_egested;
            handle->ok = n_egested == n_egest;
            handle->buf[0] = 0;
        }
    }
    return handle->ok ? COBS_ENCODER_STATUS_OK : COBS_ENCODER_STATUS_EGESTION_ERROR;
}

enum cobs_encoder_status cobs_encoder_release(struct cobs_encoder_handle *handle, struct cobs_encoder_statistics *stats) {
    if (!handle->ok)
        return COBS_ENCODER_STATUS_EGESTION_ERROR;
    if (handle->ok && !handle->flip) {
        // There is remaining output to be egested.
        size_t n_egest = ++handle->buf[0];
        if (handle->buf[0] == handle->delimiter)
            handle->buf[0] = 0x00;
        size_t n_egested = handle->egest(handle->context, handle->buf, n_egest);
        handle->stats.egestion.n_calls += 1;
        handle->stats.egestion.n_octets += n_egested;
        handle->ok = n_egested == n_egest;
    }
    if (handle->ok && handle->append_delimiter) {
        // Output a delimiter.
        handle->buf[0] = handle->delimiter;
        size_t n_egested = handle->egest(handle->context, handle->buf, 1);
        handle->stats.egestion.n_calls += 1;
        handle->stats.egestion.n_octets += 1;
        handle->ok = n_egested == 1;
    }
    if (stats)
        memcpy(stats, &handle->stats, sizeof(*stats));
    bool ok = handle->ok;
    free(handle);
    return ok ? COBS_ENCODER_STATUS_OK : COBS_ENCODER_STATUS_EGESTION_ERROR;
}

