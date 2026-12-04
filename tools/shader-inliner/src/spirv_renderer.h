#pragma once

#include <vector>
#include <cstdint>
#include <string>

class SPIRVRenderer {
public:
    /// Convert SPIR-V binary data to vector of uint32_t values
    std::vector<uint32_t> render(const std::vector<uint8_t>& spirvData);
    
    /// Get the last error message, if any
    const std::string& getError() const;

private:
    std::string error_;
};
