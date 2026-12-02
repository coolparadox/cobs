AC_PREREQ([2.73])
LT_PREREQ([2.5.4])
AC_INIT([cobs],[0.0.0],[coolparadox@gmail.com])
AC_CONFIG_MACRO_DIRS([m4])
AM_INIT_AUTOMAKE([-Wall -Werror foreign])
AC_CONFIG_SRCDIR([src/cobs_encoder.c])
AC_CONFIG_HEADERS([config.h])
AC_SUBST([PROJECT_BRIEF], ["consistent overhead byte stuffing"])

AM_PROG_AR
LT_INIT
AC_PROG_CXX
AC_LANG([C++])

AC_MSG_CHECKING([whether to build unit tests])
AC_ARG_ENABLE(
    [check],
    [AS_HELP_STRING([--enable-check], [Build unit tests [default=no]])],
    [ac_enable_check=$enableval],
    [ac_enable_check=no]
)
AC_MSG_RESULT([$ac_enable_check])

AS_VAR_IF([ac_enable_check], [yes], [
    test_wanted='yes'
    AC_SUBST([UNIT_TEST_SUBDIR], [test/unit])
    AC_CONFIG_FILES([test/unit/Makefile])
])

AS_VAR_IF([test_wanted], [yes], [

    AC_CHECK_HEADER([CppUTest/TestHarness.h], [], [
        AC_MSG_ERROR([tests require CppUTest])
    ])

    AC_CHECK_HEADER([CppUTest/CommandLineTestRunner.h], [], [
        AC_MSG_ERROR([tests require CppUTest])
    ])

    AC_CHECK_HEADER([CppUTest/MemoryLeakDetectorMallocMacros.h], [], [
        AC_MSG_ERROR([tests require CppUTest])
    ])
    AC_SUBST([MLEAK_CPPFLAGS], ["-include CppUTest/MemoryLeakDetectorMallocMacros.h"])

    AC_MSG_CHECKING([for CommandLineTestRunner::RunAllTests in -lCppUTest])
    LIBS_ORIG=$LIBS
    LIBS="$LIBS -lCppUTest"
    AC_LINK_IFELSE(
        [AC_LANG_PROGRAM(
            [[#include <CppUTest/CommandLineTestRunner.h>]],
            [[CommandLineTestRunner::RunAllTests(0, static_cast<char**>(nullptr));]]
        )],
        [AC_MSG_RESULT([yes])],
        [
            AC_MSG_RESULT([no])
            AC_MSG_ERROR([tests require CppUTest])
        ]
    )
    LIBS=$LIBS_ORIG

])

AC_CONFIG_FILES([Makefile
                 src/Makefile])

AC_OUTPUT
