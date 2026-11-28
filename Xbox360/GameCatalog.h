#ifndef XBOX360_GAME_CATALOG_H
#define XBOX360_GAME_CATALOG_H

#include <string>
#include <vector>

namespace Xbox360
{
    struct GameEntry
    {
        std::string id;
        std::string title;
        // Resolved path under game:/Games/. Only a filename is accepted.
        std::string contentPath;
    };

    class GameCatalog
    {
    public:
        // Scans one directory for regular .rbxl and .rbxlx files.
        bool load(const std::string& directoryPath);
        void clear();

        const std::vector<GameEntry>& entries() const;
        const std::string& lastError() const;

    private:
        std::vector<GameEntry> m_entries;
        std::string m_lastError;
    };
}

#endif
