AUTOMAKE_OPTIONS = subdir-objects

bin_PROGRAMS = unit_tests
unit_tests_CPPFLAGS = \
  -I../../src \
  -include CppUTest/MemoryLeakDetectorNewMacros.h \
  -include CppUTest/MemoryLeakDetectorMallocMacros.h
unit_tests_LDADD = -lCppUTest -lCppUTestExt
unit_tests_SOURCES = \
  unit_tests.cpp \
  cobs_test.cpp \
  ../../src/cobs_encoder.c ../../src/cobs_encoder_utils.c \
  ../../src/cobs_decoder.c

check: unit_tests
	echo
	echo "Running unit tests:"
	./unit_tests
.SILENT: check
.PHONY: check


