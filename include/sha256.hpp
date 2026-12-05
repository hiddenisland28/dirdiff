#pragma once

#include <array>
#include <cstddef>
#include <cstdint>
#include <filesystem>
#include <string>

class SHA256 {
public:
    SHA256();

    void update(const unsigned char* data, std::size_t length);
    void update(const std::string& text);

    std::array<unsigned char, 32> final();

    static std::string toHex(const std::array<unsigned char, 32>& digest);
    static std::string hashString(const std::string& text);
    static std::string hashFile(const std::filesystem::path& path);

private:
    void transform(const unsigned char* data);

    std::uint32_t state_[8];
    std::uint64_t totalBytes_;
    unsigned char buffer_[64];
    std::size_t bufferLength_;
    bool finalized_;
    std::array<unsigned char, 32> digest_;
};
