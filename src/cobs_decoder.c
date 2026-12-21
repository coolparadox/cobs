#include "cobs_decoder.h"

#include <stdlib.h>
#include <string.h>

struct cobs_decoder_handle {
    uint8_t delimiter;
    cobs_decoder_egest_callback egest;
    void *context;
    uint8_t buf[0x100];
    bool working; // whether the decoder is operating
    enum cobs_decoder_status status; // return code
    size_t len; // amount of decoded octets awaiting egestion
    uint8_t rem; // remaining input octets to receive the next COBS control value
    bool primed; // whether the decoder has started decoding anything
    bool flip; // skip outputting the delimiter in the next COBS control value
    struct cobs_decoder_statistics stats;
};

COBS_DEC *cobs_decoder_new(cobs_decoder_parameters params, cobs_decoder_egest_callback egest, void *context) {
    struct cobs_decoder_handle *handle = malloc(sizeof(*handle));
    if (!handle) return NULL;
    handle->working = true;
    handle->status = COBS_DECODER_STATUS_OK;
    handle->delimiter = params.delimiter;
    handle->egest = egest;
    handle->context = context;
    handle->len = 0;
    handle->rem = 0;
    handle->flip = true;
    handle->primed = !params.ignore_heading_delimiters;
    handle->stats.ingestion.n_calls = handle->stats.ingestion.n_octets = 0;
    handle->stats.egestion = handle->stats.ingestion;
    return handle;
}

enum cobs_decoder_status cobs_decoder_ingest(COBS_DEC *handle, const uint8_t *buf, size_t len) {
    handle->stats.ingestion.n_calls += 1;
    for (size_t i = 0; handle->working && i != len; ++i, --handle->rem) {
        handle->stats.ingestion.n_octets += 1;
        uint8_t c = *buf++;
        if (!handle->primed) {
            // The decoder is not yet decoding.
            if (c == handle->delimiter) {
                // A delimiter octet was received --> ignore it.
                if (!handle->rem)
                    handle->rem = 1;
                continue;
            }
            // A non delimiter octet was received --> declare decoding started.
            handle->primed = true;
        }
        if (handle->rem) {
            // Awaiting for a data octet.
            if (c == handle->delimiter) {
                // A delimiter was received! Nonsense :(
                handle->working = false;
                return handle->status = COBS_DECODER_STATUS_BAD_ENCODING;
            }
            // A data octet was received --> remember it for the next egestion.
            handle->buf[handle->len++] = c;
            continue;
        }
        // A COBS control value was received.
        if (c != handle->delimiter && !handle->flip) {
            // The control value is not the delimiter --> the decoding continues.
            // Do not skip output the delimiter in the decoded output.
            handle->buf[handle->len++] = handle->delimiter;
        }
        if (handle->len) {
            // Egest the next chunk of decoded data.
            handle->stats.egestion.n_calls += 1;
            size_t n_egested = handle->egest(handle->context, handle->buf, handle->len);
            handle->stats.egestion.n_octets += n_egested;
            if (n_egested != handle->len) {
                handle->working = false;
                return handle->status = COBS_DECODER_STATUS_EGESTION_ERROR;
            }
            handle->len = 0;
        }
        if (c == handle->delimiter) {
            // The control value is the delimiter --> the decoding gracefully ends.
            handle->working = false;
            return handle->status;
        }
        // Use the control value and set the decoder for the next chunk of input data.
        // Remember that the encoder forbids the delimiter appearing as a control value.
        handle->rem = c ? c : handle->delimiter;
        handle->flip = handle->rem == 0xFF;
    }
    return handle->status;
}

enum cobs_decoder_status cobs_decoder_release(COBS_DEC *handle, cobs_decoder_statistics *stats) {
    handle->working = false;
    if (handle->status == COBS_DECODER_STATUS_OK && handle->len) {
        // Egest the remaining chunk.
        handle->stats.egestion.n_calls += 1;
        size_t n_egested = handle->egest(handle->context, handle->buf, handle->len);
        handle->stats.egestion.n_octets += n_egested;
        if (n_egested != handle->len)
            handle->status = COBS_DECODER_STATUS_EGESTION_ERROR;
    }
    if (handle->status == COBS_DECODER_STATUS_OK && handle->rem)
        handle->status = COBS_DECODER_STATUS_PREMATURE_END;
    if (stats)
        memcpy(stats, &handle->stats, sizeof(*stats));
    enum cobs_decoder_status ret = handle->status;
    free(handle);
    return ret;
}

