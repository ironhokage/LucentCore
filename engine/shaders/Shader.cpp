#include "Shader.h"

std::string LucentCore::Shader::ReadShaderSource(const std::string &filePath)
{
    std::ifstream file(filePath);
    std::string shaderSource;

    file.exceptions(std::ifstream::failbit | std::ifstream::badbit);
    try
    {
        shaderSource.assign((std::istreambuf_iterator<char>(file)),
                            std::istreambuf_iterator<char>());
    }
    catch (const std::ifstream::failure& e)
    {
        throw std::runtime_error("Failed to open shader file: " + filePath);
    }
    return shaderSource;
}