
#include "SceneRenderer.h"
#include "BasicMeshPrimitives.h"
#include "BasicTypes.h"
#include "GraphicsTypes.h"
#include "GraphicsUtilities.h"
#include "InputLayout.h"
#include "RefCntAutoPtr.hpp"
#include "glm/ext/matrix_transform.hpp"
#include "glm/ext/matrix_float4x4.hpp"
#include <random>
#include <vector>
//#include <cstddef>

void LucentCore::SceneRenderer::CreatePipelineState() {

    // LayoutElements is an array that describes the input layout of the vertex buffer. 
    // Each element in the array corresponds to a vertex attribute (position, normal, texture coordinate, etc.) 
    // and specifies how that attribute is laid out in memory. 
    // The layout elements are used by the graphics pipeline to correctly interpret the vertex data when rendering.

    // This is an array of layout elements, it defines the structure of the vertex data that will be sent to the GPU. 
    // Each element describes a single attribute of a vertex, such as position, normal, 
    // or texture coordinate or it can be used to encode the attributes of the vertex data used for instancing.
    Diligent::LayoutElement LayoutElems[] = 
    {
        // Vertex position - Attribute 0
        Diligent::LayoutElement{0, 0, 3, Diligent::VT_FLOAT32, Diligent::False},
        // Texture coordinates - Attribute 1
        Diligent::LayoutElement{1, 0, 2, Diligent::VT_FLOAT32, Diligent::False},
        // Vertex normal - Attribute 2
        Diligent::LayoutElement{2, 0, 3, Diligent::VT_FLOAT32, Diligent::False},
        // Attribute 3 - First Row of the Matrix
        Diligent::LayoutElement{3, 1, 4, 
            Diligent::VT_FLOAT32, Diligent::False, Diligent::INPUT_ELEMENT_FREQUENCY_PER_INSTANCE},
        // Attribute 4 - Second Row of the Matrix
        Diligent::LayoutElement{4, 1, 4, 
            Diligent::VT_FLOAT32, Diligent::False, Diligent::INPUT_ELEMENT_FREQUENCY_PER_INSTANCE},
        // Attribute 5 - Third Row of the Matrix
        Diligent::LayoutElement{5, 1, 4,
            Diligent::VT_FLOAT32, Diligent::False, Diligent::INPUT_ELEMENT_FREQUENCY_PER_INSTANCE},
        // Attribute 6 - Forth Row of the Matrix
        Diligent::LayoutElement{6, 1, 4,
            Diligent::VT_FLOAT32, Diligent::False, Diligent::INPUT_ELEMENT_FREQUENCY_PER_INSTANCE},
    };

    Diligent::RefCntAutoPtr<Diligent::IShaderSourceInputStreamFactory> pShaderSourceFactory;

    m_GraphicsDevice.GetDevice()
        ->GetEngineFactory()
        ->CreateDefaultShaderSourceStreamFactory(nullptr, &pShaderSourceFactory);

    MeshBuilder::CreatePSOInfo& CreateInfo = GetMeshBuilder().GetCreatePSOInfo();

    const std::string VSFilePath =
        m_Shader.ReadShaderSource(
        std::string{LUCENT_SHADER_DIR} + "/coreVertexShader.vsh");

    const std::string PSFilePath =
        m_Shader.ReadShaderSource(
        std::string{LUCENT_SHADER_DIR} + "/corePixelShader.psh");

    CreateInfo.pDevice = m_GraphicsDevice.GetDevice();
    CreateInfo.RTVFormat = m_GraphicsDevice.GetSwapChain()->GetDesc().ColorBufferFormat;
    CreateInfo.DSVFormat = m_GraphicsDevice.GetSwapChain()->GetDesc().DepthBufferFormat;
    CreateInfo.pShaderSourceFactory = pShaderSourceFactory;
    CreateInfo.VSFilePath = VSFilePath.c_str();
    CreateInfo.PSFilePath = PSFilePath.c_str();
    CreateInfo.ExtraLayoutElements = LayoutElems;
    CreateInfo.NumExtraLayoutElements = _countof(LayoutElems);


    m_pPSO = GetMeshBuilder().CreatePipelineState(m_GraphicsDevice, CreateInfo);

    CreateUniformBuffer(
        m_GraphicsDevice.GetDevice(),
        sizeof(glm::mat4) * 2,
        "VS constants CB",
        &m_VSConstants,
        Diligent::USAGE_DEFAULT,
        Diligent::BIND_UNIFORM_BUFFER,
        Diligent::CPU_ACCESS_NONE);

    m_pPSO->GetStaticVariableByName(
        Diligent::SHADER_TYPE_VERTEX,
        "Constants")->Set(m_VSConstants);

    m_pPSO->CreateShaderResourceBinding(&m_pSRB, true);

    CreateInstanceBuffer();
}

