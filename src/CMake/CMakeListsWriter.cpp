// SPDX-FileCopyrightText: 2016-2026 Xavier Leclercq
// SPDX-License-Identifier: MIT

#include "CMake/CMakeListsWriter.hpp"

using namespace Nuime;

namespace
{

// One level of indentation in the generated file.
const std::string k_indentation("    ");

// Writes a CMake command: the command name, its opening parenthesis, the header arguments that sit on
// the same line, then each of the remaining arguments indented on its own line with the closing
// parenthesis on a line of its own. With no indented arguments it collapses to "<command>(<header>)". Every
// line is prefixed with the given indentation, which is how commands nested in an if() block get indented.
void WriteCommand(Ishiko::TextFile& output_file, const std::string& indentation, const std::string& command,
    const std::string& header, const std::vector<std::string>& arguments)
{
    output_file.write(indentation);
    output_file.write(command);
    output_file.write("(");
    output_file.write(header);
    if (arguments.empty())
    {
        output_file.writeLine(")");
    }
    else
    {
        output_file.writeLine("");
        for (const std::string& argument : arguments)
        {
            output_file.write(indentation);
            output_file.write(k_indentation);
            output_file.writeLine(argument);
        }
        output_file.write(indentation);
        output_file.writeLine(")");
    }
}

}

CMakeListsWriter::CMakeListsWriter(const boost::filesystem::path& output_file, Ishiko::Error& error)
{
    m_output_file.create(output_file, error);
}

void CMakeListsWriter::close()
{
    m_output_file.close();
}

void CMakeListsWriter::writeAddExecutableCommand(const std::string& executable_name,
    const std::vector<std::string>& source_files)
{
    WriteCommand(m_output_file, m_indentation, "add_executable", executable_name, source_files);
}

void CMakeListsWriter::writeAddLibraryCommand(const std::string& library_name,
    const std::vector<std::string>& source_files)
{
    WriteCommand(m_output_file, m_indentation, "add_library", library_name + " STATIC", source_files);
}

void CMakeListsWriter::writeBlankLine()
{
    m_output_file.writeLine("");
}

void CMakeListsWriter::writeCMakeMinimumRequiredCommand(const std::string& version)
{
    m_output_file.write("cmake_minimum_required(VERSION ");
    m_output_file.write(version);
    m_output_file.writeLine(")");
}

void CMakeListsWriter::writeEndIfCommand()
{
    if (m_indentation.size() >= k_indentation.size())
    {
        m_indentation.resize(m_indentation.size() - k_indentation.size());
    }
    m_output_file.write(m_indentation);
    m_output_file.writeLine("endif()");
}

void CMakeListsWriter::writeIfCommand(const std::string& condition)
{
    m_output_file.write(m_indentation);
    m_output_file.write("if(");
    m_output_file.write(condition);
    m_output_file.writeLine(")");
    m_indentation += k_indentation;
}

void CMakeListsWriter::writeListAppendCommand(const std::string& variable_name,
    const std::vector<std::string>& values)
{
    WriteCommand(m_output_file, m_indentation, "list", "APPEND " + variable_name, values);
}

void CMakeListsWriter::writeProjectCommand(const std::string& project_name,
    const std::vector<std::string>& languages)
{
    m_output_file.write("project(");
    m_output_file.write(project_name);
    m_output_file.write(" LANGUAGES");
    for (const std::string& language : languages)
    {
        m_output_file.write(" ");
        m_output_file.write(language);
    }
    m_output_file.writeLine(")");
}

void CMakeListsWriter::writeSetCommand(const std::string& variable_name, const std::vector<std::string>& values)
{
    WriteCommand(m_output_file, m_indentation, "set", variable_name, values);
}

void CMakeListsWriter::writeSetTargetPropertiesCommand(const std::string& target_name,
    const std::string& property_name, const std::string& value)
{
    WriteCommand(m_output_file, m_indentation, "set_target_properties", target_name + " PROPERTIES",
        { property_name + " " + value });
}

void CMakeListsWriter::writeStringSwitchCommand(const std::string& variable, const std::string& selector,
    const std::vector<std::pair<std::string, std::string>>& cases)
{
    if (cases.empty())
    {
        return;
    }

    bool first = true;
    for (const std::pair<std::string, std::string>& one_case : cases)
    {
        m_output_file.write(first ? "if(" : "elseif(");
        m_output_file.write(selector);
        m_output_file.write(" STREQUAL \"");
        m_output_file.write(one_case.first);
        m_output_file.writeLine("\")");
        m_output_file.write(k_indentation);
        m_output_file.write("set(");
        m_output_file.write(variable);
        m_output_file.write(" \"");
        m_output_file.write(one_case.second);
        m_output_file.writeLine("\")");
        first = false;
    }
    m_output_file.writeLine("endif()");
}

void CMakeListsWriter::writeTargetIncludeDirectoriesCommand(const std::string& target_name,
    const std::string& scope, const std::vector<std::string>& directories)
{
    WriteCommand(m_output_file, m_indentation, "target_include_directories", target_name + " " + scope,
        directories);
}
