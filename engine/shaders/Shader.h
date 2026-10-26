#pragma once

#include <string>
#include <fstream>
#include <iterator>
#include <stdexcept>

namespace LucentCore{
    
    class Shader {
        public:
            std::string ReadShaderSource(const std::string &filePath);
    };

}
