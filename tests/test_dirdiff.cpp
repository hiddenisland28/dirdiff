#include "dirdiff.hpp"

#include <filesystem>
#include <fstream>
#include <iostream>
#include <sstream>

namespace fs = std::filesystem;

namespace {

void writeFile(const fs::path& path, const std::string& content) {
    fs::create_directories(path.parent_path());
    std::ofstream file(path, std::ios::binary);
    file << content;
}

} // namespace

int main() {
    fs::path base = fs::temp_directory_path() / "dirdiff-test-data";
    fs::remove_all(base);
    fs::create_directories(base / "left");
    fs::create_directories(base / "right");

    {
        std::ostringstream output;
        int result = compareDirectories(base / "left", base / "right", output);
        if (result != 0 || !output.str().empty()) {
            std::cerr << "FAIL: identical empty directories\n" << output.str();
            fs::remove_all(base);
            return 1;
        }
    }

    writeFile(base / "left" / "only-left.txt", "hello");
    {
        std::ostringstream output;
        int result = compareDirectories(base / "left", base / "right", output);
        if (result != 1 || output.str().find("Only in") == std::string::npos) {
            std::cerr << "FAIL: file only in left\n" << output.str();
            fs::remove_all(base);
            return 1;
        }
    }

    writeFile(base / "right" / "only-left.txt", "different");
    {
        std::ostringstream output;
        int result = compareDirectories(base / "left", base / "right", output);
        if (result != 1 || output.str().find("Files differ") == std::string::npos) {
            std::cerr << "FAIL: differing file\n" << output.str();
            fs::remove_all(base);
            return 1;
        }
    }

    writeFile(base / "right" / "only-left.txt", "hello");
    writeFile(base / "left" / "nested" / "same.txt", "same");
    writeFile(base / "right" / "nested" / "same.txt", "same");
    {
        std::ostringstream output;
        int result = compareDirectories(base / "left", base / "right", output);
        if (result != 0 || !output.str().empty()) {
            std::cerr << "FAIL: identical nested directories\n" << output.str();
            fs::remove_all(base);
            return 1;
        }
    }

    fs::create_directories(base / "left" / "type-path");
    writeFile(base / "right" / "type-path", "not a directory");
    {
        std::ostringstream output;
        int result = compareDirectories(base / "left", base / "right", output);
        if (result != 1 || output.str().find("Type mismatch") == std::string::npos) {
            std::cerr << "FAIL: type mismatch\n" << output.str();
            fs::remove_all(base);
            return 1;
        }
    }

    {
        CompareOptions options;
        options.showSummary = true;
        std::ostringstream output;
        int result = compareDirectories(base / "left", base / "right", output, options);
        if (result != 1 || output.str().find("difference") == std::string::npos) {
            std::cerr << "FAIL: summary output\n" << output.str();
            fs::remove_all(base);
            return 1;
        }
    }

    fs::remove_all(base);
    std::cout << "dirdiff tests passed\n";
    return 0;
}
