#include "Texture.h"
#include "TextureLoader.h"
#include "TextureUtilities.h"

    LucentCore::Texture::Texture(GraphicsDevice &device)
    : m_GraphicsDevice(device) {};

void LucentCore::Texture::LoadTexture(const std::string &texturePath)
{
    Diligent::TextureLoadInfo loadInfo;
    loadInfo.IsSRGB = true; // Set to true if the texture is in sRGB color space
    Diligent::RefCntAutoPtr<Diligent::ITexture> m_Texture;
    try 
    {
        // Load the texture from file using Diligent's CreateTextureFromFile function
        // texturePath.c_str() takes the std::string and converts it to a C-style string (const char*)
        // loadInfo is passed to specify how the texture should be loaded
        // m_GraphicsDevice.GetDevice() retrieves the graphics device needed for texture creation
        // &m_Texture is a pointer to the texture object that will be created
        Diligent::CreateTextureFromFile(texturePath.c_str(), 
                                        loadInfo, 
                                        m_GraphicsDevice.GetDevice(),
                                        &m_Texture);
        m_TextureSRV = m_Texture->GetDefaultView(Diligent::TEXTURE_VIEW_SHADER_RESOURCE);    
    }
    catch (const std::exception& e) {
        // Handle the exception, e.g., log the error message
        std::cerr << "Error loading texture: " << e.what() << std::endl;
    }
}