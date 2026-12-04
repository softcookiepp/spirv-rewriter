#include <iostream>
#include <string>
#include <filesystem>

#include "shader_compiler.h"
#include "spirv_renderer.h"
#include "header_writer.h"

namespace fs = std::filesystem;

void printHelp(const char* programName) {
    std::cout << "Usage: " << programName << " [options]\n\n"
              << "Options:\n"
              << "  --input <path>        Input shader file path (required)\n"
              << "  --output <path>       Output C++ header file path (required)\n"
              << "  --lang <lang>         Specify shading language: glsl, slang, hlsl\n"
              << "  --format <fmt>        Output format: std::array (default), constexpr\n"
              << "  --array-name <name>   Name for the exported array (default: shader_spirv)\n"
              << "  --verbose             Enable verbose output\n"
              << "  --help                Show this help message\n";
}

ShaderLanguage detectLanguage(const std::string& inputPath) {
    std::string ext = fs::path(inputPath).extension().string();
    
    if (ext == ".glsl" || ext == ".vert" || ext == ".frag" || 
        ext == ".comp" || ext == ".mesh" || ext == ".task" || 
        ext == ".raygen" || ext == ".anyhit" || ext == ".closesthit" || 
        ext == ".intersections" || ext == ".callable" || ext == ".rgen" || 
        ext == ".rahit" || ext == ".rchit" || ext == ".rmiss") {
        return ShaderLanguage::GLSL;
    } else if (ext == ".slang" || ext == ".slangh") {
        return ShaderLanguage::Slang;
    } else if (ext == ".hlsl" || ext == ".hlsli") {
        return ShaderLanguage::HLSL;
    }
    
    return ShaderLanguage::Unknown;
}

int main(int argc, char* argv[]) {
    std::string inputPath;
    std::string outputPath;
    std::string languageStr;
    std::string format = "std::array";
    std::string arrayName = "shader_spirv";
    bool verbose = false;
    
    // Parse command line arguments
    for (int i = 1; i < argc; ++i) {
        std::string arg = argv[i];
        
        if (arg == "--help") {
            printHelp(argv[0]);
            return 0;
        } else if (arg == "--input") {
            if (i + 1 < argc) {
                inputPath = argv[++i];
            } else {
                std::cerr << "Error: --input requires a path argument" << std::endl;
                return 1;
            }
        } else if (arg == "--output") {
            if (i + 1 < argc) {
                outputPath = argv[++i];
            } else {
                std::cerr << "Error: --output requires a path argument" << std::endl;
                return 1;
            }
        } else if (arg == "--lang") {
            if (i + 1 < argc) {
                languageStr = argv[++i];
            } else {
                std::cerr << "Error: --lang requires a language argument" << std::endl;
                return 1;
            }
        } else if (arg == "--format") {
            if (i + 1 < argc) {
                format = argv[++i];
            } else {
                std::cerr << "Error: --format requires a format argument" << std::endl;
                return 1;
            }
        } else if (arg == "--array-name") {
            if (i + 1 < argc) {
                arrayName = argv[++i];
            } else {
                std::cerr << "Error: --array-name requires a name argument" << std::endl;
                return 1;
            }
        } else if (arg == "--verbose") {
            verbose = true;
        } else {
            std::cerr << "Unknown option: " << arg << std::endl;
            printHelp(argv[0]);
            return 1;
        }
    }
    
    // Validate required arguments
    if (inputPath.empty()) {
        std::cerr << "Error: --input is required" << std::endl;
        printHelp(argv[0]);
        return 1;
    }
    
    if (outputPath.empty()) {
        std::cerr << "Error: --output is required" << std::endl;
        printHelp(argv[0]);
        return 1;
    }
    
    // Determine shader language
    ShaderLanguage lang;
    if (!languageStr.empty()) {
        if (languageStr == "glsl") {
            lang = ShaderLanguage::GLSL;
        } else if (languageStr == "slang") {
            lang = ShaderLanguage::Slang;
        } else if (languageStr == "hlsl") {
            lang = ShaderLanguage::HLSL;
        } else {
            std::cerr << "Error: Unknown language '" << languageStr 
                      << "'. Use glsl, slang, or hlsl." << std::endl;
            return 1;
        }
    } else {
        lang = detectLanguage(inputPath);
        if (lang == ShaderLanguage::Unknown) {
            std::cerr << "Error: Could not detect shader language. "
                      << "Use --lang to specify explicitly." << std::endl;
            return 1;
        }
    }
    
    if (verbose) {
        std::cout << "[Info] Input file: " << inputPath << std::endl;
        std::cout << "[Info] Output file: " << outputPath << std::endl;
        std::cout << "[Info] Language: ";
        switch (lang) {
            case ShaderLanguage::GLSL: std::cout << "GLSL"; break;
            case ShaderLanguage::Slang: std::cout << "Slang"; break;
            case ShaderLanguage::HLSL: std::cout << "HLSL"; break;
            default: std::cout << "Unknown"; break;
        }
        std::cout << std::endl;
        std::cout << "[Info] Format: " << format << std::endl;
    }
    
    // Step 1: Compile shader to SPIR-V
    ShaderCompiler compiler(verbose);
    if (!compiler.compile(inputPath, lang)) {
        std::cerr << "Error: Failed to compile shader: " 
                  << compiler.getError() << std::endl;
        return 1;
    }
    
    if (verbose) {
        std::cout << "[Info] SPIR-V compilation successful" << std::endl;
    }
    
    // Step 2: Render SPIR-V to uint32_t array
    SPIRVRenderer renderer;
    std::vector<uint32_t> spirvData = renderer.render(compiler.getSPIRVData());
    
    if (spirvData.empty()) {
        std::cerr << "Error: Failed to render SPIR-V data: " 
                  << renderer.getError() << std::endl;
        return 1;
    }
    
    if (verbose) {
        std::cout << "[Info] Rendered " << spirvData.size() 
                  << " SPIR-V words" << std::endl;
    }
    
    // Step 3: Write C++ header file
    HeaderWriter writer;
    if (!writer.writeHeader(outputPath, spirvData, arrayName, format)) {
        std::cerr << "Error: Failed to write header file: " 
                  << writer.getError() << std::endl;
        return 1;
    }
    
    if (verbose) {
        std::cout << "[Info] Header file written to: " << outputPath << std::endl;
    }
    
    std::cout << "Success: SPIR-V data written to " << outputPath << std::endl;
    return 0;
}
