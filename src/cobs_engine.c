#include "cobs_engine.h"

#include <stdlib.h>
#include <string.h>

struct cobs_encoder_handle {
    bool packetize;
    cobs_encoder_egest_callback egest;
    void *context;
    uint8_t buf[0x100];
};

struct cobs_encoder_handle *cobs_encoder_open(bool packetize, cobs_encoder_egest_callback egest, void *context) {
    struct cobs_encoder_handle handle = { .packetize=packetize, .egest=egest, .context=context };
    handle.buf[0] = 1;
    struct cobs_encoder_handle *answer = malloc(sizeof(handle));
    if (!answer) return NULL;
    memcpy(answer, &handle, sizeof(handle));
    return answer;
}

void cobs_encoder_ingest(struct cobs_encoder_handle *handle, const uint8_t *buf, size_t len) {
    for (size_t i = 0; i != len; ++i, ++buf) {
        if (!*buf || (*buf && handle->buf[0] == 255)) {
            handle->egest(handle->context, handle->buf, handle->buf[0]);
            handle->buf[0] = 1;
        }
        if (*buf) handle->buf[handle->buf[0]++] = *buf;
    }
}

void cobs_encoder_close(struct cobs_encoder_handle *handle) {
    if (handle->buf[0] > 1)
        handle->egest(handle->context, handle->buf, handle->buf[0]);
    if (handle->packetize) {
        handle->buf[0] = 0;
        handle->egest(handle->context, handle->buf, 1);
    }
    free(handle);
}

