    //
    // Created by ababeitudoralexandru on 10/8/26.
    //

    #if D3D12_SUPPORTED
    #    include "Graphics/GraphicsEngineD3D12/interface/EngineFactoryD3D12.h"
    #endif
    #if METAL_SUPPORTED
    #    include "Graphics/GraphicsEngineMetal/interface/EngineFactoryMtl.h"
    #endif
    #if VULKAN_SUPPORTED
    #    include "Graphics/GraphicsEngineVulkan/interface/EngineFactoryVk.h"
    #endif

    #include "GraphicsDevice.h"
    #include <glm/gtc/matrix_transform.hpp>

        LucentCore::GraphicsDevice::GraphicsDevice() = default;

        LucentCore::GraphicsDevice::~GraphicsDevice() {
            Shutdown();
        }

        bool LucentCore::GraphicsDevice::InitRenderDevice(
            Diligent::RENDER_DEVICE_TYPE DevType, Diligent::NativeWindow &Window,
            Diligent::SwapChainDesc &SCDesc) {
    
            switch (DevType)
            {
    #if D3D12_SUPPORTED
                case Diligent::RENDER_DEVICE_TYPE_D3D12:
                {
                    // Load the dll and get the factory
                    Diligent::IEngineFactoryD3D12* pFactoryD3D12 = Diligent::LoadAndGetEngineFactoryD3D12();

                    Diligent::EngineD3D12CreateInfo EngineCI;
                    pFactoryD3D12->CreateDeviceAndContextsD3D12(EngineCI, &m_pDevice, &m_pImmediateContext);
                    pFactoryD3D12->CreateSwapChainD3D12(m_pDevice, m_pImmediateContext, SCDesc, Diligent::FullScreenModeDesc{}, Window, &m_pSwapChain);
                }
                break;
    #endif


    #if VULKAN_SUPPORTED
                case Diligent::RENDER_DEVICE_TYPE_VULKAN:
                {
                    Diligent::IEngineFactoryVk* pFactoryVK = Diligent::LoadAndGetEngineFactoryVk();

                    Diligent::EngineVkCreateInfo EngineCI;
                    pFactoryVK -> CreateDeviceAndContextsVk(EngineCI, &m_pDevice, &m_pImmediateContext);
                    pFactoryVK -> CreateSwapChainVk(m_pDevice, m_pImmediateContext, SCDesc, Window, &m_pSwapChain);
                    break;
                }

    #endif

    #if METAL_SUPPORTED
                case Diligent::RENDER_DEVICE_TYPE_METAL:
                {
                    Diligent::IEngineFactoryMtl* pFactoryMTL = Diligent::GetEngineFactoryMtl();

                    Diligent::EngineMtlCreateInfo EngineCI;
                    pFactoryMTL->CreateDeviceAndContextsMtl(EngineCI, &m_pDevice, &m_pImmediateContext);
                    pFactoryMTL->CreateSwapChainMtl(m_pDevice, m_pImmediateContext, SCDesc, Window, &m_pSwapChain);
                    break;
                }
    #endif

                default:
                    std::cerr << "Unknown/unsupported device type";
                    return false;
                    break;
            }

            return true;
    }

        void LucentCore::GraphicsDevice::CreatePipelineState()
    {
        //
        Diligent::GraphicsPipelineStateCreateInfo PSOCreateInfo;

        //
        PSOCreateInfo.PSODesc.Name = "LucentCore Pipeline";

        //
        PSOCreateInfo.PSODesc.PipelineType = Diligent::PIPELINE_TYPE_GRAPHICS;

        //
        PSOCreateInfo.GraphicsPipeline.NumRenderTargets = 1;

        //
        PSOCreateInfo.GraphicsPipeline.RTVFormats[0] = m_pSwapChain->GetDesc().ColorBufferFormat;

        //
        PSOCreateInfo.GraphicsPipeline.DSVFormat = m_pSwapChain->GetDesc().DepthBufferFormat;

        //
        PSOCreateInfo.GraphicsPipeline.PrimitiveTopology = Diligent::PRIMITIVE_TOPOLOGY_TRIANGLE_LIST;

        //
        PSOCreateInfo.GraphicsPipeline.RasterizerDesc.CullMode = Diligent::CULL_MODE_NONE;

        //
        PSOCreateInfo.GraphicsPipeline.DepthStencilDesc.DepthEnable = Diligent::True;

        //
        Diligent::ShaderCreateInfo ShaderCI;

        //
        ShaderCI.SourceLanguage = Diligent::SHADER_SOURCE_LANGUAGE_HLSL;

        //
        ShaderCI.Desc.UseCombinedTextureSamplers = Diligent::True;

        //
        ShaderCI.CompileFlags = Diligent::SHADER_COMPILE_FLAG_PACK_MATRIX_ROW_MAJOR;

        //
        Diligent::ShaderMacro Macros[] = {{"CONVERT_PS_OUTPUT_TO_GAMMA", m_ConvertPSOutputToGamma ? "1" : "0"}};
        ShaderCI.Macros      = {Macros, _countof(Macros)};

        //
        Diligent::RefCntAutoPtr<Diligent::IShaderSourceInputStreamFactory> pShaderSourceFactory;
        m_pDevice->GetEngineFactory()->CreateDefaultShaderSourceStreamFactory(nullptr, &pShaderSourceFactory);
        ShaderCI.pShaderSourceStreamFactory = pShaderSourceFactory;

        //
        Diligent::RefCntAutoPtr<Diligent::IShader> pVS;
        {
            //
            ShaderCI.Desc.ShaderType = Diligent::SHADER_TYPE_VERTEX; //
            ShaderCI.EntryPoint = "main"; //
            ShaderCI.Desc.Name  = "Cube vertex shader"; //
            std::string vertexSource = shader.ReadShaderSource(std::string{LUCENT_SHADER_DIR} + "/coreVertexShader.vsh"); //
            ShaderCI.Source = vertexSource.c_str(); //
            m_pDevice->CreateShader(ShaderCI, &pVS); //

            //
            Diligent::BufferDesc BuffDesc; //
            BuffDesc.Name           = "VS constants buffer"; //
            BuffDesc.Size            = sizeof(glm::mat4); //
            BuffDesc.Usage           = Diligent::USAGE_DEFAULT; //
            BuffDesc.BindFlags       = Diligent::BIND_UNIFORM_BUFFER; //
            m_pDevice->CreateBuffer(BuffDesc, nullptr, &m_VSConstants); //
        }

        //
        Diligent::RefCntAutoPtr<Diligent::IShader> pPS;
        {
            ShaderCI.Desc.ShaderType = Diligent::SHADER_TYPE_PIXEL;
            ShaderCI.EntryPoint = "main";
            ShaderCI.Desc.Name  = "Cube pixel shader";
            std::string pixelSource = shader.ReadShaderSource(std::string{LUCENT_SHADER_DIR} + "/corePixelShader.psh");
            ShaderCI.Source = pixelSource.c_str();

            m_pDevice->CreateShader(ShaderCI, &pPS);
        }

        //
        Diligent::LayoutElement LayoutElems[] =
        {
            Diligent::LayoutElement{0, 0, 3, Diligent::VT_FLOAT32, false},
            Diligent::LayoutElement{1, 0, 4, Diligent::VT_FLOAT32, false}
        };

        PSOCreateInfo.GraphicsPipeline.InputLayout.LayoutElements = LayoutElems;
        PSOCreateInfo.GraphicsPipeline.InputLayout.NumElements = _countof(LayoutElems);

        //
        PSOCreateInfo.pVS = pVS;
        PSOCreateInfo.pPS = pPS;

        //
        PSOCreateInfo.PSODesc.ResourceLayout.DefaultVariableType = Diligent::SHADER_RESOURCE_VARIABLE_TYPE_STATIC;

        //
        m_pDevice->CreateGraphicsPipelineState(PSOCreateInfo, &m_pPSO);

        //
        m_pPSO->GetStaticVariableByName(Diligent::SHADER_TYPE_VERTEX, "Constants")->Set(m_VSConstants);

        //
        m_pPSO->CreateShaderResourceBinding(&m_pSRB, true);
    }

    //
    void LucentCore::GraphicsDevice::CreateVertexBuffer()
    {
        struct Vertex
        {
            glm::vec3 pos;
            glm::vec4 color;
        };
            
        constexpr Vertex CubeVerts[8] = 
        {
            {glm::vec3{-1.0f, -1.0f, -1.0f}, glm::vec4{1.0f, 0.0f, 0.0f, 1.0f}},
            {glm::vec3{-1.0f, 1.0f, -1.0f}, glm::vec4{0.0f, 1.0f, 0.0f, 1.0f}},
            {glm::vec3{1.0f, 1.0f, -1.0f}, glm::vec4{0.0f, 0.0f, 1.0f, 1.0f}},
            {glm::vec3{1.0f, -1.0f, -1.0f}, glm::vec4{1.0f, 1.0f, 1.0f, 1.0f}},

            {glm::vec3{-1.0f, -1.0f, 1.0f}, glm::vec4{1.0f, 1.0f, 0.0f, 1.0f}},
            {glm::vec3{-1.0f, 1.0f, 1.0f}, glm::vec4{0.0f, 1.0f, 1.0f, 1.0f}},
            {glm::vec3{1.0f, 1.0f, 1.0f}, glm::vec4{1.0f, 0.0f, 1.0f, 1.0f}},
            {glm::vec3{1.0f, -1.0f, 1.0f}, glm::vec4{0.2f, 0.2f, 0.2f, 1.f}},
        };

        //
        Diligent::BufferDesc VertBuffDesc;

        //
        VertBuffDesc.Name = "Cube vertex buffer";
        VertBuffDesc.Usage = Diligent::USAGE_IMMUTABLE;
        VertBuffDesc.BindFlags = Diligent::BIND_VERTEX_BUFFER;
        VertBuffDesc.Size      = sizeof(CubeVerts);

        //
        Diligent::BufferData VBData;

        //
        VBData.pData    = CubeVerts;
        VBData.DataSize = sizeof(CubeVerts);
        m_pDevice->CreateBuffer(VertBuffDesc, &VBData, &m_CubeVertexBuffer);
    }

    //
    void LucentCore::GraphicsDevice::CreateIndexBuffer()
    {

         constexpr Diligent::Uint32 Indices[] =
        {
            2,0,1, 2,3,0,
            4,6,5, 4,7,6,
            0,7,4, 0,3,7,
            1,0,4, 1,4,5,
            1,5,2, 5,6,2,
            3,6,7, 3,2,6
        };

        //
        Diligent::BufferDesc IndBuffDesc;

        //
        IndBuffDesc.Name      = "Cube index buffer";
        IndBuffDesc.Usage     = Diligent::USAGE_IMMUTABLE;
        IndBuffDesc.BindFlags = Diligent::BIND_INDEX_BUFFER;
        IndBuffDesc.Size      = sizeof(Indices);

        //
        Diligent::BufferData IBData;

        //
        IBData.pData    = Indices;
        IBData.DataSize = sizeof(Indices);
        m_pDevice->CreateBuffer(IndBuffDesc, &IBData, &m_CubeIndexBuffer);
    }

    //
    void LucentCore::GraphicsDevice::InitializeRenderPipeline()
    {
        CreatePipelineState();
        CreateVertexBuffer();
        CreateIndexBuffer();
    }

    bool LucentCore::GraphicsDevice::InitializeCamera()
    {
        try
        {
            m_Camera.SetPos(glm::vec3(4.0f, 3.0f, 4.0f));
            m_Camera.SetLookAt(glm::vec3(0.0f));

            m_Camera.SetRotationSpeed(0.005f);
            m_Camera.SetMoveSpeed(5.f);
            m_Camera.SetSpeedUpScales(5.f, 10.f);

            return true;
        }
        catch(const std::exception& e){
            std::cerr << "Failed to initialize camera: "
                      << e.what() << std::endl;
            return false;
        }
    }

    void LucentCore::GraphicsDevice::UpdateWorldViewProjMatrix(Diligent::Uint32 width, Diligent::Uint32 height, 
        float rotationRadians)
    {
        if (width == 0 || height == 0)
            return;
        // AspectRatio = width / height accounting for surface pretransform
        const float aspectRatio = static_cast<float>(width) / static_cast<float>(height);

         m_Camera.SetProjAttribs(
                0.1f,
                100.0f,
                aspectRatio,
                glm::radians(45.0f),
                m_pSwapChain->GetDesc().PreTransform);

        //
        // TODO: To modify this function, so we can turn all 3 axes

        glm::vec3 XWorldAxis = {1.0f, 0.0f, 0.0f};
        glm::vec3 YWorldAxis = {0.0f, 1.0f, 0.0f};
        glm::vec3 ZWorldAxis = {0.0f, 0.0f, 1.0f};

        const glm::mat4 model =
            glm::rotate(glm::mat4{1.0f}, rotationRadians, XWorldAxis) *
            glm::rotate(glm::mat4{1.0f}, rotationRadians, YWorldAxis) * 
            glm::rotate(glm::mat4{1.0f}, rotationRadians, ZWorldAxis) *
            glm::scale(glm::mat4{1.0f}, glm::vec3{0.3f});

        //
        m_WorldViewProjMatrix = m_Camera.GetProjMatrix() * m_Camera.GetViewMatrix() * model;
    }

    //
    void LucentCore::GraphicsDevice::Render() {

        Diligent::ITextureView* pRTV = m_pSwapChain->GetCurrentBackBufferRTV();
        Diligent::ITextureView* pDSV = m_pSwapChain->GetDepthBufferDSV();

        glm::vec4 ClearColor = { 0.1f, 0.4f, 0.8f, 1.0f };

        m_pImmediateContext->SetRenderTargets(1, &pRTV, pDSV, Diligent::RESOURCE_STATE_TRANSITION_MODE_TRANSITION);
        m_pImmediateContext->SetViewports(1, nullptr, 0, 0);
    
        m_pImmediateContext->ClearDepthStencil(pDSV, Diligent::CLEAR_DEPTH_FLAG, 1.f, 0, Diligent::RESOURCE_STATE_TRANSITION_MODE_TRANSITION);
        m_pImmediateContext->ClearRenderTarget(pRTV, &ClearColor[0], Diligent::RESOURCE_STATE_TRANSITION_MODE_VERIFY);

        m_pImmediateContext->UpdateBuffer(
            m_VSConstants, 0, sizeof(m_WorldViewProjMatrix), &m_WorldViewProjMatrix,
            Diligent::RESOURCE_STATE_TRANSITION_MODE_TRANSITION);

        const Diligent::Uint64 offset   = 0;
        Diligent::IBuffer*     pBuffs[] = {m_CubeVertexBuffer};
        m_pImmediateContext->SetVertexBuffers(0, 1, pBuffs, &offset, Diligent::RESOURCE_STATE_TRANSITION_MODE_TRANSITION, Diligent::SET_VERTEX_BUFFERS_FLAG_RESET);
        m_pImmediateContext->SetIndexBuffer(m_CubeIndexBuffer, 0, Diligent::RESOURCE_STATE_TRANSITION_MODE_TRANSITION);

        m_pImmediateContext->SetPipelineState(m_pPSO);
        m_pImmediateContext->CommitShaderResources(m_pSRB, Diligent::RESOURCE_STATE_TRANSITION_MODE_TRANSITION);

        Diligent::DrawIndexedAttribs DrawAttrs;
        DrawAttrs.IndexType  =  Diligent::VT_UINT32; // Index type
        DrawAttrs.NumIndices = 36;
        // Verify the state of vertex and index buffers
        DrawAttrs.Flags =  Diligent::DRAW_FLAG_VERIFY_ALL;
        m_pImmediateContext->DrawIndexed(DrawAttrs);

        m_pSwapChain->Present();
    }

    //
    void LucentCore::GraphicsDevice::OnResize(GLFWwindow *wnd, int w, int h) {
        if (m_pSwapChain != nullptr && w > 0 && h > 0) {
            const auto width = static_cast<Diligent::Uint32>(w);
            const auto height = static_cast<Diligent::Uint32>(h);
            m_pSwapChain->Resize(width, height);
            UpdateWorldViewProjMatrix(width, height, 0.0f);
        }
    }

    //
    void LucentCore::GraphicsDevice::Shutdown() {
        if (m_pImmediateContext){
            m_pImmediateContext->Flush();
        }
        m_pSwapChain.Release();
        m_pImmediateContext.Release();
        m_pDevice.Release();
    }