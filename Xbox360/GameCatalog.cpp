#include "GameCatalog.h"

#include <algorithm>
#include <cctype>
#include <cstdio>
#include <dirent.h>
#include <sys/stat.h>

namespace
{
    bool validPlaceFilename(const std::string& filename)
    {
        if (filename.empty() || filename.size() > 120 ||
            filename[0] == '.' || filename.find("..") != std::string::npos)
            return false;

        for (std::string::size_type i = 0; i < filename.size(); ++i)
        {
            const unsigned char c = static_cast<unsigned char>(filename[i]);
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
            extension[i] = static_cast<char>(std::tolower(static_cast<unsigned char>(extension[i])));

        return extension == ".rbxl" || extension == ".rbxlx";
    }

    std::string displayTitle(const std::string& filename)
    {
        const std::string::size_type dot = filename.find_last_of('.');
        std::string title = filename.substr(0, dot);
        for (std::string::size_type i = 0; i < title.size(); ++i)
        {
            if (title[i] == '_' || title[i] == '-')
                title[i] = ' ';
        }
        return title;
    }

    bool filenameLess(const Xbox360::GameEntry& left, const Xbox360::GameEntry& right)
    {
        const std::string& a = left.id;
        const std::string& b = right.id;
        const std::string::size_type count = a.size() < b.size() ? a.size() : b.size();
        for (std::string::size_type i = 0; i < count; ++i)
        {
            const unsigned char ac = static_cast<unsigned char>(a[i]);
            const unsigned char bc = static_cast<unsigned char>(b[i]);
            const int al = std::tolower(ac);
            const int bl = std::tolower(bc);
            if (al != bl)
                return al < bl;
        }
        return a.size() < b.size();
    }
}

namespace Xbox360
{
    bool GameCatalog::load(const std::string& directoryPath)
    {
        clear();

        DIR* directory = opendir(directoryPath.c_str());
        if (!directory)
        {
            m_lastError = "Cannot open game:/Games/";
            return false;
        }

        struct dirent* item = NULL;
        while ((item = readdir(directory)) != NULL)
        {
            const std::string filename(item->d_name);
            if (!validPlaceFilename(filename))
                continue;

            const std::string fullPath = directoryPath + "/" + filename;
            struct stat info;
            if (stat(fullPath.c_str(), &info) != 0 || !S_ISREG(info.st_mode))
                continue;

            GameEntry entry;
            entry.id = filename;
            entry.title = displayTitle(filename);
            entry.contentPath = "game:/Games/" + filename;
            m_entries.push_back(entry);
        }

        closedir(directory);
        std::sort(m_entries.begin(), m_entries.end(), filenameLess);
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
