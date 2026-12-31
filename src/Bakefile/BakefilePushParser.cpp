// SPDX-FileCopyrightText: 2016-2026 Xavier Leclercq
// SPDX-License-Identifier: MIT

#include "Bakefile/BakefilePushParser.hpp"

namespace
{
    bool IsAlphaNum(char c)
    {
        return ((('a' <= c) && (c <= 'z')) || (('A' <= c) && (c <= 'Z')) || (('0' <= c) && (c <= '9')));
    }

    bool IsFilePathChar(char c)
    {
        return (IsAlphaNum(c) || (c == '.') || (c == '/'));
    }

    bool IsIdentifierChar(char c)
    {
        return (IsAlphaNum(c) || (c == '-') || (c == '_') || (c == '.'));
    }

    bool IsWhitespace(char c)
    {
        return ((c == ' ') || (c == '\t') || (c == '\r') || (c == '\n'));
    }
}

void Nuime::BakefilePushParser::Callbacks::onHeader(boost::string_view path)
{
}

void Nuime::BakefilePushParser::Callbacks::onSource(boost::string_view path)
{
}

void Nuime::BakefilePushParser::Callbacks::onTargetStart(boost::string_view id)
{
}

void Nuime::BakefilePushParser::Callbacks::onToolset(boost::string_view value)
{
}

void Nuime::BakefilePushParser::Callbacks::onVariableAssignment(boost::string_view name, boost::string_view op,
    boost::string_view value)
{
}

Nuime::BakefilePushParser::BakefilePushParser(Callbacks& callbacks)
    : m_callbacks{callbacks}
{
    m_parsing_mode_stack.push_back(ParsingMode::bakefile);
}

