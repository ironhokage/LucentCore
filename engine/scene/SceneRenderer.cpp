
#include "SceneRenderer.h"

void LucentCore::SceneRenderer::CreatePipelineState() {
    //
    Diligent::GraphicsPipelineStateCreateInfo PSOCreateInfo;

    //
    PSOCreateInfo.PSODesc.Name = "LucentCore Pipeline";

    //
    PSOCreateInfo.PSODesc.PipelineType = Diligent::PIPELINE_TYPE_GRAPHICS;

    //
    PSOCreateInfo.GraphicsPipeline.NumRenderTargets = 1;

    //
    PSOCreateInfo.GraphicsPipeline.RTVFormats[0] =
        GetGraphicsDevice().GetSwapChain()->GetDesc().ColorBufferFormat;

    //
    PSOCreateInfo.GraphicsPipeline.DSVFormat =
        GetGraphicsDevice().GetSwapChain()->GetDesc().DepthBufferFormat;

    //
    PSOCreateInfo.GraphicsPipeline.PrimitiveTopology =
        Diligent::PRIMITIVE_TOPOLOGY_TRIANGLE_LIST;

    //
    PSOCreateInfo.GraphicsPipeline.RasterizerDesc.CullMode =
        Diligent::CULL_MODE_BACK;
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
    Diligent::ShaderMacro Macros[] = {
        {"CONVERT_PS_OUTPUT_TO_GAMMA", m_ConvertPSOutputToGamma ? "1" : "0"}};
    ShaderCI.Macros = {Macros, _countof(Macros)};

    //
    Diligent::RefCntAutoPtr<Diligent::IShaderSourceInputStreamFactory>
        pShaderSourceFactory;
    GetGraphicsDevice()
        .GetDevice()
        ->GetEngineFactory()
        ->CreateDefaultShaderSourceStreamFactory(nullptr, &pShaderSourceFactory);
    ShaderCI.pShaderSourceStreamFactory = pShaderSourceFactory;

    //
    Diligent::RefCntAutoPtr<Diligent::IShader> pVS;
    {
        //
        ShaderCI.Desc.ShaderType = Diligent::SHADER_TYPE_VERTEX; //
        ShaderCI.EntryPoint = "main";                            //
        ShaderCI.Desc.Name = "Cube vertex shader";               //
        std::string vertexSource = m_Shader.ReadShaderSource(
            std::string{LUCENT_SHADER_DIR} + "/coreVertexShader.vsh"); //
        ShaderCI.Source = vertexSource.c_str();                        //
        GetGraphicsDevice().GetDevice()->CreateShader(ShaderCI, &pVS); //

        //
        Diligent::BufferDesc BuffDesc;                      //
        BuffDesc.Name = "VS constants buffer";              //
        BuffDesc.Size = sizeof(glm::mat4);                  //
        BuffDesc.Usage = Diligent::USAGE_DEFAULT;           //
        BuffDesc.BindFlags = Diligent::BIND_UNIFORM_BUFFER; //
        GetGraphicsDevice().GetDevice()->CreateBuffer(BuffDesc, nullptr,
                                                    &m_VSConstants); //
    }

    //
    Diligent::RefCntAutoPtr<Diligent::IShader> pPS;
    {
        ShaderCI.Desc.ShaderType = Diligent::SHADER_TYPE_PIXEL;
        ShaderCI.EntryPoint = "main";
        ShaderCI.Desc.Name = "Cube pixel shader";
        std::string pixelSource = m_Shader.ReadShaderSource(
            std::string{LUCENT_SHADER_DIR} + "/corePixelShader.psh");
        ShaderCI.Source = pixelSource.c_str();

        GetGraphicsDevice().GetDevice()->CreateShader(ShaderCI, &pPS);
    }

    //
    Diligent::LayoutElement LayoutElems[] = {
        Diligent::LayoutElement{0, 0, 3, Diligent::VT_FLOAT32, false},
        Diligent::LayoutElement{1, 0, 2, Diligent::VT_FLOAT32, false}};

    //
    PSOCreateInfo.pVS = pVS;
    PSOCreateInfo.pPS = pPS;

    PSOCreateInfo.GraphicsPipeline.InputLayout.LayoutElements = LayoutElems;
    PSOCreateInfo.GraphicsPipeline.InputLayout.NumElements =
        _countof(LayoutElems);

    //
    PSOCreateInfo.PSODesc.ResourceLayout.DefaultVariableType =
        Diligent::SHADER_RESOURCE_VARIABLE_TYPE_STATIC;

    //
    Diligent::ShaderResourceVariableDesc Vars[] = {
        {Diligent::SHADER_TYPE_PIXEL, "g_Texture",
         Diligent::SHADER_RESOURCE_VARIABLE_TYPE_MUTABLE}};
    
    //
    PSOCreateInfo.PSODesc.ResourceLayout.Variables = Vars;
    PSOCreateInfo.PSODesc.ResourceLayout.NumVariables = _countof(Vars);

    //
    Diligent::SamplerDesc SamLinearClampDesc
    {
        Diligent::FILTER_TYPE_LINEAR, Diligent::FILTER_TYPE_LINEAR, Diligent::FILTER_TYPE_LINEAR, 
        Diligent::TEXTURE_ADDRESS_CLAMP, Diligent::TEXTURE_ADDRESS_CLAMP, Diligent::TEXTURE_ADDRESS_CLAMP
    };
    Diligent::ImmutableSamplerDesc ImtblSamplers[] = 
    {
        {Diligent::SHADER_TYPE_PIXEL, "g_Texture", SamLinearClampDesc}
    };
    // clang-format on
    PSOCreateInfo.PSODesc.ResourceLayout.ImmutableSamplers    = ImtblSamplers;
    PSOCreateInfo.PSODesc.ResourceLayout.NumImmutableSamplers = _countof(ImtblSamplers);

    //
    GetGraphicsDevice().GetDevice()->CreateGraphicsPipelineState(PSOCreateInfo,
                                                                &m_pPSO);

    //
    m_pPSO->GetStaticVariableByName(Diligent::SHADER_TYPE_VERTEX, "Constants")
        ->Set(m_VSConstants);

    //
    m_pPSO->CreateShaderResourceBinding(&m_pSRB, true);
    }

