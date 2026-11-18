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
        Diligent::CreateTextureFromFile(texturePath.c_str(), loadInfo, m_GraphicsDevice.GetDevice(), &m_Texture);
        m_TextureSRV = m_Texture->GetDefaultView(Diligent::TEXTURE_VIEW_SHADER_RESOURCE);    
    }
    catch (const std::exception& e) {
        // Handle the exception, e.g., log the error message
        std::cerr << "Error loading texture: " << e.what() << std::endl;
    }
}