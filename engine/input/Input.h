#pragma once

#include <functional>
#include <vector>
#include "GLFW/glfw3.h"
#include "glm/glm.hpp"
#include "FlagEnum.h"

namespace LucentCore
{
    struct MouseState 
    {
        glm::float32        PosX   = -1;
        glm::float32        PosY   = -1;
        glm::float32        WheelDelta = 0;
    };

    class Input
    {
    public:
        enum class Key
        {

            MB_Left   = GLFW_MOUSE_BUTTON_LEFT,
            MB_Right  = GLFW_MOUSE_BUTTON_RIGHT,
            MB_Middle = GLFW_MOUSE_BUTTON_MIDDLE,

            Esc   = GLFW_KEY_ESCAPE,
            Space = GLFW_KEY_SPACE,
            Tab   = GLFW_KEY_TAB,

            KB_Left = GLFW_KEY_A,
            KB_Right = GLFW_KEY_D,
            KB_Forward = GLFW_KEY_W,
            KB_Backward = GLFW_KEY_S,

            KB_Up = GLFW_KEY_Q,
            KB_Down = GLFW_KEY_E,

            KB_ShiftDown = GLFW_KEY_LEFT_SHIFT,
            KB_ControlDown = GLFW_KEY_LEFT_CONTROL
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
        const MouseState& GetMouseState();

        void Update();
        bool IsKeyDown(Key Key) const;

    private:
        struct ActiveKey
        {
            Key      key;
            KeyState state;
        };

        MouseState            m_MouseState;
        std::vector<ActiveKey> m_ActiveKeys;
        KeyHandler   m_OnKey;
        MouseHandler m_OnMouse;
    };
}