#include "Camera.h"
#include "algorithm"
#include "DebugUtilities.hpp"

namespace LucentCore 
{
    Camera::~Camera(){}

    void Camera::Update(Input &inputController, float ElapsedTime)
    {
        glm::vec3 CamMoveDir = {0.0f, 0.0f, 0.0f};
        
        // Forward/Backward Camera Movement
        if(inputController.IsKeyDown(Input::Key::KB_Forward))
            CamMoveDir.z += 1.0f;

        if(inputController.IsKeyDown(Input::Key::KB_Backward))
            CamMoveDir.z -= 1.0f;
        
        // Right/Left Camera Movement
        if(inputController.IsKeyDown(Input::Key::KB_Left))
            CamMoveDir.x -= 1.0f;

        if(inputController.IsKeyDown(Input::Key::KB_Right))
            CamMoveDir.x += 1.0f;

        // Up/Down Camera Movement
        if(inputController.IsKeyDown(Input::Key::KB_Down))
            CamMoveDir.y -= 1.0f;

        if(inputController.IsKeyDown(Input::Key::KB_Up))
            CamMoveDir.y += 1.0f;
        
        // Normalizing the vector so diagonal movement isn't faster than normal axis movement
        auto len = length(CamMoveDir);
        if (len != 0.0)
            CamMoveDir /= len;

        bool isSpeedUpScale = inputController.IsKeyDown(Input::Key::KB_ShiftDown);
        bool isSuperSpeedUpScale = inputController.IsKeyDown(Input::Key::KB_ControlDown);

        CamMoveDir *= m_fMoveSpeed;

        if(isSpeedUpScale) CamMoveDir *= m_fSpeedUpScale;
        if(isSuperSpeedUpScale) CamMoveDir *= m_fSuperSpeedUpScale;

        m_fCurrentSpeed = length(CamMoveDir);

        glm::vec3 posDelta = CamMoveDir * ElapsedTime;

        {
            const auto& mouseState = inputController.GetMouseState();

            float MouseDeltaX = 0;
            float MouseDeltaY = 0;

            if (m_LastMouseState.PosX >= 0 && m_LastMouseState.PosY >= 0 && inputController.IsKeyDown(Input::Key::MB_Right)){
                MouseDeltaX = mouseState.PosX - m_LastMouseState.PosX;
                MouseDeltaY = mouseState.PosY - m_LastMouseState.PosY;
            }

            m_LastMouseState = mouseState;

            float fYawDelta   = MouseDeltaX * m_fRotationSpeed;
            float fPitchDelta = MouseDeltaY * m_fRotationSpeed;
            
            if (inputController.IsKeyDown(Input::Key::MB_Right))
            {
                m_fYawAngle += fYawDelta * -m_fHandness;
                m_fPitchAngle += fPitchDelta * -m_fHandness;

                m_fPitchAngle = glm::clamp(
                    m_fPitchAngle,
                    -glm::half_pi<glm::float32>(),
                    +glm::half_pi<glm::float32>());
            }
        }

        glm::mat4 ReferenceRotation = GetReferenceRotiation();

        glm::mat4 CamRot =
            glm::rotate(glm::mat4{1.0f}, m_fYawAngle, m_ReferenceUpAxis) *
            glm::rotate(glm::mat4{1.0f}, m_fPitchAngle, m_ReferenceRightAxis) *
            ReferenceRotation;

        // Convert camera-local movement to world space.
        m_Pos += glm::mat3(CamRot) * posDelta;

        glm::mat4 WorldRotation = glm::transpose(CamRot);

        // Build the view matrix: inverse rotation, then inverse translation.
        m_ViewMatrix =
            WorldRotation *
            glm::translate(glm::mat4{1.0f}, -m_Pos);

        m_WorldMatrix = WorldRotation * glm::translate(glm::mat4{1.0f}, m_Pos);
    }

