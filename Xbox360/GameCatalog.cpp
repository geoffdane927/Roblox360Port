#include "GameCatalog.h"

#include <fstream>
#include <sstream>

namespace
{
    std::string trim(const std::string& value)
    {
        std::string::size_type first = value.find_first_not_of(" \t\r\n");
        if (first == std::string::npos)
            return std::string();

        std::string::size_type last = value.find_last_not_of(" \t\r\n");
        return value.substr(first, last - first + 1);
    }

    std::string numberToString(unsigned int value)
    {
        std::ostringstream output;
        output << value;
        return output.str();
    }

    bool splitEntry(const std::string& line, Xbox360::GameEntry& entry)
    {
        std::string::size_type first = line.find('|');
        if (first == std::string::npos)
            return false;

        std::string::size_type second = line.find('|', first + 1);
        if (second == std::string::npos)
            return false;

        if (line.find('|', second + 1) != std::string::npos)
            return false;

        entry.id = trim(line.substr(0, first));
        entry.title = trim(line.substr(first + 1, second - first - 1));
        entry.contentPath = trim(line.substr(second + 1));

        return !entry.id.empty() &&
               !entry.title.empty() &&
               !entry.contentPath.empty();
    }
}

namespace Xbox360
{
    bool GameCatalog::load(const std::string& filePath)
    {
        clear();

        std::ifstream input(filePath.c_str());
        if (!input.is_open())
        {
            m_lastError = "Unable to open game catalog: " + filePath;
            return false;
        }

        std::string line;
        unsigned int lineNumber = 0;

        while (std::getline(input, line))
        {
            ++lineNumber;
            std::string cleaned = trim(line);

            if (cleaned.empty() || cleaned[0] == '#')
                continue;

            GameEntry entry;
            if (!splitEntry(cleaned, entry))
            {
                m_entries.clear();
                m_lastError = "Invalid game catalog entry at line " +
                    numberToString(lineNumber);
                return false;
            }

            m_entries.push_back(entry);
        }

        if (input.bad())
        {
            m_entries.clear();
            m_lastError = "Error while reading game catalog: " + filePath;
            return false;
        }

        m_lastError.clear();
        return true;
    }

    void GameCatalog::clear()
    {
        m_entries.clear();
        m_lastError.clear();
    }

    const std::vector<GameEntry>& GameCatalog::entries() const
    {
        return m_entries;
    }

    const std::string& GameCatalog::lastError() const
    {
        return m_lastError;
    }
}
