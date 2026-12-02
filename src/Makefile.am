AUTOMAKE_OPTIONS = subdir-objects

lib_LTLIBRARIES = libcobs_encoder.la

libcobs_encoder_la_SOURCES = cobs_encoder.c

libcobs_encoder_la_CPPFLAGS = @MLEAK_CPPFLAGS@

include_HEADERS = \
	cobs_encoder.h

bin_PROGRAMS = cobs

cobs_SOURCES = \
	cobs.c

cobs_LDADD = libcobs_encoder.la

