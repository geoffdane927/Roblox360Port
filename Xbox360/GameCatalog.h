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
        // Resolved path under game:/Games/. The manifest cannot supply an arbitrary path.
        std::string contentPath;
    };

    class GameCatalog
    {
    public:
        bool load(const std::string& manifestPath);
        void clear();

        const std::vector<GameEntry>& entries() const;
        const std::string& lastError() const;

    private:
        std::vector<GameEntry> m_entries;
        std::string m_lastError;
    };
}

#endif
