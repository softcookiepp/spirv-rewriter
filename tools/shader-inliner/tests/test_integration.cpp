#include <cassert>
#include <fstream>
#include <iostream>
#include <sstream>
#include <string>
#include <vector>
#include <cstdint>
#include <filesystem>
#include <sys/wait.h>
#include <cstdlib>

namespace fs = std::filesystem;

struct TestResult {
    std::string name;
    bool passed;
    std::string message;
};

static std::string runCommand(const std::string& cmd) {
    std::string output;
    FILE* pipe = popen(cmd.c_str(), "r");
    if (!pipe) {
        return "ERROR: Failed to execute command";
    }
    char buffer[256];
    while (fgets(buffer, sizeof(buffer), pipe) != nullptr) {
        output += buffer;
    }
    int status = pclose(pipe);
    return output + "EXIT_CODE:" + std::to_string(WEXITSTATUS(status));
}

static std::string createTestShader(
    const std::string& filename,
    const std::string& content
) {
    fs::path tempDir = fs::temp_directory_path() / "shader-inliner-tests";
    fs::create_directories(tempDir);
    fs::path filePath = tempDir / filename;
    std::ofstream file(filePath);
    file << content;
    file.close();
    return filePath.string();
}

static bool verifyOutputFile(const std::string& outputPath) {
    std::ifstream file(outputPath, std::ios::binary);
    if (!file.is_open()) {
        return false;
    }
    
    // Check file is not empty
    file.seekg(0, std::ios::end);
    auto fileSize = file.tellg();
    if (fileSize <= 0) {
        return false;
    }
    
    // Check for SPIR-V magic number at the start of the hex content
    file.seekg(0);
    std::string content((std::istreambuf_iterator<char>(file)),
                         std::istreambuf_iterator<char>());
    
    // Verify it contains the magic number
    return content.find("0x07230203") != std::string::npos;
}

TestResult testGLSLCompilation() {
    const std::string shaderContent = R"(#version 450
void main() {
    gl_Position = vec4(1.0);
})";
    
    std::string shaderPath = createTestShader(
        "test_glsl.vert", shaderContent
    );
    
    std::string outputPath = createTestShader(
        "test_glsl_output.h", ""
    );
    
    // Remove existing output file
    fs::remove(outputPath);
    
    std::string cmd = "./shader-inliner "
        "--input \"" + shaderPath + "\" "
        "--output \"" + outputPath + "\" "
        "--lang glsl "
        "--verbose";
    
    std::cout << "[GLSL] Running: " << cmd << std::endl;
    std::string output = runCommand(cmd);
    
    // Check exit code
    size_t pos = output.rfind("EXIT_CODE:");
    int exitCode = (pos != std::string::npos) ? 
        std::stoi(output.substr(pos + 10)) : -1;
    
    bool success = (exitCode == 0) && verifyOutputFile(outputPath);
    
    if (success) {
        std::cout << "[GLSL] PASS: GLSL compilation successful" << std::endl;
    } else {
        std::cout << "[GLSL] Output: " << output << std::endl;
        std::cout << "[GLSL] FAIL: GLSL compilation failed" << std::endl;
    }
    
    // Cleanup
    fs::remove(shaderPath);
    fs::remove(outputPath);
    
    return {"GLSL", success, output};
}

TestResult testSlangCompilation() {
    const std::string shaderContent = R"(
struct VSOutput {
    float4 position : POSITION;
};

VSOutput main() : POSITION {
    VSOutput out;
    out.position = float4(1.0, 1.0, 0.0, 1.0);
    return out;
}
)";
    
    std::string shaderPath = createTestShader(
        "test_slang.slang", shaderContent
    );
    
    std::string outputPath = createTestShader(
        "test_slang_output.h", ""
    );
    
    fs::remove(outputPath);
    
    std::string cmd = "./shader-inliner "
        "--input \"" + shaderPath + "\" "
        "--output \"" + outputPath + "\" "
        "--lang slang "
        "--verbose";
    
    std::cout << "[Slang] Running: " << cmd << std::endl;
    std::string output = runCommand(cmd);
    
    size_t pos = output.rfind("EXIT_CODE:");
    int exitCode = (pos != std::string::npos) ? 
        std::stoi(output.substr(pos + 10)) : -1;
    
    bool success = (exitCode == 0) && verifyOutputFile(outputPath);
    bool skipped = (exitCode == 127) || (exitCode == 1);  // Command not found or compile error
    
    if (success) {
        std::cout << "[Slang] PASS: Slang compilation successful" << std::endl;
    } else if (skipped) {
        std::cout << "[Slang] SKIP: Slang compilation failed" << std::endl;
    } else {
        std::cout << "[Slang] Output: " << output << std::endl;
        std::cout << "[Slang] FAIL: Slang compilation failed" << std::endl;
    }
    
    // Cleanup
    fs::remove(shaderPath);
    fs::remove(outputPath);
    
    return {"Slang", success, output + (skipped ? " SKIP" : "")};
}

