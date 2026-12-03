AUTOMAKE_OPTIONS = subdir-objects

lib_LTLIBRARIES = libcobs_encoder.la libcobs_decoder.la

libcobs_encoder_la_SOURCES = cobs_encoder.c
libcobs_encoder_la_CPPFLAGS = @MLEAK_CPPFLAGS@

libcobs_decoder_la_SOURCES = cobs_decoder.c
libcobs_decoder_la_CPPFLAGS = @MLEAK_CPPFLAGS@

include_HEADERS = cobs_encoder.h cobs_decoder.h

bin_PROGRAMS = cobs

cobs_SOURCES = cobs.c
cobs_LDADD = libcobs_encoder.la libcobs_decoder.la

