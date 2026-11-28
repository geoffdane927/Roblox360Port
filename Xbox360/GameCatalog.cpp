#include "GameCatalog.h"

#include <cstdio>
#include <cstring>

namespace
{
    std::string trim(const std::string& value)
    {
        const std::string::size_type first = value.find_first_not_of(" \t\r\n");
        if (first == std::string::npos)
            return std::string();

        const std::string::size_type last = value.find_last_not_of(" \t\r\n");
        return value.substr(first, last - first + 1);
    }

    std::string lineError(unsigned int lineNumber)
    {
        char message[96];
        std::snprintf(message, sizeof(message), "Invalid Games/games.txt entry on line %u", lineNumber);
        return std::string(message);
    }

    bool validPlaceFilename(const std::string& filename)
    {
        if (filename.empty() || filename.size() > 120 || filename.find("..") != std::string::npos)
            return false;

        for (std::string::size_type i = 0; i < filename.size(); ++i)
        {
            const char c = filename[i];
            const bool valid = (c >= 'a' && c <= 'z') ||
                (c >= 'A' && c <= 'Z') ||
                (c >= '0' && c <= '9') ||
                c == '_' || c == '-' || c == '.';

            if (!valid)
                return false;
        }

        const std::string::size_type dot = filename.find_last_of('.');
        if (dot == std::string::npos)
            return false;

        std::string extension = filename.substr(dot);
        for (std::string::size_type i = 0; i < extension.size(); ++i)
        {
            if (extension[i] >= 'A' && extension[i] <= 'Z')
                extension[i] = static_cast<char>(extension[i] - 'A' + 'a');
        }

        return extension == ".rbxl" || extension == ".rbxlx";
    }

    bool splitEntry(const std::string& line, Xbox360::GameEntry& entry)
    {
        const std::string::size_type first = line.find('|');
        if (first == std::string::npos)
            return false;

        const std::string::size_type second = line.find('|', first + 1);
        if (second == std::string::npos || line.find('|', second + 1) != std::string::npos)
            return false;

        entry.id = trim(line.substr(0, first));
        entry.title = trim(line.substr(first + 1, second - first - 1));
        const std::string filename = trim(line.substr(second + 1));

        if (entry.id.empty() || entry.title.empty() || !validPlaceFilename(filename))
            return false;

        entry.contentPath = "game:/Games/" + filename;
        return true;
    }
}

namespace Xbox360
{
    bool GameCatalog::load(const std::string& manifestPath)
    {
        clear();

        FILE* input = std::fopen(manifestPath.c_str(), "rb");
        if (!input)
        {
            m_lastError = "Cannot open game:/Games/games.txt";
            return false;
        }

        char buffer[512];
        unsigned int lineNumber = 0;
        bool success = true;

        while (std::fgets(buffer, sizeof(buffer), input))
        {
            ++lineNumber;
            const std::size_t length = std::strlen(buffer);
            if (length > 0 && buffer[length - 1] != '\n' && !std::feof(input))
            {
                m_lastError = lineError(lineNumber) + ": line too long";
                success = false;
                break;
            }

            std::string line = trim(std::string(buffer));
            if (line.empty() || line[0] == '#')
                continue;

            GameEntry entry;
            if (!splitEntry(line, entry))
            {
                m_lastError = lineError(lineNumber);
                success = false;
                break;
            }

            m_entries.push_back(entry);
        }

        if (std::ferror(input))
        {
            m_lastError = "Error reading game:/Games/games.txt";
            success = false;
        }

        std::fclose(input);

        if (!success)
        {
            m_entries.clear();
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