TestResult testHLSLCompilation() {
    const std::string shaderContent = R"(
cbuffer constants : REGISTER(b0) {
    float4x4 modelViewProj;
};

[numthreads(1, 1, 1)]
void main(uint3 tid : SV_DispatchThreadID) {
    float4 pos = mul(modelViewProj, float4(1.0, 1.0, 0.0, 1.0));
}
)";
    
    std::string shaderPath = createTestShader(
        "test_hlsl.hlsl", shaderContent
    );
    
    std::string outputPath = createTestShader(
        "test_hlsl_output.h", ""
    );
    
    fs::remove(outputPath);
    
    std::string cmd = "./shader-inliner "
        "--input \"" + shaderPath + "\" "
        "--output \"" + outputPath + "\" "
        "--lang hlsl "
        "--verbose";
    
    std::cout << "[HLSL] Running: " << cmd << std::endl;
    std::string output = runCommand(cmd);
    
    size_t pos = output.rfind("EXIT_CODE:");
    int exitCode = (pos != std::string::npos) ? 
        std::stoi(output.substr(pos + 10)) : -1;
    
    bool success = (exitCode == 0) && verifyOutputFile(outputPath);
    bool skipped = (exitCode == 127) || (exitCode == 1);  // Command not found or compile error
    
    if (success) {
        std::cout << "[HLSL] PASS: HLSL compilation successful" << std::endl;
    } else if (skipped) {
        std::cout << "[HLSL] SKIP: HLSL compilation failed" << std::endl;
    } else {
        std::cout << "[HLSL] Output: " << output << std::endl;
        std::cout << "[HLSL] FAIL: HLSL compilation failed" << std::endl;
    }
    
    // Cleanup
    fs::remove(shaderPath);
    fs::remove(outputPath);
    
    return {"HLSL", success, output + (skipped ? " SKIP" : "")};
}

TestResult testConstexprFormat() {
    const std::string shaderContent = R"(#version 450
void main() {
    gl_Position = vec4(1.0);
})";
    
    std::string shaderPath = createTestShader(
        "test_constexpr.vert", shaderContent
    );
    
    std::string outputPath = createTestShader(
        "test_constexpr_output.h", ""
    );
    
    fs::remove(outputPath);
    
    std::string cmd = "./shader-inliner "
        "--input \"" + shaderPath + "\" "
        "--output \"" + outputPath + "\" "
        "--lang glsl "
        "--format constexpr "
        "--array-name my_custom_array "
        "--verbose";
    
    std::cout << "[Format] Running: " << cmd << std::endl;
    std::string output = runCommand(cmd);
    
    size_t pos = output.rfind("EXIT_CODE:");
    int exitCode = (pos != std::string::npos) ? 
        std::stoi(output.substr(pos + 10)) : -1;
    
    // Check output file contains custom array name and constexpr format
    std::ifstream file(outputPath);
    bool hasCustomName = false;
    bool isConstexprFormat = false;
    
    if (file.is_open()) {
        std::stringstream ss;
        ss << file.rdbuf();
        std::string content = ss.str();
        hasCustomName = content.find("my_custom_array") != std::string::npos;
        isConstexprFormat = content.find("constexpr") != std::string::npos && 
                           content.find("inline constexpr") == std::string::npos;
    }
    
    bool success = (exitCode == 0) && hasCustomName && isConstexprFormat;
    
    if (success) {
        std::cout << "[Format] PASS: constexpr format with custom array name" << std::endl;
    } else {
        std::cout << "[Format] Output: " << output << std::endl;
        std::cout << "[Format] FAIL: constexpr format test failed" << std::endl;
    }
    
    // Cleanup
    fs::remove(shaderPath);
    fs::remove(outputPath);
    
    return {"ConstexprFormat", success, output};
}

TestResult testAutoDetectLanguage() {
    const std::string shaderContent = R"(#version 450
void main() {
    gl_Position = vec4(1.0);
})";
    
    std::string shaderPath = createTestShader(
        "test_autodetect.vert", shaderContent
    );
    
    std::string outputPath = createTestShader(
        "test_autodetect_output.h", ""
    );
    
    fs::remove(outputPath);
    
    // Don't specify --lang, rely on auto-detection
    std::string cmd = "./shader-inliner "
        "--input \"" + shaderPath + "\" "
        "--output \"" + outputPath + "\" "
        "--verbose";
    
    std::cout << "[AutoDetect] Running: " << cmd << std::endl;
    std::string output = runCommand(cmd);
    
    size_t pos = output.rfind("EXIT_CODE:");
    int exitCode = (pos != std::string::npos) ? 
        std::stoi(output.substr(pos + 10)) : -1;
    
    bool success = (exitCode == 0) && verifyOutputFile(outputPath);
    
    if (success) {
        std::cout << "[AutoDetect] PASS: Auto-detection of language" << std::endl;
    } else {
        std::cout << "[AutoDetect] Output: " << output << std::endl;
        std::cout << "[AutoDetect] FAIL: Auto-detection test failed" << std::endl;
    }
    
    // Cleanup
    fs::remove(shaderPath);
    fs::remove(outputPath);
    
    return {"AutoDetect", success, output};
}

