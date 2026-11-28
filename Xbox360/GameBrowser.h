#ifndef XBOX360_GAME_BROWSER_H
#define XBOX360_GAME_BROWSER_H

#include "ControllerInput.h"
#include "GameCatalog.h"

namespace Xbox360
{
    class GameBrowser
    {
    public:
        GameBrowser();

        bool load(const std::string& directoryPath);
        bool update(const ControllerFrame& input);

        void moveSelection(int amount);
        const GameEntry* selected() const;
        unsigned int selectionIndex() const;
        const GameCatalog& catalog() const;

    private:
        GameCatalog m_catalog;
        unsigned int m_selection;
        bool m_previousUp;
        bool m_previousDown;
        bool m_previousConfirm;
    };
}

#endif