void LucentCore::SceneRenderer::CreateVertexBuffer() {

    struct Vertex
        {
            glm::vec3 pos;
            glm::vec2 uv;
        };
            
        // Duplicate corners per face so each face can use an independent UV square.
        constexpr Vertex CubeVerts[24] = 
        {
            {glm::vec3{-1.0f, -1.0f, -1.0f}, glm::vec2{0.0f, 0.0f}},
            {glm::vec3{-1.0f, 1.0f, -1.0f}, glm::vec2{0.0f, 1.0f}},
            {glm::vec3{1.0f, 1.0f, -1.0f}, glm::vec2{1.0f, 1.0f}},
            {glm::vec3{1.0f, -1.0f, -1.0f}, glm::vec2{1.0f, 0.0f}},

            {glm::vec3{-1.0f, -1.0f, 1.0f}, glm::vec2{0.0f, 0.0f}},
            {glm::vec3{-1.0f, 1.0f, 1.0f}, glm::vec2{0.0f, 1.0f}},
            {glm::vec3{1.0f, 1.0f, 1.0f}, glm::vec2{1.0f, 1.0f}},
            {glm::vec3{1.0f, -1.0f, 1.0f}, glm::vec2{1.0f, 0.0f}},

            {glm::vec3{-1.0f, -1.0f, -1.0f}, glm::vec2{0.0f, 0.0f}},
            {glm::vec3{1.0f, -1.0f, -1.0f}, glm::vec2{1.0f, 0.0f}},
            {glm::vec3{-1.0f, -1.0f, 1.0f}, glm::vec2{0.0f, 1.0f}},
            {glm::vec3{1.0f, -1.0f, 1.0f}, glm::vec2{1.0f, 1.0f}},

            {glm::vec3{-1.0f, -1.0f, -1.0f}, glm::vec2{0.0f, 0.0f}},
            {glm::vec3{-1.0f, 1.0f, -1.0f}, glm::vec2{0.0f, 1.0f}},
            {glm::vec3{-1.0f, -1.0f, 1.0f}, glm::vec2{1.0f, 0.0f}},
            {glm::vec3{-1.0f, 1.0f, 1.0f}, glm::vec2{1.0f, 1.0f}},

            {glm::vec3{-1.0f, 1.0f, -1.0f}, glm::vec2{0.0f, 0.0f}},
            {glm::vec3{1.0f, 1.0f, -1.0f}, glm::vec2{1.0f, 0.0f}},
            {glm::vec3{-1.0f, 1.0f, 1.0f}, glm::vec2{0.0f, 1.0f}},
            {glm::vec3{1.0f, 1.0f, 1.0f}, glm::vec2{1.0f, 1.0f}},

            {glm::vec3{1.0f, 1.0f, -1.0f}, glm::vec2{0.0f, 0.0f}},
            {glm::vec3{1.0f, -1.0f, -1.0f}, glm::vec2{0.0f, 1.0f}},
            {glm::vec3{1.0f, 1.0f, 1.0f}, glm::vec2{1.0f, 0.0f}},
            {glm::vec3{1.0f, -1.0f, 1.0f}, glm::vec2{1.0f, 1.0f}},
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
        GetGraphicsDevice().GetDevice()->CreateBuffer(VertBuffDesc, &VBData, &m_CubeVertexBuffer);
}
void LucentCore::SceneRenderer::CreateIndexBuffer() {
        constexpr Diligent::Uint32 Indices[] =
        {
            2,0,1, 2,3,0,
            4,6,5, 4,7,6,
            8,11,10, 8,9,11,
            13,12,14, 13,14,15,
            16,18,17, 18,19,17,
            21,22,23, 21,20,22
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
        GetGraphicsDevice().GetDevice()->CreateBuffer(IndBuffDesc, &IBData, &m_CubeIndexBuffer);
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
            glm::rotate(glm::mat4{1.0f}, rotationRadians, XWorldAxis) *
            glm::rotate(glm::mat4{1.0f}, rotationRadians, YWorldAxis) * 
            glm::rotate(glm::mat4{1.0f}, rotationRadians, ZWorldAxis) *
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

        GetGraphicsDevice().GetContext()->UpdateBuffer(
            m_VSConstants, 0, sizeof(m_WorldViewProjMatrix), &m_WorldViewProjMatrix,
            Diligent::RESOURCE_STATE_TRANSITION_MODE_TRANSITION);

        const Diligent::Uint64 offset   = 0;
        Diligent::IBuffer*     pBuffs[] = {m_CubeVertexBuffer};
        GetGraphicsDevice().GetContext()->SetVertexBuffers(0, 1, pBuffs, &offset, Diligent::RESOURCE_STATE_TRANSITION_MODE_TRANSITION, Diligent::SET_VERTEX_BUFFERS_FLAG_RESET);
        GetGraphicsDevice().GetContext()->SetIndexBuffer(m_CubeIndexBuffer, 0, Diligent::RESOURCE_STATE_TRANSITION_MODE_TRANSITION);

        GetGraphicsDevice().GetContext()->SetPipelineState(m_pPSO);
        GetGraphicsDevice().GetContext()->CommitShaderResources(m_pSRB, Diligent::RESOURCE_STATE_TRANSITION_MODE_TRANSITION);

        Diligent::DrawIndexedAttribs DrawAttrs;
        DrawAttrs.IndexType  =  Diligent::VT_UINT32; // Index type
        DrawAttrs.NumIndices = 36;
        // Verify the state of vertex and index buffers
        DrawAttrs.Flags =  Diligent::DRAW_FLAG_VERIFY_ALL;
        GetGraphicsDevice().GetContext()->DrawIndexed(DrawAttrs);

        GetGraphicsDevice().GetSwapChain()->Present();
}

bool LucentCore::SceneRenderer::InitializeRenderPipeline() { 
    try {

        CreatePipelineState();
        CreateVertexBuffer();
        CreateIndexBuffer();

        m_Texture.LoadTexture(std::string{LUCENT_TEXTURE_DIR} + "/DGLogo.png");
        m_pSRB->GetVariableByName(Diligent::SHADER_TYPE_PIXEL, "g_Texture")->Set(m_Texture.GetTextureView());

        return true;
    } catch (const std::exception& e) {
        std::cerr << "Failed to initialize render pipeline: "
                  << e.what() << std::endl;
        return false;
    }
 }