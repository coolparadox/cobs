#include "cobs_encoder.h"

#include <stdlib.h>

struct cobs_encoder_handle {
    bool append_delimiter;
    cobs_encoder_egest_callback egest;
    void *context;
    uint8_t buf[0x100];
    bool flip;
};

struct cobs_encoder_handle *cobs_encoder_new(bool append_delimiter, cobs_encoder_egest_callback egest, void *context) {
    struct cobs_encoder_handle *handle = malloc(sizeof(*handle));
    if (!handle) return NULL;
    handle->append_delimiter = append_delimiter;
    handle->egest = egest;
    handle->context = context;
    handle->flip = true;
    handle->buf[0] = 0;
    return handle;
}

void cobs_encoder_ingest(struct cobs_encoder_handle *handle, const uint8_t *buf, size_t len) {
    while (len--) {
        uint8_t c = *buf++;
        if (c) handle->buf[++handle->buf[0]] = c;
        handle->flip = handle->buf[0] == 0xFE;
        if (!c || handle->flip) {
            handle->egest(handle->context, handle->buf, ++handle->buf[0]);
            handle->buf[0] = 0;
        }
    }
}

void cobs_encoder_release(struct cobs_encoder_handle *handle) {
    if (!handle->flip)
        handle->egest(handle->context, handle->buf, ++handle->buf[0]);
    if (handle->append_delimiter) {
        handle->buf[0] = 0;
        handle->egest(handle->context, handle->buf, 1);
    }
    free(handle);
}

