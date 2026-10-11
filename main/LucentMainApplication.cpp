//
// Created by Ababei Tudor Alexandru on 28.08.2026.
//

#include "LucentMainApplication.h"

namespace LucentCore
{
    Window* CreateGLFWindow() {
        return new LucentMainApplication{};
    }

    LucentMainApplication::~LucentMainApplication() {
    }

    void LucentMainApplication::KeyEvent(Input::Key key, Input::KeyState state){
    }
    void LucentMainApplication::MouseEvent(glm::vec2 pos) {
    }
    bool LucentMainApplication::Initialize() {
        try
        {
            return true;
        }
        catch (...) {
            return false;
        }
    }

} // LucentCore