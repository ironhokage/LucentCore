#include "MeshBuilder.h" 
#include "RasterizerState.h"

bool LucentCore::MeshBuilder::InitializeMesh(GraphicsDevice &graphicsDevice, 
    const MeshData &meshData){
    
    // Here we are clearing the old mesh vertex and index buffers, and resetting the index count to zero. 
    // This is done to ensure that we start with a clean state before initializing the new mesh data.

    m_MeshVertexBuffer = nullptr;
    m_MeshIndexBuffer = nullptr;
    m_IndicesCount = 0;

    if (graphicsDevice.GetDevice() == nullptr ||
        meshData.Vertices.empty() ||
        meshData.Indices.empty())
    {
        std::cerr << "Failed to initialize mesh: missing graphics device or mesh data"
                  << std::endl;
        return false;
    }

    try
    {
        CreateVertexBuffer(graphicsDevice, meshData);
        CreateIndexBuffer(graphicsDevice, meshData);

        if (!m_MeshVertexBuffer || !m_MeshIndexBuffer)
        {
            std::cerr << "Failed to initialize mesh: buffer creation failed"
                      << std::endl;
            return false;
        }
        // Store the number of indices for use in draw calls. This is important because the index count determines how many indices will be used when rendering the mesh.
        m_IndicesCount = static_cast<Diligent::Uint32>(meshData.Indices.size());
        return true;
    }
    catch (const std::exception& e)
    {
        std::cerr << "Failed to initialize mesh: " << e.what() << std::endl;
        return false;
    }
        
}
void LucentCore::MeshBuilder::CreateVertexBuffer(GraphicsDevice &graphicsDevice,
    const MeshData &meshData) {
        
        // Vertex buffer description
        // VertBuffDesc is a structure that describes the properties of the vertex buffer. It has several members, including Name, Usage, BindFlags, and Size.
        Diligent::BufferDesc VertBuffDesc;

        // We set the Name member of VertBuffDesc to "Mesh vertex buffer". This is just a descriptive name for the buffer.
        VertBuffDesc.Name = "Mesh vertex buffer";
        VertBuffDesc.Usage = Diligent::USAGE_IMMUTABLE;
        VertBuffDesc.BindFlags = Diligent::BIND_VERTEX_BUFFER;

        /**
         * @brief Calculates the vertex buffer size in bytes.
         *
         * @details Uses the general memory formula:
         * `total bytes = size of one element * number of elements`.
         *
         * Here, `sizeof(Vertex)` is the size of one vertex and
         * `meshData.Vertices.size()` is the number of vertices. Their product
         * is the total number of bytes that must be stored in the buffer.
         *
         * Example: 32 bytes per vertex * 24 vertices = 768 bytes.
         */
        VertBuffDesc.Size = sizeof(Vertex) * meshData.Vertices.size();

        // VBData is a structure that holds the data for the vertex buffer. It has two members: pData and DataSize.
        // pData is a pointer to the data that will be copied into the vertex buffer.
        // DataSize is the size of the data in bytes.
        Diligent::BufferData VBData;

        // VBData is a structure that holds the data for the vertex buffer. It has two members: pData and DataSize. 
        // pData is a pointer to the data that will be copied into the vertex buffer.
        // DataSize is the size of the data in bytes.
        VBData.pData    = meshData.Vertices.data();
        VBData.DataSize = VertBuffDesc.Size;
        graphicsDevice.GetDevice()->CreateBuffer(VertBuffDesc, &VBData, &m_MeshVertexBuffer);
}
void LucentCore::MeshBuilder::CreateIndexBuffer(GraphicsDevice &graphicsDevice,
    const MeshData &meshData) {
        // IndBuffDesc is a structure that describes the properties of the index buffer. It has several members, including Name, Usage, BindFlags, and Size.
        Diligent::BufferDesc IndBuffDesc;

        // We set the Name member of IndBuffDesc to "Mesh index buffer". This is just a descriptive name for the buffer.
        IndBuffDesc.Name      = "Mesh index buffer";
        IndBuffDesc.Usage     = Diligent::USAGE_IMMUTABLE;
        IndBuffDesc.BindFlags = Diligent::BIND_INDEX_BUFFER;

        /**
         * @brief Calculates the index buffer size in bytes.
         *
         * @details Applies the same memory formula:
         * `total bytes = size of one element * number of elements`.
         *
         * `sizeof(Diligent::Uint32)` is the size of one 32-bit index and
         * `meshData.Indices.size()` is the number of indices.
         *
         * Example: 4 bytes per index * 36 indices = 144 bytes.
         */
        IndBuffDesc.Size      = sizeof(Diligent::Uint32) * meshData.Indices.size();

        // IBData is a structure that holds the data for the index buffer. It has two members: pData and DataSize. 
        // pData is a pointer to the data that will be copied into the index buffer. DataSize is the size of the data in bytes.
        Diligent::BufferData IBData;

        // We set the pData member of IBData to point to the data in meshData.Indices.
        // We set the DataSize member of IBData to the size of the data in bytes
        IBData.pData    = meshData.Indices.data();
        IBData.DataSize = IndBuffDesc.Size;
        graphicsDevice.GetDevice()->CreateBuffer(IndBuffDesc, &IBData, &m_MeshIndexBuffer);
}
Diligent::RefCntAutoPtr<Diligent::IPipelineState> LucentCore::MeshBuilder::CreatePipelineState(GraphicsDevice& graphicsDevice, const CreatePSOInfo& CreateInfo) {
    //
    Diligent::GraphicsPipelineStateCreateInfo PSOCreateInfo;

    //
    PSOCreateInfo.PSODesc.Name = "Mesh Pipeline State";

    //
    PSOCreateInfo.PSODesc.PipelineType = Diligent::PIPELINE_TYPE_GRAPHICS;

    //
    PSOCreateInfo.GraphicsPipeline.NumRenderTargets = 1;

    //
    PSOCreateInfo.GraphicsPipeline.RTVFormats[0] = CreateInfo.RTVFormat;

    //
    PSOCreateInfo.GraphicsPipeline.DSVFormat = CreateInfo.DSVFormat;

    PSOCreateInfo.GraphicsPipeline.SmplDesc.Count = CreateInfo.SampleCount;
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
    Diligent::RefCntAutoPtr<Diligent::IShader> pVS;
    {
        //
        ShaderCI.Desc.ShaderType = Diligent::SHADER_TYPE_VERTEX; //
        ShaderCI.EntryPoint = "main";                            //
        ShaderCI.Desc.Name = "Mesh vertex shader";               //
        ShaderCI.Source = CreateInfo.VSFilePath;                       //
        graphicsDevice.GetDevice()->CreateShader(ShaderCI, &pVS); //
    }

    //
    Diligent::RefCntAutoPtr<Diligent::IShader> pPS;
    {
        ShaderCI.Desc.ShaderType = Diligent::SHADER_TYPE_PIXEL;
        ShaderCI.EntryPoint = "main";
        ShaderCI.Desc.Name = "Mesh pixel shader";
        ShaderCI.Source = CreateInfo.PSFilePath;
        graphicsDevice.GetDevice()->CreateShader(ShaderCI, &pPS);
    }

    PSOCreateInfo.GraphicsPipeline.InputLayout.LayoutElements =
        CreateInfo.ExtraLayoutElements;
    PSOCreateInfo.GraphicsPipeline.InputLayout.NumElements =
        CreateInfo.NumExtraLayoutElements;  

    //
    PSOCreateInfo.pVS = pVS;
    PSOCreateInfo.pPS = pPS;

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

    Diligent::RefCntAutoPtr<Diligent::IPipelineState> pPSO;
    CreateInfo.pDevice->CreateGraphicsPipelineState(PSOCreateInfo, &pPSO);
    return pPSO;
}