#pragma once

#include "glm/glm.hpp"

namespace LucentCore
{
    class Camera 
    {
public:
        void Update();
        
        void SetRotation(float Yaw, float Pitch);
        void SetLookAt(const glm::vec3& LookAt);

        void SetMoveSpeed(float MoveSpeed) { m_fMoveSpeed = MoveSpeed; }
        void SetRotationSpeed(float RotationSpeed) { m_fRotationSpeed = RotationSpeed; }
        void SetPos(const glm::vec3& Pos) { m_Pos = Pos; }

private:
        glm::vec3 m_Pos;
        float    m_fRotationSpeed = 0.01f;
        float    m_fMoveSpeed     = 1.f;
        float    m_fCurrentSpeed  = 0.f;
    };
}