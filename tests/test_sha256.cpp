#include "sha256.hpp"

#include <filesystem>
#include <fstream>
#include <iostream>

namespace fs = std::filesystem;

int main() {
    if (SHA256::hashString("") !=
        "e3b0c44298fc1c149afbf4c8996fb92427ae41e4649b934ca495991b7852b855") {
        std::cerr << "FAIL: empty string hash\n";
        return 1;
    }
    if (SHA256::hashString("abc") !=
        "ba7816bf8f01cfea414140de5dae2223b00361a396177a9cb410ff61f20015ad") {
        std::cerr << "FAIL: abc hash\n";
        return 1;
    }

    fs::path path = fs::temp_directory_path() / "dirdiff-sha256-test.txt";
    {
        std::ofstream file(path, std::ios::binary);
        file << "abc";
    }
    if (SHA256::hashFile(path) !=
        "ba7816bf8f01cfea414140de5dae2223b00361a396177a9cb410ff61f20015ad") {
        std::cerr << "FAIL: file hash\n";
        fs::remove(path);
        return 1;
    }
    fs::remove(path);

    std::cout << "sha256 tests passed\n";
    return 0;
}
