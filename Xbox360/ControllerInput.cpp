#include "ControllerInput.h"

#include <cstring>

namespace
{
    float normalizeStick(SHORT value, SHORT deadzone)
    {
        if (value > -deadzone && value < deadzone)
            return 0.0f;

        return static_cast<float>(value) / 32767.0f;
    }
}

namespace Xbox360
{
    bool ControllerFrame::isDown(WORD buttonMask) const
    {
        return (buttons & buttonMask) != 0;
    }

    ControllerInput::ControllerInput()
    {
        std::memset(&m_frame, 0, sizeof(m_frame));
    }

    bool ControllerInput::poll(unsigned int userIndex)
    {
        XINPUT_STATE state;
        std::memset(&state, 0, sizeof(state));

        if (XInputGetState(userIndex, &state) != ERROR_SUCCESS)
        {
            std::memset(&m_frame, 0, sizeof(m_frame));
            return false;
        }

        m_frame.connected = true;
        m_frame.buttons = state.Gamepad.wButtons;
        m_frame.leftTrigger = state.Gamepad.bLeftTrigger;
        m_frame.rightTrigger = state.Gamepad.bRightTrigger;
        m_frame.leftX = normalizeStick(
            state.Gamepad.sThumbLX, XINPUT_GAMEPAD_LEFT_THUMB_DEADZONE);
        m_frame.leftY = normalizeStick(
            state.Gamepad.sThumbLY, XINPUT_GAMEPAD_LEFT_THUMB_DEADZONE);
        m_frame.rightX = normalizeStick(
            state.Gamepad.sThumbRX, XINPUT_GAMEPAD_RIGHT_THUMB_DEADZONE);
        m_frame.rightY = normalizeStick(
            state.Gamepad.sThumbRY, XINPUT_GAMEPAD_RIGHT_THUMB_DEADZONE);

        return true;
    }

    const ControllerFrame& ControllerInput::frame() const
    {
        return m_frame;
    }
}
