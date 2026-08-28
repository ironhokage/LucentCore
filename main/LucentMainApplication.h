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
        virtual ~LucentMainApplication();

        void KeyEvent(Key key, KeyState state) override;

        void MouseEvent(glm::vec2 pos) override;

        bool Initialize() override;

        void Update(float deltaTime) override;

        void Draw() override;
    };

} // LucentCore


