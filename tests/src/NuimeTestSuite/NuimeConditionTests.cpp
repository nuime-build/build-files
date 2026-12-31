// SPDX-FileCopyrightText: 2016-2026 Xavier Leclercq
// SPDX-License-Identifier: MIT

#include "NuimeConditionTests.hpp"
#include "Nuime/BuildFiles/Nuime/NuimeCondition.hpp"

using namespace Nuime;

NuimeConditionTests::NuimeConditionTests(const Ishiko::TestNumber& number, const Ishiko::TestContext& context)
    : TestSequence(number, "NuimeCondition tests", context)
{
    append<Ishiko::HeapAllocationErrorsTest>("Constructor test 1", ConstructorTest1);
    append<Ishiko::HeapAllocationErrorsTest>("addValue test 1", AddValueTest1);
}

void NuimeConditionTests::ConstructorTest1(Ishiko::Test& test)
{
    NuimeCondition condition("nuime:platform");

    ISHIKO_TEST_FAIL_IF_NEQ(condition.axis(), "nuime:platform");
    ISHIKO_TEST_FAIL_IF_NEQ(condition.values().size(), 0);
    ISHIKO_TEST_PASS();
}

void NuimeConditionTests::AddValueTest1(Ishiko::Test& test)
{
    NuimeCondition condition("nuime:platform");
    condition.addValue("windows");
    condition.addValue("linux");

    ISHIKO_TEST_FAIL_IF_NEQ(condition.values().size(), 2);
    ISHIKO_TEST_FAIL_IF_NEQ(condition.values()[0], "windows");
    ISHIKO_TEST_FAIL_IF_NEQ(condition.values()[1], "linux");
    ISHIKO_TEST_PASS();
}
