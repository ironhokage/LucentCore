#include "Camera.h"
#include "DebugUtilities.hpp"
#include "glm/common.hpp"
#include "glm/ext.hpp"
#include "glm/ext/quaternion_geometric.hpp"
#include "glm/geometric.hpp"

namespace LucentCore 
{
    Camera::~Camera() {}

    void Camera::Update(Input &inputController, float ElapsedTime) 
    {
        // Forward/Backward Camera Movement
        int sagitalAxis = inputController.IsKeyDown(Input::Key::KB_Forward) - 
        inputController.IsKeyDown(Input::Key::KB_Backward);
        
        // Right/Left Camera Movement
        int transversalAxis = inputController.IsKeyDown(Input::Key::KB_Right) - 
        inputController.IsKeyDown(Input::Key::KB_Left);
        
        // Up/Down Camera Movement
        int polarAxis = inputController.IsKeyDown(Input::Key::KB_Down) -
        inputController.IsKeyDown(Input::Key::KB_Up);

        DesiredAxis = {transversalAxis, polarAxis, sagitalAxis};
        if(glm::length(DesiredAxis) != 0.0f)
            DesiredAxis = glm::normalize(DesiredAxis);

        CalculateSmoothMovement(ElapsedTime, CamMoveDir, DesiredAxis);

        bool isSpeedUpScale = inputController.IsKeyDown(Input::Key::KB_ShiftDown);
        bool isSuperSpeedUpScale =
            inputController.IsKeyDown(Input::Key::KB_ControlDown);

        if (isSpeedUpScale)
            CamMoveDir *= m_fSpeedUpScale;
        if (isSuperSpeedUpScale)
            CamMoveDir *= m_fSuperSpeedUpScale;

        CamMoveDir = glm::clamp(CamMoveDir, -25.0f, 25.0f);

        m_fCurrentSpeed = length(CamMoveDir);

        glm::vec3 posDelta = CamMoveDir * ElapsedTime;

        {
            const auto &mouseState = inputController.GetMouseState();
            float MouseDeltaX = 0;
            float MouseDeltaY = 0;

            if (m_LastMouseState.PosX >= 0 && m_LastMouseState.PosY >= 0 &&
                inputController.IsKeyDown(Input::Key::MB_Right)) 
            {
                MouseDeltaX = mouseState.PosX - m_LastMouseState.PosX;
                MouseDeltaY = mouseState.PosY - m_LastMouseState.PosY;
            }

            m_LastMouseState = mouseState;

            float fYawDelta = MouseDeltaX * m_fRotationSpeed;
            float fPitchDelta = MouseDeltaY * m_fRotationSpeed;

            if (inputController.IsKeyDown(Input::Key::MB_Right)) {
            m_fYawAngle += fYawDelta * -m_fHandness;
            m_fPitchAngle += fPitchDelta * -m_fHandness;

            m_fPitchAngle = glm::clamp(m_fPitchAngle, -glm::half_pi<glm::float32>(),
                                        +glm::half_pi<glm::float32>());
            }
        }

        glm::mat4 ReferenceRotation = GetReferenceRotiation();

        glm::mat4 CamRot =
            glm::rotate(glm::mat4{1.0f}, m_fYawAngle, m_ReferenceUpAxis) *
            glm::rotate(glm::mat4{1.0f}, m_fPitchAngle, m_ReferenceRightAxis) *
            ReferenceRotation;

        // Convert camera-local movement to world space.
        m_Pos += glm::mat3(CamRot) * posDelta * m_fMoveSpeed;

        glm::mat4 WorldRotation = glm::transpose(CamRot);

        // Build the view matrix: inverse rotation, then inverse translation.
        m_ViewMatrix = WorldRotation * glm::translate(glm::mat4{1.0f}, -m_Pos);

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

    void Camera::CalculateSmoothMovement(float deltaTime, glm::vec3& currentAxis, glm::vec3& desiredAxis) const 
    {
        float lerp = 1.0f - glm::exp(-m_fResponsiveness * deltaTime);
        // To lerp two float values, we use this formula of b - a, b being the bigger value and a the smaller one, 
        // then use use lerp so we arrive at b in a more controller manner
        currentAxis = glm::mix(currentAxis, desiredAxis, lerp);
    }

    bool Camera::Initialize() { 
    try
        {
            SetPos(glm::vec3(4.0f, 3.0f, 4.0f));
            SetLookAt(glm::vec3(0.0f));

            SetRotationSpeed(0.005f);
            SetMoveSpeed(3.15f);
            SetSpeedUpScales(5.f, 10.f);

            return true;
        }
        catch(const std::exception& e){
            std::cerr << "Failed to initialize camera: "
                      << e.what() << std::endl;
            return false;
        }
 }


}