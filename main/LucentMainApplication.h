//
// Created by Ababei Tudor Alexandru on 28.08.2026.
//

#pragma once
#include <chrono>
#include "Window.h"

namespace LucentCore {

    class LucentMainApplication final : public Window
    {
    public:

        LucentMainApplication() = default;
        ~LucentMainApplication() override;

        void KeyEvent(Input::Key key, Input::KeyState state);

        void MouseEvent(glm::vec2 pos);

        bool Initialize() override;
        void Update(float deltaTime);

        using TClock   = std::chrono::high_resolution_clock;
        using TSeconds = std::chrono::duration<float>;

        TClock::time_point m_LastUpdate = {};
    };

} // LucentCore


