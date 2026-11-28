#include "SplitScreenLayout.h"

namespace Xbox360
{
    unsigned int buildSplitScreenLayout(
        unsigned int playerCount,
        uint32_t screenWidth,
        uint32_t screenHeight,
        Viewport output[4])
    {
        if (!output || screenWidth == 0 || screenHeight == 0 || playerCount == 0)
            return 0;

        if (playerCount > 4)
            playerCount = 4;

        const uint32_t halfWidth = screenWidth / 2;
        const uint32_t halfHeight = screenHeight / 2;

        output[0].x = 0;
        output[0].y = 0;
        output[0].width = playerCount == 1 ? screenWidth :
            (playerCount == 2 ? screenWidth : halfWidth);
        output[0].height = playerCount <= 2 ? screenHeight : halfHeight;

        if (playerCount >= 2)
        {
            output[1].x = playerCount == 2 ? 0 : halfWidth;
            output[1].y = playerCount == 2 ? halfHeight : 0;
            output[1].width = playerCount == 2 ? screenWidth : screenWidth - halfWidth;
            output[1].height = playerCount == 2 ? screenHeight - halfHeight : halfHeight;
        }

        if (playerCount >= 3)
        {
            output[2].x = 0;
            output[2].y = halfHeight;
            output[2].width = halfWidth;
            output[2].height = screenHeight - halfHeight;
        }

        if (playerCount >= 4)
        {
            output[3].x = halfWidth;
            output[3].y = halfHeight;
            output[3].width = screenWidth - halfWidth;
            output[3].height = screenHeight - halfHeight;
        }

        return playerCount;
    }
}
