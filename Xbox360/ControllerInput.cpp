#include "ControllerInput.h"

#include <cstring>

namespace
{
    float normalizeStick(int16_t value, int16_t deadzone)
    {
        if (value > -deadzone && value < deadzone)
            return 0.0f;

        float normalized = static_cast<float>(value) / 32767.0f;
        if (normalized > 1.0f)
            normalized = 1.0f;
        if (normalized < -1.0f)
            normalized = -1.0f;
        return normalized;
    }
}

namespace Xbox360
{
    bool ControllerFrame::isDown(uint16_t buttonMask) const
    {
        return (buttons & buttonMask) != 0;
    }

    ControllerInput::ControllerInput()
    {
        std::memset(&m_frame, 0, sizeof(m_frame));
    }

    bool ControllerInput::poll(unsigned int userIndex)
    {
        INPUT_STATE state = {};
        if (userIndex >= 4 || XamInputGetState(userIndex, 0, &state) != ERROR_SUCCESS)
        {
            std::memset(&m_frame, 0, sizeof(m_frame));
            return false;
        }

        m_frame.connected = true;
        m_frame.buttons = state.gamepad.buttons;
        m_frame.leftTrigger = state.gamepad.left_trigger;
        m_frame.rightTrigger = state.gamepad.right_trigger;
        m_frame.leftX = normalizeStick(state.gamepad.thumb_lx, 7849);
        m_frame.leftY = normalizeStick(state.gamepad.thumb_ly, 7849);
        m_frame.rightX = normalizeStick(state.gamepad.thumb_rx, 8689);
        m_frame.rightY = normalizeStick(state.gamepad.thumb_ry, 8689);
        return true;
    }

    const ControllerFrame& ControllerInput::frame() const
    {
        return m_frame;
    }
}
