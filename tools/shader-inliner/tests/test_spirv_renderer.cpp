#include <cassert>
#include <cstring>
#include <iostream>
#include <vector>
#include <cstdint>

#include "spirv_renderer.h"

void testEmptyData() {
    SPIRVRenderer renderer;
    std::vector<uint8_t> emptyData;
    auto result = renderer.render(emptyData);
    
    assert(result.empty());
    std::cout << "PASS: testEmptyData" << std::endl;
}

void testValidSPIRVData() {
    SPIRVRenderer renderer;
    
    // Create minimal SPIR-V data (48 bytes, with magic number)
    std::vector<uint8_t> spirvData(48, 0);
    uint32_t magicNumber = 0x07230203;
    std::memcpy(spirvData.data(), &magicNumber, sizeof(uint32_t));
    
    auto result = renderer.render(spirvData);
    
    assert(result.size() == 12); // 48 bytes / 4 bytes per word
    assert(result[0] == magicNumber);
    std::cout << "PASS: testValidSPIRVData" << std::endl;
}

void testOddByteData() {
    SPIRVRenderer renderer;
    
    // Create SPIR-V data with odd number of bytes
    std::vector<uint8_t> spirvData(13, 0);
    uint32_t magicNumber = 0x07230203;
    std::memcpy(spirvData.data(), &magicNumber, sizeof(uint32_t));
    
    auto result = renderer.render(spirvData);
    
    assert(result.size() == 4); // 13 bytes rounds up to 4 words
    std::cout << "PASS: testOddByteData" << std::endl;
}

int main() {
    testEmptyData();
    testValidSPIRVData();
    testOddByteData();
    
    std::cout << "\nAll tests passed!" << std::endl;
    return 0;
}