    glm::mat4 Camera::GetReferenceRotiation() const
    {
        return glm::mat4
        {
            m_ReferenceRightAxis.x, m_ReferenceUpAxis.x, m_ReferenceAheadAxis.x, 0,
            m_ReferenceRightAxis.y, m_ReferenceUpAxis.y, m_ReferenceAheadAxis.y, 0,
            m_ReferenceRightAxis.z, m_ReferenceUpAxis.z, m_ReferenceAheadAxis.z, 0,
                                0,                   0,                      0, 1
        };
    }

    void Camera::SetReferenceAxes(const glm::vec3 &ReferenceRightAxis, const glm::vec3 &ReferenceUpAxis, bool IsRightHanded)
    {
        m_ReferenceRightAxis = normalize(ReferenceRightAxis);
        m_ReferenceUpAxis = ReferenceUpAxis - dot(ReferenceUpAxis, m_ReferenceRightAxis) * m_ReferenceRightAxis;

        auto UpLength = length(m_ReferenceUpAxis);
        constexpr float Epsilon = 1e-5f;

        if(UpLength < Epsilon)
        {
            UpLength = Epsilon;
            LOG_WARNING_MESSAGE("Right and Up axes are collinear");
        }
        m_ReferenceUpAxis /= UpLength;

        m_fHandness = IsRightHanded ? 1.0f : -1.0f;
        m_ReferenceAheadAxis = m_fHandness * cross(m_ReferenceRightAxis, m_ReferenceUpAxis);
        auto AheadLen        = length(m_ReferenceAheadAxis);

        if (AheadLen < Epsilon)
        {
            AheadLen = Epsilon;
            LOG_WARNING_MESSAGE("Ahead axis is not well defined");
        }
        m_ReferenceAheadAxis /= AheadLen;

    }
    void Camera::SetLookAt(const glm::vec3 &LookAt)
    {
        glm::vec3 ViewDir = LookAt - m_Pos;

        ViewDir = glm::mat3(GetReferenceRotiation()) * ViewDir ;

        m_fYawAngle = atan2f(ViewDir.x, ViewDir.z);

        float fXZLen  = sqrtf(ViewDir.z * ViewDir.z + ViewDir.x * ViewDir.x);
        m_fPitchAngle = -atan2f(ViewDir.y, fXZLen);
    }

    void Camera::SetProjAttribs(glm::float32 NearClipPlane, glm::float32 FarClipPlane, glm::float32 AspectRatio, glm::float32 FOV, Diligent::SURFACE_TRANSFORM SrfPreTransform)
    {
        m_ProjAttribs.NearClipPlane = NearClipPlane;
        m_ProjAttribs.FarClipPlane  = FarClipPlane;
        m_ProjAttribs.AspectRatio   = AspectRatio;
        m_ProjAttribs.FOV           = FOV;
        m_ProjAttribs.PreTransform  = SrfPreTransform;

        float XScale, YScale;

        if (SrfPreTransform == Diligent::SURFACE_TRANSFORM_ROTATE_90 ||
        SrfPreTransform == Diligent::SURFACE_TRANSFORM_ROTATE_270 ||
        SrfPreTransform == Diligent::SURFACE_TRANSFORM_HORIZONTAL_MIRROR_ROTATE_90 ||
        SrfPreTransform == Diligent::SURFACE_TRANSFORM_HORIZONTAL_MIRROR_ROTATE_270)
        {
            // When the screen is rotated, vertical FOV becomes horizontal FOV
            XScale = 1.f / std::tan(FOV / 2.f);
            // Aspect ratio is width/height accounting for pretransform
            YScale = XScale / AspectRatio;
        }
        else
        {
            YScale = 1.f / std::tan(FOV / 2.f);
            XScale = YScale / AspectRatio;
        }

        m_ProjMatrix = glm::perspectiveLH_ZO(
            FOV, AspectRatio, NearClipPlane, FarClipPlane); 
        
    }

    void Camera::SetRotation(float Yaw, float Pitch)
    {
        m_fYawAngle   = Yaw;
        m_fPitchAngle = Pitch;
    }

    void Camera::SetSpeedUpScales(glm::float32 SpeedUpScale, glm::float32 SuperSpeedUpScale)
    {
        m_fSpeedUpScale      = SpeedUpScale;
        m_fSuperSpeedUpScale = SuperSpeedUpScale;
    }


}