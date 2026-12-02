#ifndef __COBS_ENCODER_H_SEEN__
#define __COBS_ENCODER_H_SEEN__

#include <stddef.h>
#include <stdint.h>

/**
 * A handle to a COBS encoder.
 * See: cobs_encoder_new()
 */
typedef struct cobs_encoder_handle COBS_ENC;

/**
 * Prototype of a function that receives chunks of COBS encoded data.
 * @param context The value provided as context when the encoder was created. See: cobs_encoder_new().
 * @param buf The next chunk of encoded data.
 * @param len Amount of valid octets in buf.
 */
typedef void (*cobs_encoder_egest_callback)(void *context, const uint8_t *buf, size_t len);

/**
 * Allocate a new COBS encoder.
 * @param append_zero Whether to append a zero byte at the end of the encoded data.
 * @param egest Callback function that receives the encoded data as it gets produced.
 * @note After all input is ingested, the handle must be released for encoding completion. See: cobs_encoder_release().
 */
COBS_ENC *cobs_encoder_new(bool append_zero, cobs_encoder_egest_callback egest, void *context);

/**
 * Consume input to be encoded.
 * @param handle A COBS encoder handle. See: cobs_encoder_new().
 * @param buf The next chunk of input to be encoded.
 * @param len Amount of valid octets in buf.
 */
void cobs_encoder_ingest(COBS_ENC *handle, const uint8_t *buf, size_t len);

/**
 * Release a COBS encoder.
 * @param handle Encoder handle to be released.
 * @note After releasing, the pointer to the handle shall not be used anymore.
 */
void cobs_encoder_release(COBS_ENC *handle);

#endif //__COBS_ENCODER_H_SEEN__
