#include "cobs_encoder.h"

#include <stdlib.h>

struct cobs_encoder_handle {
    uint8_t delimiter;
    bool append_delimiter;
    cobs_encoder_egest_callback egest;
    void *context;
    uint8_t buf[0x100];
    bool flip;
};

struct cobs_encoder_handle *cobs_encoder_new(const cobs_encoder_parameters *params, cobs_encoder_egest_callback egest, void *context) {
    cobs_encoder_parameters parameters;
    if (!params) {
        parameters = COBS_ENC_PARAMS_DEFAULT;
        params = &parameters;
    }
    struct cobs_encoder_handle *handle = malloc(sizeof(*handle));
    if (!handle) return NULL;
    handle->delimiter = params->delimiter;
    handle->append_delimiter = params->append_delimiter;
    handle->egest = egest;
    handle->context = context;
    handle->flip = true;
    handle->buf[0] = 0;
    return handle;
}

void cobs_encoder_ingest(struct cobs_encoder_handle *handle, const uint8_t *buf, size_t len) {
    while (len--) {
        uint8_t c = *buf++;
        if (c != handle->delimiter)
            handle->buf[++handle->buf[0]] = c;
        handle->flip = handle->buf[0] == 0xFE;
        if (c == handle->delimiter || handle->flip) {
            size_t n_egest = ++handle->buf[0];
            if (handle->buf[0] == handle->delimiter)
                handle->buf[0] = 0x00;
            handle->egest(handle->context, handle->buf, n_egest);
            handle->buf[0] = 0;
        }
    }
}

void cobs_encoder_release(struct cobs_encoder_handle *handle) {
    if (!handle->flip) {
        size_t n_egest = ++handle->buf[0];
        if (handle->buf[0] == handle->delimiter)
            handle->buf[0] = 0x00;
        handle->egest(handle->context, handle->buf, n_egest);
    }
    if (handle->append_delimiter) {
        handle->buf[0] = handle->delimiter;
        handle->egest(handle->context, handle->buf, 1);
    }
    free(handle);
}

