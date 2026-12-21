#pragma once

#include <glm/gtc/constants.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include "GraphicsTypes.h"
#include "Input.h"

namespace LucentCore
{
    /** First-person camera with configurable movement, orientation, and projection. */
    class Camera 
    {
public:
        /** Parameters used to construct the camera's projection matrix. */
        struct ProjectionAttribs
        {
            /** Distance to the near clipping plane. */
            glm::float32           NearClipPlane = 1.f;
            /** Distance to the far clipping plane. */
            glm::float32           FarClipPlane  = 1000.f;
            /** Viewport width divided by viewport height. */
            glm::float32           AspectRatio   = 1.f;
            /** Vertical field of view, in radians. */
            glm::float32           FOV = glm::quarter_pi<glm::float32>();
            /** Pre-transform applied by the display surface. */
            Diligent::SURFACE_TRANSFORM PreTransform  = Diligent::SURFACE_TRANSFORM_IDENTITY;
        };

        Camera() = default;
        virtual ~Camera();

        /** Initializes the default camera position, look direction, and speeds.
         * @return True when initialization succeeds.
         */
        bool Initialize();
        /** Advances camera movement and right-mouse-button look for one frame.
         * Movement distance is scaled by elapsed time.
         * @param inputController Current keyboard and mouse state.
         * @param ElapsedTime Time since the previous update, in seconds.
         */
        void Update(Input& inputController, float ElapsedTime);
        
        /** Sets camera yaw and pitch angles, in radians.
         * @param Yaw Rotation around the reference up axis.
         * @param Pitch Rotation around the reference right axis.
         */
        void SetRotation(float Yaw, float Pitch);
        /** Rotates the camera to face a point in world space.
         * @param LookAt World-space point to face.
         */
        void SetLookAt(const glm::vec3& LookAt);

        /** Sets the base movement speed in world units per second. */
        void SetMoveSpeed(float MoveSpeed) { m_fMoveSpeed = MoveSpeed; }
        /** Sets the mouse-look sensitivity. */
        void SetRotationSpeed(float RotationSpeed) { m_fRotationSpeed = RotationSpeed; }
        /** Sets the camera position in world space. */
        void SetPos(const glm::vec3& Pos) { m_Pos = Pos; }
        /** @return Current movement speed after applying speed modifiers. */
        float GetCurrentSpeed() const { return m_fCurrentSpeed; }

        /** @return The current view matrix. */
        const glm::mat4& GetViewMatrix()  const { return m_ViewMatrix;  }
        /** @return The camera world transform. */
        const glm::mat4& GetWorldMatrix() const { return m_WorldMatrix; }
        /** @return The current projection matrix. */
        const glm::mat4& GetProjMatrix()  const { return m_ProjMatrix;  }

        /** @return Camera right direction in world space. */
        glm::vec3 GetWorldRight() const { return glm::vec3(m_ViewMatrix[1][1], m_ViewMatrix[2][1], m_ViewMatrix[3][1]); }
        /** @return Camera up direction in world space. */
        glm::vec3 GetWorldUp()    const { return glm::vec3(m_ViewMatrix[1][2], m_ViewMatrix[2][2], m_ViewMatrix[3][2]); }
        /** @return Camera forward direction in world space. */
        glm::vec3 GetWorldAhead() const { return glm::vec3(m_ViewMatrix[1][3], m_ViewMatrix[2][3], m_ViewMatrix[3][3]); }

        /** Sets and orthogonalizes the camera's reference right and up axes.
         * @param ReferenceRightAxis Reference right direction.
         * @param ReferenceUpAxis Reference up direction.
         * @param IsRightHanded Whether the resulting coordinate system is right-handed.
         */
        void SetReferenceAxes(const glm::vec3& ReferenceRightAxis, const glm::vec3& ReferenceUpAxis, bool IsRightHanded = false);

        /** Sets the camera coordinate-system handedness. */
        void SetHandness(bool IsRightHanded)
        {
            m_fHandness = IsRightHanded ? +1.f : -1.f;
        }

        /** @return The parameters currently used for projection. */
        const ProjectionAttribs& GetProjAttribs() { return m_ProjAttribs; }
        /** Updates projection parameters and rebuilds the perspective matrix.
         * @param NearClipPlane Near clipping distance.
         * @param FarClipPlane Far clipping distance.
         * @param AspectRatio Viewport width divided by height.
         * @param FOV Vertical field of view, in radians.
         * @param SrfPreTransform Display surface pre-transform metadata.
         */
        void SetProjAttribs(
                        glm::float32            NearClipPlane,
                        glm::float32            FarClipPlane,
                        glm::float32            AspectRatio,
                        glm::float32            FOV,
                        Diligent::SURFACE_TRANSFORM SrfPreTransform);
        /** Sets movement multipliers used while Shift or Control is held. */
        void SetSpeedUpScales(glm::float32 SpeedUpScale, glm::float32 SuperSpeedUpScale);

private:
        glm::mat4 GetReferenceRotiation() const;
        void CalculateSmoothMovement(float deltaTime, glm::vec3& currentAxis, glm::vec3& desiredAxis) const;

        ProjectionAttribs m_ProjAttribs;
        MouseState m_LastMouseState;

        glm::mat4 m_ViewMatrix;
        glm::mat4 m_WorldMatrix;
        glm::mat4 m_ProjMatrix;
        
        glm::vec3 m_Pos;

        glm::vec3 m_ReferenceRightAxis = {1, 0, 0};
        glm::vec3 m_ReferenceUpAxis    = {0, 1, 0};
        glm::vec3 m_ReferenceAheadAxis = {0, 0, 1};

        glm::vec3 CamMoveDir           = {0.0f, 0.0f, 0.0f};
        glm::vec3 DesiredAxis          = {0.0f, 0.0f, 0.0f};

        float    m_fRotationSpeed = 0.01f;
        float    m_fMoveSpeed     = 2.0f;
        float    m_fCurrentSpeed  = 0.f;
        float    m_fResponsiveness = 8.75f;

        float m_fYawAngle          = 0; // Yaw angle of camera
        float m_fPitchAngle        = 0; // Pitch angle of camera
        float m_fSpeedUpScale      = 1.f;
        float m_fSuperSpeedUpScale = 1.f;
        float m_fHandness          = 1.f;
    };
}