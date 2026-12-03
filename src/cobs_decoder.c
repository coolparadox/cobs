#include "cobs_decoder.h"

struct cobs_decoder_handle {
    cobs_decoder_egest_callback egest;
    void *context;
    uint8_t buf[0x100];
    size_t len;
    uint8_t remaining;
    bool working;
    bool primed;
    bool flip;
    bool valid;
};

COBS_DEC *cobs_decoder_new(bool ignore_heading_zeros, cobs_decoder_egest_callback egest, void *context) {
    struct cobs_decoder_handle *handle = malloc(sizeof(*handle));
    if (!handle) return NULL;
    handle->egest = egest;
    handle->context = context;
    handle->len = 0;
    handle->remaining = 0;
    handle->flip = false;
    handle->valid = true;
    handle->primed = !ignore_heading_zeros;
    handle->working = true;
    return handle;
}

size_t cobs_decoder_ingest(COBS_DEC *handle, const uint8_t *buf, size_t len) {
    if (!handle->working) return 0;
    for (size_t i = 0; i != len; ++i) {
        uint8_t c = *buf++;
        if (!handle->primed) {
            if (!c) continue;
            handle->primed = true;
        }
        if (!--handle->remaining) {
            if (!handle->flip) handle->buf[handle->len++] = 0x00;
            handle->flip = false;
            handle->egest(handle->context, handle->buf, handle->len);
            if (!c) {
                handle->working = false;
                return i+1;
            }
            handle->flip = c == 0xFF;
            handle->remaining = c - handle->flip;
            continue;
        }
        if (!c) {
            handle->working = false;
            handle->valid = false;
            return i+1;
        }
        handle->buf[handle->len++] = c;
    }
    return len;
}

bool cobs_decoder_release(COBS_DEC *handle) {
    if (handle->len)
        handle->egest(handle->context, handle->buf, handle->len);
    bool ok = handle->valid;
    free(handle);
    return ok;
}

