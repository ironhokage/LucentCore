#include "Texture.h"
#include "BasicTypes.h"
#include "DebugUtilities.hpp"
#include "GraphicsTypes.h"
#include "Image.h"
#include "RefCntAutoPtr.hpp"
#include "TextureLoader.h"
#include <sstream>
#include <vector>

LucentCore::Texture::Texture(GraphicsDevice &device)
    : m_GraphicsDevice(device) {};

void LucentCore::Texture::LoadTexture()
{
    try 
    {
        // !! When making a vector we MUST use a data type, we CAN NOT do something like: 
        // Diligent::RefCntAutoPtr<Diligent::ITextureLoader> TexLoaderPtr
        // std::vector<TexLoaderPtr> TexLoaders(NumTextures);
        // We must do, std::vector<Diligent::RefCntAutoPtr<Diligent::ITextureLoader>> TexLoaders(NumTextures);
        // Otherwise we will get the following error: Template argument for template type parameter must be a type

        std::vector<Diligent::RefCntAutoPtr<Diligent::ITextureLoader>> TexLoaders(NumTextures);

        for(int tex = 0; tex < NumTextures; ++tex)
        {
            std::stringstream FileNameSS;
            // Here we are constructing the texture file name, we are using 4 textures, 
            // each starts with the prefix "DGLogo" (Diligent Logo), 
            // then we are using the int variable tex to give an number to each texture (0, 1, 2, etc), 
            // and finally we put the ".png" suffix
            FileNameSS << "/DGLogo" << tex << ".png";
            const auto FileName = std::string{LUCENT_TEXTURE_DIR} + FileNameSS.str();
            Diligent::TextureLoadInfo LoadInfo;
            LoadInfo.IsSRGB = true;

            Diligent::CreateTextureLoaderFromFile(
                FileName.c_str(), 
                Diligent::IMAGE_FILE_FORMAT_UNKNOWN, 
                LoadInfo, 
                &TexLoaders[tex]
            );

            // We use the TexLoaders vector and the tex for counter and we go through each texture loader, 
            // so if one fails we can see the exact number
            VERIFY_EXPR(TexLoaders[tex]);
            VERIFY(tex == 0 || TexLoaders[tex] -> GetTextureDesc() == TexLoaders[0] -> GetTextureDesc(), "All tex sizes are the same");
        }

        Diligent::TextureDesc TexArrDesc = TexLoaders[0] -> GetTextureDesc();
        TexArrDesc.ArraySize = NumTextures;
        TexArrDesc.Type = Diligent::RESOURCE_DIM_TEX_2D_ARRAY;
        TexArrDesc.Usage = Diligent::USAGE_DEFAULT;
        TexArrDesc.BindFlags = Diligent::BIND_SHADER_RESOURCE;

        Diligent::Uint32 TexFinalSize = TexArrDesc.ArraySize * TexArrDesc.MipLevels;

        std::vector<Diligent::TextureSubResData> SubresData(TexFinalSize);

        for(Diligent::Uint32 slice = 0; slice < TexArrDesc.ArraySize; ++slice){
            for(Diligent::Uint32 mip = 0; mip < TexArrDesc.MipLevels; ++mip){
                SubresData[slice * TexArrDesc.MipLevels + mip] = TexLoaders[slice] -> GetSubresourceData(mip, 0);
            }
        }
        Diligent::TextureData InitData{SubresData.data(), TexFinalSize};
        Diligent::RefCntAutoPtr<Diligent::ITexture> pTexArray;

        m_GraphicsDevice.GetDevice() -> CreateTexture(TexArrDesc, &InitData, &pTexArray);

        m_TextureSRV = pTexArray -> GetDefaultView(Diligent::TEXTURE_VIEW_SHADER_RESOURCE);

    }
    catch (const std::exception& e) {
        // Handle the exception, e.g., log the error message
        std::cerr << "Error loading texture: " << e.what() << std::endl;
    }
}