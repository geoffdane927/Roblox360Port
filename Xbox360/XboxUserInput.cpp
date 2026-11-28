#include "XboxUserInput.h"

namespace Xbox360
{
    XboxUserInput::XboxUserInput()
        : m_wrapMode(RBX::UserInputBase::WRAP_AUTO)
    {
    }

    bool XboxUserInput::update(unsigned int userIndex)
    {
        return m_controller.poll(userIndex);
    }

    G3D::Vector2 XboxUserInput::getCursorPosition()
    {
        return G3D::Vector2(0.0f, 0.0f);
    }

    void XboxUserInput::setWrapMode(WrapMode wrapMode)
    {
        m_wrapMode = wrapMode;
    }

    RBX::UserInputBase::WrapMode XboxUserInput::getWrapMode() const
    {
        return m_wrapMode;
    }

    void XboxUserInput::centerCursor()
    {
    }

    bool XboxUserInput::keyDown(SDLKey key) const
    {
        const ControllerFrame& input = m_controller.frame();

        if (!input.connected)
            return false;

        switch (key)
        {
        case SDLK_SPACE:
            return input.isDown(XINPUT_GAMEPAD_A);
        case SDLK_1:
            return input.isDown(XINPUT_GAMEPAD_X);
        case SDLK_2:
            return input.isDown(XINPUT_GAMEPAD_Y);
        case SDLK_3:
            return input.isDown(XINPUT_GAMEPAD_B);
        case SDLK_4:
            return input.isDown(XINPUT_GAMEPAD_A);
        case SDLK_w:
            return input.leftY > 0.35f;
        case SDLK_s:
            return input.leftY < -0.35f;
        case SDLK_a:
            return input.leftX < -0.35f;
        case SDLK_d:
            return input.leftX > 0.35f;
        case SDLK_UP:
            return input.isDown(XINPUT_GAMEPAD_DPAD_UP) || input.rightY > 0.35f;
        case SDLK_DOWN:
            return input.isDown(XINPUT_GAMEPAD_DPAD_DOWN) || input.rightY < -0.35f;
        case SDLK_LEFT:
            return input.isDown(XINPUT_GAMEPAD_DPAD_LEFT) || input.rightX < -0.35f;
        case SDLK_RIGHT:
            return input.isDown(XINPUT_GAMEPAD_DPAD_RIGHT) || input.rightX > 0.35f;
        case SDLK_LSHIFT:
            return input.isDown(XINPUT_GAMEPAD_LEFT_SHOULDER);
        case SDLK_RSHIFT:
            return input.isDown(XINPUT_GAMEPAD_RIGHT_SHOULDER);
        case SDLK_LCTRL:
            return input.leftTrigger > 30;
        case SDLK_RCTRL:
            return input.rightTrigger > 30;
        case SDLK_RETURN:
            return input.isDown(XINPUT_GAMEPAD_START);
        case SDLK_ESCAPE:
            return input.isDown(XINPUT_GAMEPAD_BACK);
        default:
            return false;
        }
    }

    void XboxUserInput::setKeyState(SDLKey key, bool down)
    {
        (void)key;
        (void)down;
    }
}
