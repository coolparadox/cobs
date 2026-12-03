AUTOMAKE_OPTIONS = subdir-objects

bin_PROGRAMS = unit_tests
unit_tests_CPPFLAGS = -I@srcdir@/../../src \
					  -include CppUTest/MemoryLeakDetectorNewMacros.h \
					  -include CppUTest/MemoryLeakDetectorMallocMacros.h
unit_tests_LDADD = -L@builddir@/../../src/.libs \
				   -lcobs_encoder \
				   -lcobs_decoder \
				   -lCppUTest \
				   -lCppUTestExt
unit_tests_SOURCES = cobs_test.cpp

check: unit_tests
	echo
	echo "Running unit tests:"
	./unit_tests
.SILENT: check
.PHONY: check
