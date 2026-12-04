#include "spirv_renderer.h"
#include <cstring>

std::vector<uint32_t> SPIRVRenderer::render(const std::vector<uint8_t>& spirvData) {
    if (spirvData.empty()) {
        error_ = "Empty SPIR-V data";
        return {};
    }
    
    std::vector<uint32_t> result;
    size_t numWords = spirvData.size() / sizeof(uint32_t);
    size_t remainingBytes = spirvData.size() % sizeof(uint32_t);
    
    result.reserve(numWords + (remainingBytes > 0 ? 1 : 0));
    
    // Convert each 4-byte chunk to uint32_t
    for (size_t i = 0; i < numWords; ++i) {
        uint32_t word = 0;
        std::memcpy(&word, spirvData.data() + i * sizeof(uint32_t), sizeof(uint32_t));
        result.push_back(word);
    }
    
    // Handle remaining bytes (pad with zeros)
    if (remainingBytes > 0) {
        uint32_t word = 0;
        std::memcpy(&word, spirvData.data() + numWords * sizeof(uint32_t), remainingBytes);
        result.push_back(word);
    }
    
    return result;
}

const std::string& SPIRVRenderer::getError() const {
    return error_;
}
