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
 * @param output The next chunk of encoded data.
 * @param len Amount of valid octets in output.
 * @return len if the output has been successfully handled; any other value otherwise.
 */
typedef size_t (*cobs_encoder_egest_callback)(void *context, const uint8_t *output, size_t len);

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
 * Status of the encoding.
 */
enum cobs_encoder_status {
    COBS_ENCODER_STATUS_OK, // no errors
    COBS_ENCODER_STATUS_INGESTION_ERROR, /// input is not available
    COBS_ENCODER_STATUS_EGESTION_ERROR, /// egest call failed
};
typedef enum cobs_encoder_status cobs_encoder_status;

/**
 * Consume input to be encoded.
 * @param handle A COBS encoder handle. See: cobs_encoder_new().
 * @param input The next chunk of input to be encoded.
 * @param len Amount of valid octets in input.
 */
cobs_encoder_status cobs_encoder_ingest(COBS_ENC *handle, const uint8_t *input, size_t len);

/// Statistics about the encoder instance.
struct cobs_encoder_statistics {
    struct {
        size_t n_calls; /// Amount of calls made.
        size_t n_octets; /// Amount of octets handled.
    } ingestion, egestion;
};
typedef struct cobs_encoder_statistics cobs_encoder_statistics;

/**
 * Release a COBS encoder.
 * @param handle Handle to be released.
 * @param stats Filled with statistics about the encoding operation. Ignored if NULL.
 */
cobs_encoder_status cobs_encoder_release(COBS_ENC *handle, cobs_encoder_statistics *stats);

#endif //__COBS_ENCODER_H_SEEN__
