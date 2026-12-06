#pragma once

#include <filesystem>
#include <ostream>
#include <string>

namespace fs = std::filesystem;

struct CompareOptions {
    bool showHashes = false;
    bool showSummary = false;
};

int compareDirectories(const fs::path& left,
                      const fs::path& right,
                      std::ostream& output,
                      const CompareOptions& options = {});
