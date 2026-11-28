#ifndef XBOX360_USER_INPUT_H
#define XBOX360_USER_INPUT_H

#include "ControllerInput.h"

#include "util/UserInputBase.h"

namespace Xbox360
{
    class XboxUserInput : public RBX::UserInputBase
    {
    public:
        XboxUserInput();

        bool update(unsigned int userIndex);

        virtual G3D::Vector2 getCursorPosition();
        virtual void setWrapMode(WrapMode wrapMode);
        virtual WrapMode getWrapMode() const;
        virtual void centerCursor();
        virtual bool keyDown(SDLKey key) const;
        virtual void setKeyState(SDLKey key, bool down);

    private:
        ControllerInput m_controller;
        WrapMode m_wrapMode;
    };
}

#endif
