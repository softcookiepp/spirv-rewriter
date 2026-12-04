#pragma once

#include <vector>
#include <cstdint>
#include <string>

class HeaderWriter {
public:
    /// Generate a C++ header file with SPIR-V data
    /// @param outputPath Path to output header file
    /// @param spirvData SPIR-V data as uint32_t values
    /// @param arrayName Name for the exported array
    /// @param format Format to use (constexpr or std::array)
    /// @return true if successful
    bool writeHeader(
        const std::string& outputPath,
        const std::vector<uint32_t>& spirvData,
        const std::string& arrayName = "shader_spirv",
        const std::string& format = "std::array"
    );
    
    /// Get the last error message, if any
    const std::string& getError() const;

private:
    bool writeConstexprFormat(
        const std::string& outputPath,
        const std::vector<uint32_t>& spirvData,
        const std::string& arrayName
    );
    
    bool writeStdArrayFormat(
        const std::string& outputPath,
        const std::vector<uint32_t>& spirvData,
        const std::string& arrayName
    );
    
    std::string error_;
};