void LucentCore::SceneRenderer::CreateInstanceBuffer()
{
    // Create instance data buffer that will store transformation matrices
    Diligent::BufferDesc InstBuffDesc;
    InstBuffDesc.Name = "Instance data buffer";
    // Use default usage as this buffer will only be updated when grid size changes
    InstBuffDesc.Usage     = Diligent::USAGE_DEFAULT;
    InstBuffDesc.BindFlags = Diligent::BIND_VERTEX_BUFFER;
    InstBuffDesc.Size      = sizeof(glm::mat4) * MaxInstances;
    m_GraphicsDevice.GetDevice()->CreateBuffer(InstBuffDesc, nullptr, &m_InstanceBuffer);

    if (!m_InstanceBuffer)
    {
        std::cerr << "Instance buffer is not created." << std::endl;
        return;
    }

    PopulateInstanceBuffer();
}
void LucentCore::SceneRenderer::PopulateInstanceBuffer() 
{
    const size_t gridSize = static_cast<size_t>(m_GridSize);
    std::vector<glm::mat4> InstanceData(gridSize * gridSize * gridSize);

    float fGridSize = static_cast<float>(m_GridSize);

    // It is used to produce psuedo-random numbers in a 32-bit format
    // It is named after the Marsenne Twister algorithm
    std::mt19937 gen;

    std::uniform_real_distribution<float> scale_distr(0.3f, 1.0f);
    std::uniform_real_distribution<float> offset_distr(-0.15f, +0.15f);
    // ALLWAYS put () after glm::pi<float>, 
    // other wise you get the following error: "Invalid argument type 'float (*)()' to unary expression"
    std::uniform_real_distribution<float> rot_distr(-glm::pi<float>(), +glm::pi<float>());

    float BaseScale = 0.6f / fGridSize;
    int instID = 0;

    for(int x = 0; x < m_GridSize; ++x)
    {
        for(int y = 0; y < m_GridSize; ++y)
        {
            for(int z = 0; z < m_GridSize; ++z)
            {
                float xOffset = 5.0f * (x + 0.5f + offset_distr(gen)) / fGridSize - 1.0f;
                float yOffset = 5.0f * (y + 0.5f + offset_distr(gen)) / fGridSize - 1.0f;
                float zOffset = 5.0f * (z + 0.5f + offset_distr(gen)) / fGridSize - 1.0f;

                float scale = BaseScale * scale_distr(gen);

                const glm::mat4 RotationX = glm::rotate(
                    glm::mat4{1.0f},
                    rot_distr(gen),
                    glm::vec3{1.0f, 0.0f, 0.0f});

                const glm::mat4 RotationY = glm::rotate(
                    glm::mat4{1.0f},
                    rot_distr(gen),
                    glm::vec3{0.0f, 1.0f, 0.0f});

                const glm::mat4 RotationZ = glm::rotate(
                    glm::mat4{1.0f},
                    rot_distr(gen),
                    glm::vec3{0.0f, 0.0f, 1.0f});

                glm::mat4 Rotation = RotationX;
                Rotation *= RotationY;
                Rotation *= RotationZ;

                glm::mat4 matrix =
                    glm::translate(glm::mat4{1.0f}, glm::vec3{xOffset, yOffset, zOffset}) *
                    Rotation *
                    glm::scale(glm::mat4{1.0f}, glm::vec3{scale});
                InstanceData[instID++] = matrix;
            }
        }
    }

    // Update instance data buffer
    Diligent::Uint32 DataSize = static_cast<Diligent::Uint32>(sizeof(InstanceData[0]) * InstanceData.size());
    m_GraphicsDevice.GetContext()->UpdateBuffer(m_InstanceBuffer, 0, DataSize, InstanceData.data(), Diligent::RESOURCE_STATE_TRANSITION_MODE_TRANSITION);
}

void LucentCore::SceneRenderer::UpdateWorldViewProjMatrix(
    Diligent::Uint32 width, Diligent::Uint32 height, glm::mat4 projMatrix, glm::mat4 viewMatrix, float rotationRadians) 
    {
        if (width == 0 || height == 0)
            return;
        // AspectRatio = width / height accounting for surface pretransform
        aspectRatio = static_cast<float>(width) / static_cast<float>(height);

        //
        // TODO: To modify this function, so we can turn all 3 axes

        glm::vec3 XWorldAxis = {1.0f, 0.0f, 0.0f};
        glm::vec3 YWorldAxis = {0.0f, 1.0f, 0.0f};
        glm::vec3 ZWorldAxis = {0.0f, 0.0f, 1.0f};

        const glm::mat4 model =
            glm::rotate(glm::mat4{1.0f}, 1.0f, XWorldAxis) *
            glm::rotate(glm::mat4{1.0f}, 1.0f, YWorldAxis) * 
            glm::rotate(glm::mat4{1.0f}, 1.0f, ZWorldAxis) *
            glm::scale(glm::mat4{1.0f}, glm::vec3{0.3f});

        //
        m_WorldViewProjMatrix = projMatrix * viewMatrix * model;
}

