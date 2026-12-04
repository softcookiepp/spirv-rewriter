#include "header_writer.h"
#include <fstream>
#include <iomanip>
#include <filesystem>

namespace fs = std::filesystem;

bool HeaderWriter::writeHeader(
    const std::string& outputPath,
    const std::vector<uint32_t>& spirvData,
    const std::string& arrayName,
    const std::string& format
) {
    if (spirvData.empty()) {
        error_ = "No SPIR-V data to write";
        return false;
    }
    
    // Create output directory if it doesn't exist
    fs::path path(outputPath);
    if (path.has_parent_path()) {
        fs::create_directories(path.parent_path());
    }
    
    if (format == "constexpr") {
        return writeConstexprFormat(outputPath, spirvData, arrayName);
    } else {
        return writeStdArrayFormat(outputPath, spirvData, arrayName);
    }
}

const std::string& HeaderWriter::getError() const {
    return error_;
}

bool HeaderWriter::writeConstexprFormat(
    const std::string& outputPath,
    const std::vector<uint32_t>& spirvData,
    const std::string& arrayName
) {
    std::ofstream file(outputPath);
    if (!file.is_open()) {
        error_ = "Failed to open output file: " + outputPath;
        return false;
    }
    
    file << "#pragma once\n";
    file << "#include <cstdint>\n\n";
    file << "constexpr std::array<uint32_t, " << spirvData.size() << "> " 
         << arrayName << " = {\n    ";
    
    for (size_t i = 0; i < spirvData.size(); ++i) {
        file << "0x" << std::hex << std::setw(8) << std::setfill('0') 
             << spirvData[i];
        if (i < spirvData.size() - 1) {
            file << ", ";
        }
        if ((i + 1) % 8 == 0 || i == spirvData.size() - 1) {
            file << "\n    ";
        }
    }
    
    file << "};\n";
    file.close();
    
    return true;
}

bool HeaderWriter::writeStdArrayFormat(
    const std::string& outputPath,
    const std::vector<uint32_t>& spirvData,
    const std::string& arrayName
) {
    std::ofstream file(outputPath);
    if (!file.is_open()) {
        error_ = "Failed to open output file: " + outputPath;
        return false;
    }
    
    file << "#pragma once\n";
    file << "#include <array>\n";
    file << "#include <cstdint>\n\n";
    file << "inline constexpr std::array<uint32_t, " << spirvData.size() 
         << "> " << arrayName << " = {\n    ";
    
    for (size_t i = 0; i < spirvData.size(); ++i) {
        file << "0x" << std::hex << std::setw(8) << std::setfill('0') 
             << spirvData[i];
        if (i < spirvData.size() - 1) {
            file << ", ";
        }
        if ((i + 1) % 8 == 0 || i == spirvData.size() - 1) {
            file << "\n    ";
        }
    }
    
    file << "};\n";
    file.close();
    
    return true;
}