bool Nuime::BakefilePushParser::onData(boost::string_view data, bool eod)
{
    // A bad token in a non-final buffer must not be skipped on the next call.
    auto fail = [this]()
    {
        m_parsing_mode_stack.back() = ParsingMode::error;
        return false;
    };

    const char* current = data.data();
    const char* end = current + data.length();
    boost::string_view token;
    while (current < end)
    {
        switch (m_parsing_mode_stack.back())
        {
        case ParsingMode::bakefile:
            m_parsing_mode_stack.push_back(ParsingMode::whitespace);
            break;

        case ParsingMode::assignment:
            // The '=' can arrive in a later buffer than the '+'.
            if (!m_append && (IsWhitespace(*current) || (*current == '+')))
            {
                m_append = (*current == '+');
                ++current;
                break;
            }
            if (*current != '=')
            {
                return fail();
            }
            ++current;
            if (m_variable == "toolsets")
            {
                m_parsing_mode_stack.back() = ParsingMode::toolsets_value;
                m_parsing_mode_stack.push_back(ParsingMode::whitespace);
            }
            else
            {
                m_parsing_mode_stack.back() = ParsingMode::assignment_value;
            }
            break;

        case ParsingMode::assignment_value:
            if (!m_quote && (*current == ';'))
            {
                while (!m_fragmented_data.empty() && IsWhitespace(m_fragmented_data.back()))
                {
                    m_fragmented_data.pop_back();
                }
                m_callbacks.onVariableAssignment(m_variable, m_append ? "+=" : "=", m_fragmented_data);
                m_variable.clear();
                m_fragmented_data.clear();
                m_parsing_mode_stack.back() = ParsingMode::whitespace;
            }
            else if (!m_fragmented_data.empty() || !IsWhitespace(*current))
            {
                if (m_escaped)
                {
                    m_escaped = false;
                }
                else if (m_quote && (*current == '\\'))
                {
                    m_escaped = true;
                }
                else if (*current == m_quote)
                {
                    m_quote = 0;
                }
                else if (!m_quote && ((*current == '"') || (*current == '\'')))
                {
                    m_quote = *current;
                }
                m_fragmented_data.push_back(*current);
            }
            ++current;
            break;

        case ParsingMode::filepath:
            token = readToken(current, end, IsFilePathChar);
            if (current != end)
            {
                if (token.empty())
                {
                    return fail();
                }
                if (*(m_parsing_mode_stack.end() - 2) == ParsingMode::headers)
                {
                    m_callbacks.onHeader(token);
                }
                else
                {
                    m_callbacks.onSource(token);
                }
                m_fragmented_data.clear();
                m_parsing_mode_stack.back() = ParsingMode::whitespace;
            }
            break;

        case ParsingMode::toolset:
            token = readToken(current, end, IsAlphaNum);
            if (current != end)
            {
                if (token.empty())
                {
                    return fail();
                }
                m_callbacks.onToolset(token);
                m_fragmented_data.clear();
                m_parsing_mode_stack.back() = ParsingMode::whitespace;
            }
            break;

        case ParsingMode::identifier:
            token = readToken(current, end, IsIdentifierChar);
            if (current != end)
            {
                if (token.empty())
                {
                    return fail();
                }
                if (token == "headers")
                {
                    m_parsing_mode_stack.back() = ParsingMode::headers;
                    m_parsing_mode_stack.push_back(ParsingMode::whitespace);
                }
                else if (token == "program")
                {
                    m_parsing_mode_stack.back() = ParsingMode::target;
                    m_parsing_mode_stack.push_back(ParsingMode::target_id);
                    m_parsing_mode_stack.push_back(ParsingMode::whitespace);
                }
                else if (token == "sources")
                {
                    m_parsing_mode_stack.back() = ParsingMode::sources;
                    m_parsing_mode_stack.push_back(ParsingMode::whitespace);
                }
                else if (*(m_parsing_mode_stack.end() - 2) == ParsingMode::target_id)
                {
                    m_callbacks.onTargetStart(token);
                    m_parsing_mode_stack.pop_back();
                    m_parsing_mode_stack.back() = ParsingMode::whitespace;
                }
                else
                {
                    m_variable.assign(token.data(), token.size());
                    m_append = false;
                    m_parsing_mode_stack.back() = ParsingMode::assignment;
                }
                m_fragmented_data.clear();
            }
            break;

        case ParsingMode::whitespace:
            while (current < end)
            {
                if (!IsWhitespace(*current))
                {
                    break;
                }
                ++current;
            }
            if (current != end)
            {
                if (*current == ';')
                {
                    if (*(m_parsing_mode_stack.end() - 2) != ParsingMode::toolsets_value)
                    {
                        return fail();
                    }
                    ++current;
                    m_variable.clear();
                    m_parsing_mode_stack.pop_back();
                    m_parsing_mode_stack.back() = ParsingMode::whitespace;
                }
                else if (*current == '{')
                {
                    ++current;
                }
                else if (*current == '}')
                {
                    if ((*(m_parsing_mode_stack.end() - 2) == ParsingMode::headers)
                        || (*(m_parsing_mode_stack.end() - 2) == ParsingMode::sources))
                    {
                        m_parsing_mode_stack.pop_back();
                        m_parsing_mode_stack.back() = ParsingMode::whitespace;
                    }
                    ++current;
                }
                else if ((*(m_parsing_mode_stack.end() - 2) == ParsingMode::headers)
                    || (*(m_parsing_mode_stack.end() - 2) == ParsingMode::sources))
                {
                    m_parsing_mode_stack.back() = ParsingMode::filepath;
                }
                else if (*(m_parsing_mode_stack.end() - 2) == ParsingMode::toolsets_value)
                {
                    m_parsing_mode_stack.back() = ParsingMode::toolset;
                }
                else
                {
                    m_parsing_mode_stack.back() = ParsingMode::identifier;
                }
            }
            break;

        default:
            return false;
        }
    }
    return eod && (m_parsing_mode_stack.back() != ParsingMode::error) && m_variable.empty()
        && m_fragmented_data.empty();
}

boost::string_view Nuime::BakefilePushParser::readToken(const char*& current, const char* end,
    bool (*isTokenChar)(char))
{
    const char* start = current;
    while ((current < end) && isTokenChar(*current))
    {
        ++current;
    }
    if ((current == end) || !m_fragmented_data.empty())
    {
        m_fragmented_data.append(start, (current - start));
        return m_fragmented_data;
    }
    return boost::string_view(start, (current - start));
}
