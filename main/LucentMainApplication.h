//
// Created by Ababei Tudor Alexandru on 28.08.2026.
//

#pragma once
#include "windowMaker.h"

namespace LucentCore {

    class LucentMainApplication final : public windowMaker
    {
    public:

        LucentMainApplication() = default;
        ~LucentMainApplication() override;

        void KeyEvent(Input::Key key, Input::KeyState state);

        void MouseEvent(glm::vec2 pos);

        bool Initialize() override;

        void Update(float deltaTime) override;

        void Draw() override;
    };

} // LucentCore


