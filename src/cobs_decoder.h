#ifndef __COBS_DECODER_H_SEEN__
#define __COBS_DECODER_H_SEEN__

#include <stddef.h>
#include <stdint.h>

/**
 * Parameters of a COBS decoder.
 */
struct cobs_decoder_parameters {
    /// Delimiter value used by the encoder.
    uint8_t delimiter;
    /// Whether to disregard delimiters at the start of the input.
    bool ignore_heading_delimiters;
};
typedef struct cobs_decoder_parameters cobs_decoder_parameters;

#define COBS_DEC_PARAMS_DEFAULT ((cobs_decoder_parameters) { \
        .delimiter=0x00, \
        .ignore_heading_delimiters=true, \
})

/**
 * Prototype of a function that receives chunks of decoded data.
 * @param context The value provided as context when the decoder was created. See: cobs_decoder_new().
 * @param buf The next chunk of decoded data.
 * @param len Amount of valid octets in buf.
 * @return Whether the output has been successfully handled.
 */
typedef bool (*cobs_decoder_egest_callback)(void *context, const uint8_t *buf, size_t len);

/**
 * A handle to a COBS decoder.
 * See: cobs_decoder_new()
 */
typedef struct cobs_decoder_handle COBS_DEC;

/**
 * Allocate a new COBS decoder.
 * @param params Operational parameters (internally copied). If NULL, COBS_DEC_PARAMS_DEFAULT is assumed.
 * @param egest Callback function that receives the decoded data as it gets produced.
 * @param context Arbitrary value to be provided to the egest callback.
 * @note After all input is ingested, the handle must be released for decoding completion. See: cobs_decoder_release().
 */
COBS_DEC *cobs_decoder_new(const cobs_decoder_parameters *params, cobs_decoder_egest_callback egest, void *context);

/**
 * Consume input to be decoded.
 * @param handle A COBS decoder handle. See: cobs_decoder_new().
 * @param buf The next chunk of input to be decoded.
 * @param len Amount of valid octets in buf.
 * @return Whether the input has been successfully handled.
 */
bool cobs_decoder_ingest(COBS_DEC *handle, const uint8_t *buf, size_t len);

/**
 * Release a COBS decoder.
 * @param handle Handle to be released.
 * @return Whether all decoding was successful.
 */
bool cobs_decoder_release(COBS_DEC *handle);

#endif //__COBS_DECODER_H_SEEN__
