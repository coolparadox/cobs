#include "cobs_decoder.h"

#include <stdlib.h>

struct cobs_decoder_handle {
    uint8_t delimiter;
    cobs_decoder_egest_callback egest;
    void *context;
    uint8_t buf[0x100];
    size_t len; // amount of decoded octets awaiting egestion
    uint8_t rem; // remaining input octets to receive the next COBS control value
    bool working; // whether the decoder is operational
    bool primed; // whether the decoder has started decoding anything
    bool flip; // skip outputting the delimiter in the next COBS control value
    bool valid; // whether the input is well-formed
};

COBS_DEC *cobs_decoder_new(const cobs_decoder_parameters *params, cobs_decoder_egest_callback egest, void *context) {
    cobs_decoder_parameters _p;
    if (!params) {
        _p = COBS_DEC_PARAMS_DEFAULT;
        params = &_p;
    }
    struct cobs_decoder_handle *handle = malloc(sizeof(*handle));
    if (!handle) return NULL;
    handle->delimiter = params->delimiter;
    handle->egest = egest;
    handle->context = context;
    handle->len = 0;
    handle->rem = 0;
    handle->flip = true;
    handle->valid = true;
    handle->primed = !params->ignore_heading_delimiters;
    handle->working = true;
    return handle;
}

size_t cobs_decoder_ingest(COBS_DEC *handle, const uint8_t *buf, size_t len) {
    if (!handle->working) return 0;
    // Consume all input.
    for (size_t i = 0; i != len; ++i, --handle->rem) {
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
                handle->working = handle->valid = false;
                return i+1;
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
            handle->egest(handle->context, handle->buf, handle->len);
            handle->len = 0;
        }
        if (c == handle->delimiter) {
            // The control value is the delimiter --> the decoding ends.
            handle->working = false;
            return i+1;
        }
        // Use the control value and set the decoder for the next chunk of input data.
        // Remember that the encoder forbids the delimiter appearing as a control value.
        handle->rem = c ? c : handle->delimiter;
        handle->flip = handle->rem == 0xFF;
    }
    return len;
}

bool cobs_decoder_release(COBS_DEC *handle) {
    if (handle->len) {
        // Egest the remaining chunk.
        handle->egest(handle->context, handle->buf, handle->len);
    }
    // Fail on malformed input or premature end of data.
    bool ok = handle->valid && !handle->rem;
    free(handle);
    return ok;
}

