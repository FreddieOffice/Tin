#include "Tin/TinPCH.hpp"
#include "Tin/Core/Utils.hpp"

namespace Tin::Utils {
    std::string ReadFile(const std::string& filepath) {
        std::fstream file(filepath, std::ios::in | std::ios::binary | std::ios::ate);

        if (file) {
            std::string contents;
            contents.resize(file.tellg());

            file.seekg(0, std::ios::beg);
            file.read(&contents[0], contents.size());
            file.close();

            return contents;
        } else {
            Logger::Error("Failed to read file {}", filepath);
            return "";
        }
    }
}
