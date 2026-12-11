#ifndef __COBS_ENCODER_H_SEEN__
#define __COBS_ENCODER_H_SEEN__

#include <stddef.h>
#include <stdint.h>

/**
 * Parameters of a COBS encoder.
 */
struct cobs_encoder_parameters {
    /// Value to be encoded out of the input.
    uint8_t delimiter;
    /// Whether to output the delimiter at the end of the encoding.
    bool append_delimiter;
};
typedef struct cobs_encoder_parameters cobs_encoder_parameters;

#define COBS_ENC_PARAMS_DEFAULT ((cobs_encoder_parameters) { \
        .delimiter=0x00, \
        .append_delimiter=true, \
})

/**
 * Prototype of a function that receives chunks of COBS encoded data.
 * @param context The value provided as context when the encoder was created. See: cobs_encoder_new().
 * @param buf The next chunk of encoded data.
 * @param len Amount of valid octets in buf.
 * @return Whether the output has been successfully handled.
 */
typedef bool (*cobs_encoder_egest_callback)(void *context, const uint8_t *buf, size_t len);

/**
 * A handle to a COBS encoder.
 * See: cobs_encoder_new()
 */
typedef struct cobs_encoder_handle COBS_ENC;

/**
 * Allocate a new COBS encoder.
 * @param params Operational parameters (internally copied). If NULL, COBS_ENC_PARAMS_DEFAULT is assumed.
 * @param egest Callback function that receives the encoded data as it gets produced.
 * @param context Arbitrary value to be provided to the egest callback.
 */
COBS_ENC *cobs_encoder_new(const cobs_encoder_parameters *params, cobs_encoder_egest_callback egest, void *context);

/**
 * Consume input to be encoded.
 * @param handle A COBS encoder handle. See: cobs_encoder_new().
 * @param buf The next chunk of input to be encoded.
 * @param len Amount of valid octets in buf.
 * @return Whether the input has been successfully handled.
 */
bool cobs_encoder_ingest(COBS_ENC *handle, const uint8_t *buf, size_t len);

/**
 * Release a COBS encoder.
 * @param handle Handle to be released.
 * @return Whether all encoding was successful.
 */
bool cobs_encoder_release(COBS_ENC *handle);

#endif //__COBS_ENCODER_H_SEEN__
