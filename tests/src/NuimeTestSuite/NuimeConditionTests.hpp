// SPDX-FileCopyrightText: 2016-2026 Xavier Leclercq
// SPDX-License-Identifier: MIT

#ifndef GUARD_NUIME_BUILDFILES_TESTS_NUIMETESTSUITE_NUIMECONDITIONTESTS_HPP
#define GUARD_NUIME_BUILDFILES_TESTS_NUIMETESTSUITE_NUIMECONDITIONTESTS_HPP

#include <Ishiko/TestFramework.hpp>

class NuimeConditionTests : public Ishiko::TestSequence
{
public:
    NuimeConditionTests(const Ishiko::TestNumber& number, const Ishiko::TestContext& context);

private:
    static void ConstructorTest1(Ishiko::Test& test);
    static void AddValueTest1(Ishiko::Test& test);
};

#endif
