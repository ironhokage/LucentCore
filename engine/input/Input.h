#pragma once

#include <functional>
#include <vector>
#include "GLFW/glfw3.h"
#include "glm/glm.hpp"

namespace LucentCore
{
    class Input
    {
    public:
        enum class Key
        {
            Esc   = GLFW_KEY_ESCAPE,
            Space = GLFW_KEY_SPACE,
            Tab   = GLFW_KEY_TAB,

            MB_Left   = GLFW_MOUSE_BUTTON_LEFT,
            MB_Right  = GLFW_MOUSE_BUTTON_RIGHT,
            MB_Middle = GLFW_MOUSE_BUTTON_MIDDLE,
        };

        enum class KeyState
        {
            Release = GLFW_RELEASE,
            Press   = GLFW_PRESS,
            Repeat  = GLFW_REPEAT,
        };

        using KeyHandler   = std::function<void(Key, KeyState)>;
        using MouseHandler = std::function<void(glm::vec2)>;

        void SetKeyHandler(KeyHandler h)     { m_OnKey   = std::move(h); }
        void SetMouseHandler(MouseHandler h) { m_OnMouse = std::move(h); }

        // Called by the GLFW callbacks
        void OnKeyEvent(Key key, KeyState state);
        void OnMouseEvent(glm::vec2 pos) const;

        void Update();

    private:
        struct ActiveKey
        {
            Key      key;
            KeyState state;
        };

        std::vector<ActiveKey> m_ActiveKeys;
        KeyHandler   m_OnKey;
        MouseHandler m_OnMouse;
    };
}