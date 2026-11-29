#ifndef __COBS_ENGINE_H_SEEN__
#define __COBS_ENGINE_H_SEEN__

typedef struct cobs_encoder_handle COBS_ENC;
typedef bool (*cobs_encoder_egest_callback)(uint8_t *buf, size_t len, void *context);
COBS_ENC *cobs_encoder_open(cobs_encoder_egest_callback *egest, bool append_zero, void *context);
size_t cobs_encoder_ingest(COBS_ENC *handle, uint8_t *buf, size_t len);
void cobs_encoder_close(COBS_ENC *handle);

#endif //__COBS_ENGINE_H_SEEN__
