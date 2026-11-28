#include <cstdio>
#include <cstring>
#include <string>
#include <vector>

#include "ControllerInput.h"
#include "GameBrowser.h"

#include "xsdk/gpu.h"
#include "xsdk/kernel.h"
#include "xsdk/log.h"
#include "xsdk/present.h"
#include "xsdk/splash.h"
#include "xsdk/text.h"

namespace
{
    enum
    {
        DISPLAY_BUFFERS = 2,
        SWAP_INTERVAL = 1,
        FRAME_TIMEOUT_MS = 5000,
        CLEAR_ARGB = 0xFF101820,
        WHITE_ARGB = 0xFFF0F4F8,
        SELECTED_ARGB = 0xFFFFD166,
        MUTED_ARGB = 0xFF9AA8B5,
        ERROR_ARGB = 0xFFFF7777,
        VISIBLE_ROWS = 18,
        FIRST_ROW_Y = 170,
        ROW_HEIGHT = 25,
    };

    bool fileExists(const std::string& path)
    {
        FILE* file = std::fopen(path.c_str(), "rb");
        if (!file)
            return false;

        std::fclose(file);
        return true;
    }

    void drawBrowser(
        const Xbox360::GameBrowser& browser,
        const std::string& status,
        uint32_t statusColor,
        uint32_t width,
        uint32_t height)
    {
        (void)height;
        const std::vector<Xbox360::GameEntry>& entries = browser.catalog().entries();

        xsdk_gpu_set_target(width, height);
        xsdk_text_draw(64, 54, 2, WHITE_ARGB, "ROBLOX 2007 - XBOX 360");
        xsdk_text_draw(64, 112, 1, MUTED_ARGB, "GAME BROWSER");
        xsdk_text_draw(64, 140, 1, MUTED_ARGB, "Games are read from game:/Games/games.txt");

        if (entries.empty())
        {
            xsdk_text_draw(80, FIRST_ROW_Y, 1, ERROR_ARGB, "No games are listed.");
            xsdk_text_draw(80, FIRST_ROW_Y + ROW_HEIGHT, 1, WHITE_ARGB,
                "Add entries to Games/games.txt and place the .rbxl files in Games/.");
        }
        else
        {
            unsigned int first = 0;
            if (browser.selectionIndex() > VISIBLE_ROWS / 2)
                first = browser.selectionIndex() - VISIBLE_ROWS / 2;
            if (first + VISIBLE_ROWS > entries.size() && entries.size() > VISIBLE_ROWS)
                first = static_cast<unsigned int>(entries.size()) - VISIBLE_ROWS;

            const unsigned int end = first + VISIBLE_ROWS < entries.size()
                ? first + VISIBLE_ROWS
                : static_cast<unsigned int>(entries.size());

            for (unsigned int i = first; i < end; ++i)
            {
                char line[256];
                const bool selected = i == browser.selectionIndex();
                std::snprintf(line, sizeof(line), "%s %s  [%s]",
                    selected ? ">" : " ",
                    entries[i].title.c_str(),
                    entries[i].contentPath.substr(12).c_str());
                xsdk_text_draw(80, FIRST_ROW_Y + static_cast<int32_t>(i - first) * ROW_HEIGHT,
                    1, selected ? SELECTED_ARGB : WHITE_ARGB, line);
            }
        }

        xsdk_text_draw(64, 635, 1, statusColor, status.c_str());
        xsdk_text_draw(64, 670, 1, MUTED_ARGB, "D-Pad / Left Stick: Select    A: Open    B: Clear    Back: Exit");
    }

    void runBrowser()
    {
        Xbox360::GameBrowser browser;
        Xbox360::ControllerInput controller;

        if (!browser.load("game:/Games/games.txt"))
            xsdk_log_write("browser: %s", browser.catalog().lastError().c_str());
        else
            xsdk_log_write("browser: loaded %u game entries",
                static_cast<unsigned>(browser.catalog().entries().size()));

        std::string status = "Select a place file. A checks that the file exists.";
        uint32_t statusColor = MUTED_ARGB;
        bool previousB = false;
        uint32_t width = 0;
        uint32_t height = 0;

        NTSTATUS result = xsdk_gpu_open();
        if (!NT_SUCCESS(result))
        {
            xsdk_log_write("browser: xsdk_gpu_open failed: 0x%08X", static_cast<unsigned>(result));
            return;
        }

        result = xsdk_text_open();
        if (!NT_SUCCESS(result))
        {
            xsdk_log_write("browser: xsdk_text_open failed: 0x%08X", static_cast<unsigned>(result));
            xsdk_gpu_close();
            return;
        }

        result = xsdk_present_open(XSDK_DISPLAY_720P, DISPLAY_BUFFERS, SWAP_INTERVAL, &width, &height);
        if (!NT_SUCCESS(result))
        {
            xsdk_log_write("browser: xsdk_present_open failed: 0x%08X", static_cast<unsigned>(result));
            xsdk_text_close();
            xsdk_gpu_close();
            return;
        }

        // Establish a known background before the first text frame.
        uint32_t address = 0;
        result = xsdk_present_begin(&address, FRAME_TIMEOUT_MS);
        if (NT_SUCCESS(result))
        {
            xsdk_gpu_set_target(width, height);
            xsdk_gpu_resolve(address, width, height, CLEAR_ARGB);
            xsdk_present_end();
        }

        while (NT_SUCCESS(result))
        {
            controller.poll(0);
            const Xbox360::ControllerFrame& input = controller.frame();

            if (input.isDown(INPUT_GAMEPAD_BACK))
                break;

            if (browser.update(input))
            {
                const Xbox360::GameEntry* entry = browser.selected();
                if (entry && fileExists(entry->contentPath))
                {
                    status = "Found place file: " + entry->contentPath +
                        " (engine place loading is the next porting step)";
                    statusColor = SELECTED_ARGB;
                    xsdk_log_write("browser: selected %s", entry->contentPath.c_str());
                }
                else if (entry)
                {
                    status = "File not found: " + entry->contentPath;
                    statusColor = ERROR_ARGB;
                    xsdk_log_write("browser: missing %s", entry->contentPath.c_str());
                }
            }

            const bool b = input.isDown(INPUT_GAMEPAD_B);
            if (b && !previousB)
            {
                status = "Select a place file. A checks that the file exists.";
                statusColor = MUTED_ARGB;
            }
            previousB = b;

            result = xsdk_present_begin(&address, FRAME_TIMEOUT_MS);
            if (!NT_SUCCESS(result))
            {
                xsdk_log_write("browser: xsdk_present_begin failed: 0x%08X",
                    static_cast<unsigned>(result));
                break;
            }

            drawBrowser(browser, status, statusColor, width, height);
            xsdk_gpu_resolve(address, width, height, CLEAR_ARGB);
            xsdk_present_end();
        }

        xsdk_present_close();
        xsdk_text_close();
        const NTSTATUS closeResult = xsdk_gpu_close();
        if (!NT_SUCCESS(closeResult))
            xsdk_log_write("browser: xsdk_gpu_close failed: 0x%08X", static_cast<unsigned>(closeResult));
    }
}

int main()
{
    xsdk_log_write("Roblox 2007 Xbox 360 browser starting");
    const NTSTATUS splash = xsdk_splash_show(1000);
    if (!NT_SUCCESS(splash))
        xsdk_log_write("browser: splash failed: 0x%08X", static_cast<unsigned>(splash));

    runBrowser();
    xsdk_log_write("Roblox 2007 Xbox 360 browser exiting");
    return 0;
}
