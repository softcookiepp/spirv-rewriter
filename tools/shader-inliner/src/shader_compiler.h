#pragma once

#include <string>
#include <vector>
#include <cstdint>

enum class ShaderLanguage {
    GLSL,
    Slang,
    HLSL,
    Unknown
};

class ShaderCompiler {
public:
    ShaderCompiler(bool verbose = false);
    
    /// Compile a shader file to SPIR-V binary data
    bool compile(const std::string& inputPath, ShaderLanguage lang);
    
    /// Get the compiled SPIR-V binary data
    const std::vector<uint8_t>& getSPIRVData() const;
    
    /// Get the last error message, if any
    const std::string& getError() const;

private:
    bool compileGLSL(const std::string& inputPath);
    bool compileSlang(const std::string& inputPath);
    bool compileHLSL(const std::string& inputPath);
    bool executeCommand(const std::string& command, const std::string& inputPath);
    
    std::vector<uint8_t> spirvData_;
    std::string error_;
    bool verbose_;
    std::string tempSPIRVPath_;
};
