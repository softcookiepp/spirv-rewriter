#include "shader_compiler.h"
#include <iostream>
#include <fstream>
#include <sstream>
#include <cstdlib>
#include <cstring>
#include <filesystem>

namespace fs = std::filesystem;

static bool isCommandAvailable(const std::string& command) {
    return std::system(("which " + command + " > /dev/null 2>&1").c_str()) == 0;
}

ShaderCompiler::ShaderCompiler(bool verbose)
    : verbose_(verbose) {}

const std::vector<uint8_t>& ShaderCompiler::getSPIRVData() const {
    return spirvData_;
}

const std::string& ShaderCompiler::getError() const {
    return error_;
}

bool ShaderCompiler::compile(const std::string& inputPath, ShaderLanguage lang) {
    // Validate input file exists
    if (!fs::exists(inputPath)) {
        error_ = "Input file not found: " + inputPath;
        return false;
    }
    
    // Create temp directory for SPIR-V output if not exists
    fs::path tempDir = fs::temp_directory_path() / "shader-inliner";
    fs::create_directories(tempDir);
    tempSPIRVPath_ = (tempDir / "output.spv").string();
    
    switch (lang) {
        case ShaderLanguage::GLSL:
            return compileGLSL(inputPath);
        case ShaderLanguage::Slang:
            return compileSlang(inputPath);
        case ShaderLanguage::HLSL:
            return compileHLSL(inputPath);
        default:
            error_ = "Unknown shader language";
            return false;
    }
}

bool ShaderCompiler::compileGLSL(const std::string& inputPath) {
    // Try glslc first (part of Vulkan SDK)
    if (isCommandAvailable("glslc")) {
        std::string command = "glslc \"" + inputPath + "\" -o \"" + tempSPIRVPath_ + "\"";
        if (verbose_) {
            std::cout << "[GLSL] Compiling with glslc: " << inputPath << std::endl;
            std::cout << "[GLSL] Command: " << command << std::endl;
        }
        if (executeCommand(command, inputPath)) {
            return true;
        }
        if (verbose_) {
            std::cout << "[GLSL] glslc failed, falling back to glslangValidator" << std::endl;
        }
    }
    
    // Fallback to glslangValidator (part of glslang SDK)
    if (isCommandAvailable("glslangValidator")) {
        std::string command = "glslangValidator -V \"" + inputPath + "\" -o \"" + tempSPIRVPath_ + "\"";
        if (verbose_) {
            std::cout << "[GLSL] Compiling with glslangValidator: " << inputPath << std::endl;
            std::cout << "[GLSL] Command: " << command << std::endl;
        }
        if (executeCommand(command, inputPath)) {
            return true;
        }
    }
    
    error_ = "No GLSL compiler available (tried glslc and glslangValidator)";
    return false;
}

bool ShaderCompiler::compileSlang(const std::string& inputPath) {
    std::string command = "slang -o \"" + tempSPIRVPath_ + "\" \"" + inputPath + "\"";
    if (verbose_) {
        std::cout << "[Slang] Compiling: " << inputPath << std::endl;
        std::cout << "[Slang] Command: " << command << std::endl;
    }
    return executeCommand(command, inputPath);
}

bool ShaderCompiler::compileHLSL(const std::string& inputPath) {
    // Try dxc first (DirectX Shader Compiler)
    if (isCommandAvailable("dxc")) {
        std::string command = "dxc -E main -T cs_6_0 -spirv -Fo \"" + tempSPIRVPath_ + "\" \"" + inputPath + "\"";
        if (verbose_) {
            std::cout << "[HLSL] Compiling with dxc: " << inputPath << std::endl;
            std::cout << "[HLSL] Command: " << command << std::endl;
        }
        if (executeCommand(command, inputPath)) {
            return true;
        }
        if (verbose_) {
            std::cout << "[HLSL] dxc failed, falling back to glslc" << std::endl;
        }
    }
    
    // Fallback to glslc with -fhlsl flag (Vulkan SDK includes it)
    if (isCommandAvailable("glslc")) {
        std::string command = "glslc -fhlsl \"" + inputPath + "\" -o \"" + tempSPIRVPath_ + "\"";
        if (verbose_) {
            std::cout << "[HLSL] Compiling with glslc: " << inputPath << std::endl;
            std::cout << "[HLSL] Command: " << command << std::endl;
        }
        if (executeCommand(command, inputPath)) {
            return true;
        }
        if (verbose_) {
            std::cout << "[HLSL] glslc failed, falling back to hlsl2glslfork" << std::endl;
        }
    }
    
    // Second fallback to hlsl2glslfork
    if (isCommandAvailable("hlsl2glslfork")) {
        std::string command = "hlsl2glslfork --spirv -o \"" + tempSPIRVPath_ + "\" \"" + inputPath + "\"";
        if (verbose_) {
            std::cout << "[HLSL] Compiling with hlsl2glslfork: " << inputPath << std::endl;
            std::cout << "[HLSL] Command: " << command << std::endl;
        }
        if (executeCommand(command, inputPath)) {
            return true;
        }
    }
    
    error_ = "No HLSL compiler available (tried dxc, glslc, and hlsl2glslfork)";
    return false;
}

bool ShaderCompiler::executeCommand(const std::string& command, const std::string& inputPath) {
    int result = std::system(command.c_str());
    
    if (result != 0) {
        error_ = "Compilation failed for: " + inputPath;
        if (verbose_) {
            std::cerr << "[Error] " << error_ << std::endl;
        }
        return false;
    }
    
    // Read SPIR-V binary data
    std::ifstream file(tempSPIRVPath_, std::ios::binary);
    if (!file.is_open()) {
        error_ = "Failed to open SPIR-V output file";
        return false;
    }
    
    std::stringstream ss;
    ss << file.rdbuf();
    spirvData_ = std::vector<uint8_t>(std::istreambuf_iterator<char>(ss),
                                       std::istreambuf_iterator<char>());
    
    file.close();
    
    if (spirvData_.empty()) {
        error_ = "SPIR-V output is empty";
        return false;
    }
    
    // Validate SPIR-V magic number
    if (spirvData_.size() < 4) {
        error_ = "SPIR-V data too small for validation";
        return false;
    }
    
    // SPIR-V magic number: 0x07230203
    uint32_t magicNumber;
    std::memcpy(&magicNumber, spirvData_.data(), 4);
    if (magicNumber != 0x07230203) {
        error_ = "Invalid SPIR-V magic number";
        return false;
    }
    
    if (verbose_) {
        std::cout << "[Info] Compiled " << spirvData_.size() 
                  << " bytes of SPIR-V data" << std::endl;
    }
    
    return true;
}