void LucentCore::SceneRenderer::Render() {
        Diligent::ITextureView* pRTV = GetGraphicsDevice().GetSwapChain()->GetCurrentBackBufferRTV();
        Diligent::ITextureView* pDSV = GetGraphicsDevice().GetSwapChain()->GetDepthBufferDSV();

        glm::vec4 ClearColor = { 0.1f, 0.4f, 0.8f, 1.0f };

        GetGraphicsDevice().GetContext()->SetRenderTargets(1, &pRTV, pDSV, Diligent::RESOURCE_STATE_TRANSITION_MODE_TRANSITION);
        GetGraphicsDevice().GetContext()->SetViewports(1, nullptr, 0, 0);
    
        GetGraphicsDevice().GetContext()->ClearDepthStencil(pDSV, Diligent::CLEAR_DEPTH_FLAG, 1.f, 0, Diligent::RESOURCE_STATE_TRANSITION_MODE_TRANSITION);
        GetGraphicsDevice().GetContext()->ClearRenderTarget(pRTV, &ClearColor[0], Diligent::RESOURCE_STATE_TRANSITION_MODE_VERIFY);

        Constants.ViewProj = m_WorldViewProjMatrix;
        Constants.Rotation = glm::mat4{1.0f};

        GetGraphicsDevice().GetContext()->UpdateBuffer(
            m_VSConstants, 0, sizeof(Constants), &Constants,
            Diligent::RESOURCE_STATE_TRANSITION_MODE_TRANSITION);

        // pBuffs is an array of pointers to the vertex buffers that will be bound to the pipeline.
        // Here we are using the GetMesh().GetVertexBuffer() function to retrieve the vertex buffer associated with the mesh and store it in the pBuffs array.
        // This allows the graphics pipeline to access the vertex data when rendering any mesh.
        Diligent::IBuffer*     pBuffs[] = {GetMesh().GetVertexBuffer(), m_InstanceBuffer};
        const Diligent::Uint64 Offsets[]   = {0,0};

        GetGraphicsDevice().GetContext()->SetVertexBuffers(0, _countof(pBuffs),pBuffs , Offsets, Diligent::RESOURCE_STATE_TRANSITION_MODE_TRANSITION, Diligent::SET_VERTEX_BUFFERS_FLAG_RESET);
        GetGraphicsDevice().GetContext()->SetIndexBuffer(GetMesh().GetIndexBuffer(), 0, Diligent::RESOURCE_STATE_TRANSITION_MODE_TRANSITION);

        GetGraphicsDevice().GetContext()->SetPipelineState(m_pPSO);
        GetGraphicsDevice().GetContext()->CommitShaderResources(m_pSRB, Diligent::RESOURCE_STATE_TRANSITION_MODE_TRANSITION);

        Diligent::DrawIndexedAttribs DrawAttrs;
        DrawAttrs.IndexType  =  Diligent::VT_UINT32; // Index type
        // Before, we had a fixed number of indices to draw (36 for a cube). 
        // Now, we retrieve the actual index count from the mesh object. 
        // This allows for flexibility in rendering different meshes with varying index counts.
        DrawAttrs.NumIndices = GetMesh().GetIndexCount(); // Number of indices to draw
        DrawAttrs.NumInstances = m_GridSize * m_GridSize * m_GridSize;
        // Verify the state of vertex and index buffers
        DrawAttrs.Flags =  Diligent::DRAW_FLAG_VERIFY_ALL;
        GetGraphicsDevice().GetContext()->DrawIndexed(DrawAttrs);

        GetGraphicsDevice().GetSwapChain()->Present();
}

bool LucentCore::SceneRenderer::InitializeRenderPipeline() { 
    try 
    {
        // I have added this if statement to check if the mesh initialization is successful. 
        // If it fails, the function will return false, indicating that the render pipeline initialization was not successful. 
        // This is important for error handling and ensuring that the application can respond appropriately to failures in resource creation.
        if (!GetMeshBuilder().InitializeMesh(
                GetGraphicsDevice(), BasicMeshPrimitives::CreateCube())) {
            std::cerr << "Failed to initialize mesh for render pipeline." << std::endl;
            return false;
        }
        CreatePipelineState();

        m_Texture.LoadTexture(std::string{LUCENT_TEXTURE_DIR} + "/DGLogo.png");
        if (m_pSRB == nullptr)
        {
            std::cerr << "Shader resource binding was not created." << std::endl;
            return false;
        }        
        auto* TextureVariable =
            m_pSRB->GetVariableByName(
                Diligent::SHADER_TYPE_PIXEL,
                "g_Texture");

        if (TextureVariable == nullptr)
            std::cerr << "g_Texture shader variable was not found\n";
        else
            TextureVariable->Set(m_Texture.GetTextureView());

        return true;

    } catch (const std::exception& e) {
        std::cerr << "Failed to initialize render pipeline: "
                  << e.what() << std::endl;
        return false;
    }
 }