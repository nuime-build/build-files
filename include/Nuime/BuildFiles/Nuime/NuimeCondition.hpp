// SPDX-FileCopyrightText: 2016-2026 Xavier Leclercq
// SPDX-License-Identifier: MIT

#ifndef GUARD_NUIME_BUILDFILES_NUIME_NUIMECONDITION_HPP
#define GUARD_NUIME_BUILDFILES_NUIME_NUIMECONDITION_HPP

#include <string>
#include <vector>

namespace Nuime
{
    // A restriction of an element to some values of an axis, e.g. an input group that only applies when the
    // nuime:platform axis is windows. The condition holds when the axis takes any one of the listed values.
    // What the axis and its values mean is a matter of convention, not something this class enforces.
    class NuimeCondition
    {
    public:
        explicit NuimeCondition(const std::string& axis);

        const std::string& axis() const;

        const std::vector<std::string>& values() const;
        void addValue(const std::string& value);

    private:
        std::string m_axis;
        std::vector<std::string> m_values;
    };
}

#endif
