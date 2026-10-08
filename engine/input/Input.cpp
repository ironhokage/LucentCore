#include "Input.h"

namespace LucentCore
{
    void Input::OnKeyEvent(Key key, KeyState state)
    {
        for (ActiveKey& active : m_ActiveKeys)
        {
            if (active.key == key)
            {
                if (state == KeyState::Release)
                    active.state = state;
                return;
            }
        }
        m_ActiveKeys.push_back({key, state});
    }

    void Input::OnMouseEvent(glm::vec2 pos) const
    {
        if (m_OnMouse)
            m_OnMouse(pos);
    }

    void Input::Update()
    {
        for (auto it = m_ActiveKeys.begin(); it != m_ActiveKeys.end();)
        {
            if (m_OnKey)
                m_OnKey(it->key, it->state);

            switch (it->state)
            {
            case KeyState::Release: it = m_ActiveKeys.erase(it); break;
            case KeyState::Press:   it->state = KeyState::Repeat; ++it; break;
            case KeyState::Repeat:  ++it; break;
            }
        }
    }
}