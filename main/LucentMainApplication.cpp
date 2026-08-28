//
// Created by Ababei Tudor Alexandru on 28.08.2026.
//

#include "LucentMainApplication.h"

namespace LucentCore
{
    windowMaker* CreateGLFWindow() {
        return new LucentMainApplication{};
    }

    LucentMainApplication::~LucentMainApplication() {
    }

    void LucentMainApplication::KeyEvent(Key key, KeyState state) {
    }

    void LucentMainApplication::MouseEvent(glm::vec2 pos) {
    }

    bool LucentMainApplication::Initialize() {
    }

    void LucentMainApplication::Update(float deltaTime) {
    }

    void LucentMainApplication::Draw() {
    }
} // LucentCore