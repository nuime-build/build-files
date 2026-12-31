// SPDX-FileCopyrightText: 2016-2026 Xavier Leclercq
// SPDX-License-Identifier: MIT

#include "Nuime/NuimeCondition.hpp"

using namespace Nuime;

NuimeCondition::NuimeCondition(const std::string& axis)
    : m_axis(axis)
{
}

const std::string& NuimeCondition::axis() const
{
    return m_axis;
}

const std::vector<std::string>& NuimeCondition::values() const
{
    return m_values;
}

void NuimeCondition::addValue(const std::string& value)
{
    m_values.push_back(value);
}
