#ifndef __COBS_ENGINE_H_SEEN__
#define __COBS_ENGINE_H_SEEN__

#include <stddef.h>
#include <stdint.h>

typedef struct cobs_encoder_handle COBS_ENC;
typedef void (*cobs_encoder_egest_callback)(void *context, const uint8_t *buf, size_t len);
COBS_ENC *cobs_encoder_open(bool append_zero, cobs_encoder_egest_callback egest, void *context);
void cobs_encoder_ingest(COBS_ENC *handle, const uint8_t *buf, size_t len);
void cobs_encoder_close(COBS_ENC *handle);

#endif //__COBS_ENGINE_H_SEEN__
