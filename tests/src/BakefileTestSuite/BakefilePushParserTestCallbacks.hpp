// SPDX-FileCopyrightText: 2016-2026 Xavier Leclercq
// SPDX-License-Identifier: MIT

#ifndef GUARD_NUIME_BUILDFILES_TESTS_BAKEFILETESTSUITE_BAKEFILEPUSHPARSERTESTCALLBACKS_HPP
#define GUARD_NUIME_BUILDFILES_TESTS_BAKEFILETESTSUITE_BAKEFILEPUSHPARSERTESTCALLBACKS_HPP

#include "Nuime/BuildFiles/Bakefile/BakefilePushParser.hpp"
#include <boost/filesystem.hpp>
#include <string>
#include <utility>
#include <vector>

class BakefilePushParserTestCallbacks : public Nuime::BakefilePushParser::Callbacks
{
public:
    void onHeader(boost::string_view path) override;
    void onSource(boost::string_view path) override;
    void onTargetStart(boost::string_view id) override;
    void onToolset(boost::string_view value) override;
    void onVariableAssignment(boost::string_view name, boost::string_view op, boost::string_view value) override;

    void exportToXML(const boost::filesystem::path& path) const;

private:
    std::vector<std::pair<std::string, std::string>> m_events;
};

#endif
