SUBDIRS = src @UNIT_TEST_SUBDIR@
dist_doc_DATA = README.md

ACLOCAL_AMFLAGS = -I m4

clean-local:
	rm -rf doc

wipe: maintainer-clean
	-rm -f *~
	-rm -f aclocal.m4 ar-lib compile config.guess config.h.in config.sub configure depcomp install-sh ltmain.sh missing
	-rm -rf m4/ doc/
	-find . -type f -name Makefile.in -delete
	-find . -type f -name Makefile -delete
	-find . -depth -type d -name .deps -exec rm -rf '{}' ';'
	-find -name '*.gcno' -delete -o -name '*.gcda' -delete

all-local: $(HTML_DOC)

mytags:
	equery files \
		sys-libs/glibc \
		dev-util/cpputest \
	| grep '^/usr/include/.*\.h' \
	| xargs ctags --languages=+C --c-kinds=+defgmpstuvx --recurse src
.PHONY: mytags

AM_CTAGSFLAGS = --languages=+C --c-kinds=+defgmpstuvx

