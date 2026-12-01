AUTOMAKE_OPTIONS = subdir-objects

lib_LTLIBRARIES = libcobs_engine.la

libcobs_engine_la_SOURCES = \
	cobs_engine.c

libcobs_engine_la_CPPFLAGS = @MLEAK_CPPFLAGS@

include_HEADERS = \
	cobs_engine.h

bin_PROGRAMS = cobs

cobs_SOURCES = \
	cobs.c

cobs_LDADD = libcobs_engine.la

