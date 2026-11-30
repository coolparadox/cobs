#include <CppUTest/TestHarness.h>
#include "CppUTest/CommandLineTestRunner.h"

#include "cobs_engine.h"

TEST_GROUP(CobsEngine)
{
};

TEST(CobsEngine, Dummy)
{
    CHECK(2 == 3);
}

int main(int ac, char** av)
{
    return CommandLineTestRunner::RunAllTests(ac, av);
}
