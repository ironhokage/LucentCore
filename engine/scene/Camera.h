#pragma once

#include "glm/glm.hpp"
#include <glm/gtc/constants.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include "GraphicsTypes.h"
#include "Input.h"

namespace LucentCore
{
    class Camera 
    {
public:

        struct ProjectionAttribs
        {
            glm::float32           NearClipPlane = 1.f;
            glm::float32           FarClipPlane  = 1000.f;
            glm::float32           AspectRatio   = 1.f;
            glm::float32           FOV = glm::quarter_pi<glm::float32>();
            Diligent::SURFACE_TRANSFORM PreTransform  = Diligent::SURFACE_TRANSFORM_IDENTITY;
        };

        Camera() = default;
        virtual ~Camera();

        bool Initialize();
        void Update(Input& inputController, float ElapsedTime);
        
        void SetRotation(float Yaw, float Pitch);
        void SetLookAt(const glm::vec3& LookAt);

        void SetMoveSpeed(float MoveSpeed) { m_fMoveSpeed = MoveSpeed; }
        void SetRotationSpeed(float RotationSpeed) { m_fRotationSpeed = RotationSpeed; }
        void SetPos(const glm::vec3& Pos) { m_Pos = Pos; }
        float GetCurrentSpeed() const { return m_fCurrentSpeed; }

        const glm::mat4& GetViewMatrix()  const { return m_ViewMatrix;  }
        const glm::mat4& GetWorldMatrix() const { return m_WorldMatrix; }
        const glm::mat4& GetProjMatrix()  const { return m_ProjMatrix;  }

        glm::vec3 GetWorldRight() const { return glm::vec3(m_ViewMatrix[1][1], m_ViewMatrix[2][1], m_ViewMatrix[3][1]); }
        glm::vec3 GetWorldUp()    const { return glm::vec3(m_ViewMatrix[1][2], m_ViewMatrix[2][2], m_ViewMatrix[3][2]); }
        glm::vec3 GetWorldAhead() const { return glm::vec3(m_ViewMatrix[1][3], m_ViewMatrix[2][3], m_ViewMatrix[3][3]); }

        void SetReferenceAxes(const glm::vec3& ReferenceRightAxis, const glm::vec3& ReferenceUpAxis, bool IsRightHanded = false);

        void SetHandness(bool IsRightHanded)
        {
            m_fHandness = IsRightHanded ? +1.f : -1.f;
        }

        const ProjectionAttribs& GetProjAttribs() { return m_ProjAttribs; }
        void SetProjAttribs(
                        glm::float32            NearClipPlane,
                        glm::float32            FarClipPlane,
                        glm::float32            AspectRatio,
                        glm::float32            FOV,
                        Diligent::SURFACE_TRANSFORM SrfPreTransform);
        void SetSpeedUpScales(glm::float32 SpeedUpScale, glm::float32 SuperSpeedUpScale);

private:
        glm::mat4 GetReferenceRotiation() const;

        ProjectionAttribs m_ProjAttribs;
        MouseState m_LastMouseState;

        glm::mat4 m_ViewMatrix;
        glm::mat4 m_WorldMatrix;
        glm::mat4 m_ProjMatrix;
        
        glm::vec3 m_Pos;

        glm::vec3 m_ReferenceRightAxis = {1, 0, 0};
        glm::vec3 m_ReferenceUpAxis    = {0, 1, 0};
        glm::vec3 m_ReferenceAheadAxis = {0, 0, 1};

        float    m_fRotationSpeed = 0.01f;
        float    m_fMoveSpeed     = 1.f;
        float    m_fCurrentSpeed  = 0.f;

        float m_fYawAngle          = 0; // Yaw angle of camera
        float m_fPitchAngle        = 0; // Pitch angle of camera
        float m_fSpeedUpScale      = 1.f;
        float m_fSuperSpeedUpScale = 1.f;
        float m_fHandness          = 1.f;
    };
}