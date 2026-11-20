#pragma once

#include <functional>
#include <vector>
#include "GLFW/glfw3.h"
#include "glm/glm.hpp"
#include "FlagEnum.h"

namespace LucentCore
{
    /** Cursor position and scroll-wheel movement reported by the window system. */
    struct MouseState 
    {
        /** Cursor x coordinate; initialized to -1 until received. */
        glm::float32        PosX   = -1;
        /** Cursor y coordinate; initialized to -1 until received. */
        glm::float32        PosY   = -1;
        /** Reserved for wheel input; currently remains zero. */
        glm::float32        WheelDelta = 0;
    };

    /** Stores input state and dispatches key and mouse callbacks. */
    class Input
    {
    public:
        /** Keyboard and mouse buttons recognized by the application. */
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

        /** State transitions reported for a key or mouse button. */
        enum class KeyState
        {
            Release = GLFW_RELEASE,
            Press   = GLFW_PRESS,
            Repeat  = GLFW_REPEAT,
        };

        /** Callback invoked during Update for active key events. */
        using KeyHandler   = std::function<void(Key, KeyState)>;
        /** Callback invoked when cursor position changes. */
        using MouseHandler = std::function<void(glm::vec2)>;

        /** Replaces the callback used to report key state changes. */
        void SetKeyHandler(KeyHandler h)     { m_OnKey   = std::move(h); }
        /** Replaces the callback used to report cursor movement. */
        void SetMouseHandler(MouseHandler h) { m_OnMouse = std::move(h); }

        // Called by the GLFW callbacks
        /** Records a key transition for dispatch on the next Update call. */
        void OnKeyEvent(Key key, KeyState state);
        /** Records a cursor position and immediately dispatches the mouse handler. */
        void OnMouseEvent(glm::vec2 pos);
        /** @return The latest cursor position and wheel state. */
        const MouseState& GetMouseState();

        /** Dispatches queued key events and advances pressed keys to Repeat. */
        void Update();
        /** @return True while the key is pressed or repeating. */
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