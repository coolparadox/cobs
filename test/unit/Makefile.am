AUTOMAKE_OPTIONS = subdir-objects

bin_PROGRAMS = unit_tests
unit_tests_CPPFLAGS = -I@srcdir@/../../src
unit_tests_LDADD = @builddir@/../../src/.libs/libcobs_engine.la -lCppUTest -lCppUTestExt
unit_tests_SOURCES = \
	cobs_test.cpp

check: unit_tests
	echo
	echo "Running unit tests:"
	./unit_tests
.SILENT: check
.PHONY: check
