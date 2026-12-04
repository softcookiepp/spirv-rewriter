#include <cassert>
#include <iostream>
#include <fstream>
#include <sstream>
#include <vector>
#include <cstdint>
#include <string>

#include "header_writer.h"

void testStdArrayFormat() {
    HeaderWriter writer;
    
    std::vector<uint32_t> data = {0x07230203, 0x00010000, 0x00000000};
    
    std::string outputPath = "/tmp/test_output_std_array.h";
    bool success = writer.writeHeader(outputPath, data, "test_array", "std::array");
    
    assert(success);
    
    // Read and validate the output file
    std::ifstream file(outputPath);
    assert(file.is_open());
    
    std::stringstream ss;
    ss << file.rdbuf();
    std::string content = ss.str();
    
    assert(content.find("#include <array>") != std::string::npos);
    assert(content.find("#include <cstdint>") != std::string::npos);
    assert(content.find("inline constexpr std::array<uint32_t, 3>") != std::string::npos);
    assert(content.find("test_array") != std::string::npos);
    assert(content.find("0x07230203") != std::string::npos);
    
    std::cout << "PASS: testStdArrayFormat" << std::endl;
}

void testConstexprFormat() {
    HeaderWriter writer;
    
    std::vector<uint32_t> data = {0x07230203, 0x00010000};
    
    std::string outputPath = "/tmp/test_output_constexpr.h";
    bool success = writer.writeHeader(outputPath, data, "constexpr_array", "constexpr");
    
    assert(success);
    
    // Read and validate the output file
    std::ifstream file(outputPath);
    assert(file.is_open());
    
    std::stringstream ss;
    ss << file.rdbuf();
    std::string content = ss.str();
    
    assert(content.find("#include <cstdint>") != std::string::npos);
    assert(content.find("constexpr std::array<uint32_t, 2>") != std::string::npos);
    assert(content.find("constexpr_array") != std::string::npos);
    assert(content.find("0x07230203") != std::string::npos);
    
    std::cout << "PASS: testConstexprFormat" << std::endl;
}

void testEmptyData() {
    HeaderWriter writer;
    
    std::vector<uint32_t> emptyData;
    bool success = writer.writeHeader("/tmp/test_output_empty.h", emptyData, "empty_array");
    
    assert(!success);
    assert(!writer.getError().empty());
    
    std::cout << "PASS: testEmptyData" << std::endl;
}

int main() {
    testStdArrayFormat();
    testConstexprFormat();
    testEmptyData();
    
    std::cout << "\nAll tests passed!" << std::endl;
    return 0;
}
