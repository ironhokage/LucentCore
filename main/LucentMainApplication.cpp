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

    bool LucentMainApplication::Initialize() {
        try
        {
            return true;
        }
        catch (...) {
            return false;
        }
    }
    void LucentMainApplication::Update(float deltaTime) {

        m_LastUpdate = TClock::now();
        
        const auto  time = TClock::now();
        const float dt   = std::chrono::duration_cast<TSeconds>(time - m_LastUpdate).count();
        m_LastUpdate     = time;
    }

    void LucentMainApplication::KeyEvent(Input::Key key, Input::KeyState state){
    }
    void LucentMainApplication::MouseEvent(glm::vec2 pos) {
    }

} // LucentCore