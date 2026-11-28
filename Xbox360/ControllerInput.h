#ifndef XBOX360_CONTROLLER_INPUT_H
#define XBOX360_CONTROLLER_INPUT_H

#include <XInput.h>

namespace Xbox360
{
    struct ControllerFrame
    {
        bool connected;
        WORD buttons;
        BYTE leftTrigger;
        BYTE rightTrigger;
        float leftX;
        float leftY;
        float rightX;
        float rightY;

        bool isDown(WORD buttonMask) const;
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
