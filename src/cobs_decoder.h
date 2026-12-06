#ifndef __COBS_DECODER_H_SEEN__
#define __COBS_DECODER_H_SEEN__

#include <stddef.h>
#include <stdint.h>

/**
 * A handle to a COBS decoder.
 * See: cobs_decoder_new()
 */
typedef struct cobs_decoder_handle COBS_DEC;

/**
 * Prototype of a function that receives chunks of decoded data.
 * @param context The value provided as context when the decoder was created. See: cobs_decoder_new().
 * @param buf The next chunk of decoded data.
 * @param len Amount of valid octets in buf.
 */
typedef void (*cobs_decoder_egest_callback)(void *context, const uint8_t *buf, size_t len);

/**
 * Allocate a new COBS decoder.
 * @param ignore_heading_delimiters Whether to ignore delimiters at the begin of the encoded data.
 * @param egest Callback function that receives the decoded data as it gets produced.
 * @note After all input is ingested, the handle must be released for decoding completion. See: cobs_decoder_release().
 */
COBS_DEC *cobs_decoder_new(bool ignore_heading_delimiters, cobs_decoder_egest_callback egest, void *context);

/**
 * Consume input to be decoded.
 * @param handle A COBS decoder handle. See: cobs_decoder_new().
 * @param buf The next chunk of input to be decoded.
 * @param len Amount of valid octets in buf.
 * @return Amount of consumed octets. If lesser than len, no more input is accepted.
 */
size_t cobs_decoder_ingest(COBS_DEC *handle, const uint8_t *buf, size_t len);

/**
 * Release a COBS decoder.
 * @param handle Handle to be released.
 * @return Whether the consumed input was well-formed.
 */
bool cobs_decoder_release(COBS_DEC *handle);

#endif //__COBS_DECODER_H_SEEN__
