#ifndef XBOX360_CONTROLLER_INPUT_H
#define XBOX360_CONTROLLER_INPUT_H

#include "xsdk/kernel.h"

namespace Xbox360
{
    struct ControllerFrame
    {
        bool connected;
        uint16_t buttons;
        uint8_t leftTrigger;
        uint8_t rightTrigger;
        float leftX;
        float leftY;
        float rightX;
        float rightY;

        bool isDown(uint16_t buttonMask) const;
    };

    class ControllerInput
    {
    public:
        ControllerInput();

        bool poll(unsigned int userIndex);
        const ControllerFrame& frame() const;

    private:
        ControllerFrame m_frame;
    };
}

#endif
