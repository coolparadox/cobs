AUTOMAKE_OPTIONS = subdir-objects

lib_LTLIBRARIES = libcobs_encoder.la libcobs_decoder.la
libcobs_encoder_la_SOURCES = cobs_encoder.c cobs_encoder_utils.c
libcobs_decoder_la_SOURCES = cobs_decoder.c

include_HEADERS = \
  cobs_encoder.h cobs_encoder_utils.h \
  cobs_decoder.h

bin_PROGRAMS = cobs
cobs_SOURCES = cobs.c
cobs_LDADD = libcobs_encoder.la libcobs_decoder.la

