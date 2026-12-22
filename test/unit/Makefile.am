AUTOMAKE_OPTIONS = subdir-objects

bin_PROGRAMS = unit_tests
unit_tests_CPPFLAGS = \
  -I../../src \
  -include CppUTest/MemoryLeakDetectorNewMacros.h \
  -include CppUTest/MemoryLeakDetectorMallocMacros.h
unit_tests_LDADD = -lCppUTest -lCppUTestExt
unit_tests_SOURCES = \
  ../../src/cobs_encoder.c ../../src/cobs_encoder_utils.c \
  ../../src/cobs_decoder.c ../../src/cobs_decoder_utils.c \
  unit_tests.cpp \
  cobs_engine.cpp \
  cobs_utils.cpp \
  cobs_smoke.cpp

check: unit_tests
	echo
	echo "Running unit tests:"
	./unit_tests
.SILENT: check
.PHONY: check


