#pragma once

#include <string>
#include <fstream>
#include <iterator>
#include <stdexcept>

namespace LucentCore{
    
    /** Utility for reading shader source files into memory. */
    class Shader {
        public:
            /** Reads an entire shader file.
             * @param filePath Path to the shader source file.
             * @return File contents as a string.
             * @throws std::runtime_error If the file cannot be read.
             */
            std::string ReadShaderSource(const std::string &filePath);
    };

}