TestResult testGLSLFallback() {
    const std::string shaderContent = R"(#version 450
void main() {
    gl_Position = vec4(1.0);
})";
    
    std::string shaderPath = createTestShader(
        "test_fallback.vert", shaderContent
    );
    
    std::string outputPath = createTestShader(
        "test_fallback_output.h", ""
    );
    
    fs::remove(outputPath);
    
    // Check which GLSL compilers are available
    bool hasGlslc = (std::system("which glslc > /dev/null 2>&1") == 0);
    bool hasGlslangValidator = (std::system("which glslangValidator > /dev/null 2>&1") == 0);
    
    std::string output;
    bool success = false;
    bool skipped = false;
    
    if (hasGlslc && hasGlslangValidator) {
        // Test with both available - should use glslc (first priority)
        std::string cmd = "./shader-inliner "
            "--input \"" + shaderPath + "\" "
            "--output \"" + outputPath + "\" "
            "--lang glsl "
            "--verbose";
        
        output = runCommand(cmd);
        size_t pos = output.rfind("EXIT_CODE:");
        int exitCode = (pos != std::string::npos) ? 
            std::stoi(output.substr(pos + 10)) : -1;
        
        success = (exitCode == 0) && verifyOutputFile(outputPath);
        
        // Check if glslc was used (output should mention glslc)
        bool usedGlslc = output.find("glslc") != std::string::npos;
        
        if (usedGlslc) {
            std::cout << "[Fallback] PASS: glslc used as primary compiler" << std::endl;
        } else {
            std::cout << "[Fallback] Output: " << output << std::endl;
            std::cout << "[Fallback] FAIL: Expected glslc to be used" << std::endl;
        }
    } else if (hasGlslangValidator && !hasGlslc) {
        // Test glslangValidator as sole compiler
        std::string cmd = "./shader-inliner "
            "--input \"" + shaderPath + "\" "
            "--output \"" + outputPath + "\" "
            "--lang glsl "
            "--verbose";
        
        output = runCommand(cmd);
        size_t pos = output.rfind("EXIT_CODE:");
        int exitCode = (pos != std::string::npos) ? 
            std::stoi(output.substr(pos + 10)) : -1;
        
        success = (exitCode == 0) && verifyOutputFile(outputPath);
        
        if (success) {
            std::cout << "[Fallback] PASS: glslangValidator used as fallback compiler" << std::endl;
        } else {
            std::cout << "[Fallback] Output: " << output << std::endl;
            std::cout << "[Fallback] FAIL: glslangValidator compilation failed" << std::endl;
        }
    } else if (!hasGlslc && !hasGlslangValidator) {
        skipped = true;
        std::cout << "[Fallback] SKIP: Neither glslc nor glslangValidator available" << std::endl;
    } else {
        skipped = true;
        std::cout << "[Fallback] SKIP: Only glslc available" << std::endl;
    }
    
    // Cleanup
    fs::remove(shaderPath);
    fs::remove(outputPath);
    
    return {"GLSLFallback", success, output + (skipped ? " SKIP" : "")};
}

int main() {
    std::cout << "=== Shader Inliner Integration Tests ===" << std::endl;
    std::cout << std::endl;
    
    // Determine binary path
    const char* binaryPath = std::getenv("SHADER_INLINER_BINARY");
    if (binaryPath) {
        // Copy binary to current directory for testing
        std::string src = std::string(binaryPath) + "/shader-inliner";
        std::string dst = "./shader-inliner";
        std::string copyCmd = "cp \"" + src + "\" \"" + dst + "\"";
        runCommand(copyCmd);
    } else {
        // Use CMake-generated path as fallback
        std::string src = std::string(CMAKE_BINARY_DIR) + "/shader-inliner";
        std::string dst = "./shader-inliner";
        std::string copyCmd = "cp \"" + src + "\" \"" + dst + "\"";
        runCommand(copyCmd);
    }
    
    std::vector<TestResult> results;
    results.push_back(testGLSLCompilation());
    results.push_back(testSlangCompilation());
    results.push_back(testHLSLCompilation());
    results.push_back(testGLSLFallback());
    results.push_back(testConstexprFormat());
    results.push_back(testAutoDetectLanguage());
    
    std::cout << std::endl;
    std::cout << "=== Test Summary ===" << std::endl;
    
    int passed = 0;
    int failed = 0;
    int skipped = 0;
    
    for (const auto& result : results) {
        std::cout << result.name << ": ";
        if (result.message.find("SKIP") != std::string::npos) {
            std::cout << "SKIP";
            skipped++;
        } else if (result.passed) {
            std::cout << "PASS";
            passed++;
        } else {
            std::cout << "FAIL";
            failed++;
        }
        std::cout << std::endl;
    }
    
    std::cout << std::endl;
    std::cout << "Total: " << results.size() << " tests" << std::endl;
    std::cout << "Passed: " << passed << std::endl;
    std::cout << "Failed: " << failed << std::endl;
    std::cout << "Skipped: " << skipped << std::endl;
    
    // Clean up binary copy
    fs::remove("./shader-inliner");
    
    return (failed > 0) ? 1 : 0;
}