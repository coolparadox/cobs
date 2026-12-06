#include "cobs_decoder.h"

#include <stdlib.h>

struct cobs_decoder_handle {
    cobs_decoder_egest_callback egest;
    void *context;
    uint8_t buf[0x100];
    size_t len;
    uint8_t rem;
    bool working;
    bool primed;
    bool flip;
    bool valid;
};

COBS_DEC *cobs_decoder_new(bool ignore_heading_delimiters, cobs_decoder_egest_callback egest, void *context) {
    struct cobs_decoder_handle *handle = malloc(sizeof(*handle));
    if (!handle) return NULL;
    handle->egest = egest;
    handle->context = context;
    handle->len = 0;
    handle->rem = 0;
    handle->flip = true;
    handle->valid = true;
    handle->primed = !ignore_heading_delimiters;
    handle->working = true;
    return handle;
}

size_t cobs_decoder_ingest(COBS_DEC *handle, const uint8_t *buf, size_t len) {
    if (!handle->working) return 0;
    for (size_t i = 0; i != len; ++i, --handle->rem) {
        uint8_t c = *buf++;
        if (!handle->primed) {
            if (!c) {
                if (!handle->rem)
                    handle->rem = 1;
                continue;
            }
            handle->primed = true;
        }
        if (handle->rem) {
            if (!c) {
                handle->working = handle->valid = false;
                return i+1;
            }
            handle->buf[handle->len++] = c;
            continue;
        }
        if (c && !handle->flip)
            handle->buf[handle->len++] = 0x00;
        if (handle->len) {
            handle->egest(handle->context, handle->buf, handle->len);
            handle->len = 0;
        }
        if (!c) {
            handle->working = false;
            return i+1;
        }
        handle->flip = (handle->rem = c) == 0xFF;
    }
    return len;
}

bool cobs_decoder_release(COBS_DEC *handle) {
    if (handle->len)
        handle->egest(handle->context, handle->buf, handle->len);
    bool ok = handle->valid && !handle->rem;
    free(handle);
    return ok;
}

