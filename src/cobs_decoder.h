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
 * @param chunk The next piece of decoded data.
 * @param len Amount of valid octets in chunk.
 * @return Amount of chunk octets handled.
 */
typedef size_t (*cobs_decoder_egest_callback)(void *context, const uint8_t *chunk, size_t len);

/**
 * A handle to a COBS decoder.
 * See: cobs_decoder_new()
 */
typedef struct cobs_decoder_handle COBS_DEC;

/**
 * Allocate a new COBS decoder.
 * @param params Operational parameters.
 * @param egest Callback function that receives the decoded data as it gets produced.
 * @param context Arbitrary value to be provided to the egest callback.
 * @note After all input is ingested, the handle must be released for decoding completion. See: cobs_decoder_release().
 */
COBS_DEC *cobs_decoder_new(cobs_decoder_parameters params, cobs_decoder_egest_callback egest, void *context);

/**
 * Status of the decoding.
 */
enum cobs_decoder_status {
    COBS_DECODER_STATUS_OK, // no errors
    COBS_DECODER_STATUS_INGESTION_ERROR, /// input is not available
    COBS_DECODER_STATUS_EGESTION_ERROR, /// egest callbacks were not able to handle all output
    COBS_DECODER_STATUS_BAD_ENCODING, /// malformed input
    COBS_DECODER_STATUS_PREMATURE_END, /// unexpected end of input
};
typedef enum cobs_decoder_status cobs_decoder_status;

/**
 * Consume input to be decoded.
 * @param handle A COBS decoder handle. See: cobs_decoder_new().
 * @param buf The next chunk of input to be decoded.
 * @param len Amount of valid octets in buf.
 * @return Whether the input has been successfully handled.
 */
cobs_decoder_status cobs_decoder_ingest(COBS_DEC *handle, const uint8_t *buf, size_t len);

/// Statistics about the decoder instance.
struct cobs_decoder_statistics {
    struct {
        size_t n_calls; /// Amount of calls made.
        size_t n_octets; /// Amount of octets handled.
    } ingestion, egestion;
};
typedef struct cobs_decoder_statistics cobs_decoder_statistics;

/**
 * Release a COBS decoder.
 * @param handle Handle to be released.
 * @param stats Filled with statistics about the encoding operation. Ignored if NULL.
 * @return Whether all decoding was successful.
 */
cobs_decoder_status cobs_decoder_release(COBS_DEC *handle, cobs_decoder_statistics *stats);

#endif //__COBS_DECODER_H_SEEN__
