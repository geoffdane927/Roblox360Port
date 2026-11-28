#include "GameBrowser.h"

namespace Xbox360
{
    GameBrowser::GameBrowser()
        : m_selection(0),
          m_previousUp(false),
          m_previousDown(false),
          m_previousConfirm(false)
    {
    }

    bool GameBrowser::load(const std::string& catalogPath)
    {
        m_selection = 0;
        m_previousUp = false;
        m_previousDown = false;
        m_previousConfirm = false;
        return m_catalog.load(catalogPath);
    }

    bool GameBrowser::update(const ControllerFrame& input)
    {
        if (!input.connected)
        {
            m_previousUp = false;
            m_previousDown = false;
            m_previousConfirm = false;
            return false;
        }

        const bool up = input.isDown(INPUT_GAMEPAD_DPAD_UP) || input.leftY > 0.55f;
        const bool down = input.isDown(INPUT_GAMEPAD_DPAD_DOWN) || input.leftY < -0.55f;
        const bool confirm = input.isDown(INPUT_GAMEPAD_A);

        if (up && !m_previousUp)
            moveSelection(-1);
        else if (down && !m_previousDown)
            moveSelection(1);

        const bool accepted = confirm && !m_previousConfirm && selected() != NULL;

        m_previousUp = up;
        m_previousDown = down;
        m_previousConfirm = confirm;
        return accepted;
    }

    void GameBrowser::moveSelection(int amount)
    {
        const unsigned int count = static_cast<unsigned int>(m_catalog.entries().size());
        if (count == 0)
        {
            m_selection = 0;
            return;
        }

        int next = static_cast<int>(m_selection) + amount;
        while (next < 0)
            next += static_cast<int>(count);
        while (next >= static_cast<int>(count))
            next -= static_cast<int>(count);

        m_selection = static_cast<unsigned int>(next);
    }

    const GameEntry* GameBrowser::selected() const
    {
        const std::vector<GameEntry>& entries = m_catalog.entries();
        if (entries.empty() || m_selection >= entries.size())
            return NULL;

        return &entries[m_selection];
    }

    unsigned int GameBrowser::selectionIndex() const
    {
        return m_selection;
    }

    const GameCatalog& GameBrowser::catalog() const
    {
        return m_catalog;
    }
}
