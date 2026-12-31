// SPDX-FileCopyrightText: 2016-2026 Xavier Leclercq
// SPDX-License-Identifier: MIT

#ifndef GUARD_NUIME_BUILDFILES_BAKEFILE_BAKEFILEPUSHPARSER_HPP
#define GUARD_NUIME_BUILDFILES_BAKEFILE_BAKEFILEPUSHPARSER_HPP

#include "Bakefile.hpp"
#include <boost/utility/string_view.hpp>
#include <string>

namespace Nuime
{
    class BakefilePushParser
    {
    public:
        class Callbacks
        {
        public:
            virtual ~Callbacks() = default;

            virtual void onHeader(boost::string_view path);
            virtual void onSource(boost::string_view path);
            virtual void onTargetStart(boost::string_view id);
            virtual void onToolset(boost::string_view value);
            // Non-toolset assignments retain their operator and unevaluated right-hand side.
            virtual void onVariableAssignment(boost::string_view name, boost::string_view op, boost::string_view value);
        };

    public:
        BakefilePushParser(Callbacks& callbacks);

        bool onData(boost::string_view data, bool eod);

    private:
        enum class ParsingMode
        {
            assignment,
            assignment_value,
            bakefile,
            error,
            filepath,
            headers,
            identifier,
            sources,
            target,
            target_id,
            toolset,
            toolsets_value,
            whitespace
        };

        boost::string_view readToken(const char*& current, const char* end, bool (*isTokenChar)(char));

        std::vector<ParsingMode> m_parsing_mode_stack;
        std::string m_fragmented_data;
        std::string m_variable;
        bool m_append = false;
        char m_quote = 0;
        bool m_escaped = false;
        Callbacks& m_callbacks;
    };
}

#endif
