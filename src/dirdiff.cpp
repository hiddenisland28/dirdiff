#include "dirdiff.hpp"

#include "sha256.hpp"

#include <algorithm>
#include <map>
#include <sstream>

namespace {

namespace fs = std::filesystem;

struct FileInfo {
    enum class Type { Missing, Directory, Regular, Other };
    Type type = Type::Missing;
    std::uintmax_t size = 0;
};

using FileMap = std::map<std::string, FileInfo>;

const char* typeName(FileInfo::Type type) {
    switch (type) {
        case FileInfo::Type::Directory:
            return "directory";
        case FileInfo::Type::Regular:
            return "file";
        case FileInfo::Type::Other:
            return "other";
        default:
            return "missing";
    }
}

void collect(const fs::path& root, FileMap& output) {
    for (const auto& entry :
         fs::recursive_directory_iterator(root, fs::directory_options::skip_permission_denied)) {
        std::error_code error;
        std::string key = fs::relative(entry.path(), root).generic_string();
        FileInfo info;

        if (entry.is_directory(error)) {
            info.type = FileInfo::Type::Directory;
        } else if (entry.is_regular_file(error)) {
            info.type = FileInfo::Type::Regular;
            info.size = entry.file_size(error);
        } else {
            info.type = FileInfo::Type::Other;
        }
        output[key] = info;
    }
}

} // namespace

int compareDirectories(const fs::path& left,
                      const fs::path& right,
                      std::ostream& output,
                      const CompareOptions& options) {
    std::error_code error;
    if (!fs::exists(left, error) || !fs::is_directory(left, error)) {
        output << "dirdiff: not a directory: " << left << '\n';
        return 2;
    }
    if (!fs::exists(right, error) || !fs::is_directory(right, error)) {
        output << "dirdiff: not a directory: " << right << '\n';
        return 2;
    }

    FileMap leftFiles;
    FileMap rightFiles;
    try {
        collect(left, leftFiles);
        collect(right, rightFiles);
    } catch (const fs::filesystem_error& exception) {
        output << "dirdiff: " << exception.what() << '\n';
        return 2;
    }

    std::size_t differences = 0;
    auto leftIt = leftFiles.begin();
    auto rightIt = rightFiles.begin();

    while (leftIt != leftFiles.end() || rightIt != rightFiles.end()) {
        std::string key;
        bool inLeft = false;
        bool inRight = false;

        if (rightIt == rightFiles.end() ||
            (leftIt != leftFiles.end() && leftIt->first <= rightIt->first)) {
            key = leftIt->first;
            inLeft = true;
        }
        if (leftIt == leftFiles.end() ||
            (rightIt != rightFiles.end() && rightIt->first <= leftIt->first)) {
            key = rightIt->first;
            inRight = true;
        }

        if (inLeft && !inRight) {
            output << "Only in " << left << ": " << key << '\n';
            ++differences;
            ++leftIt;
        } else if (!inLeft && inRight) {
            output << "Only in " << right << ": " << key << '\n';
            ++differences;
            ++rightIt;
        } else {
            const FileInfo& leftInfo = leftIt->second;
            const FileInfo& rightInfo = rightIt->second;

            if (leftInfo.type != rightInfo.type) {
                output << "Type mismatch: " << key
                       << " (left: " << typeName(leftInfo.type)
                       << ", right: " << typeName(rightInfo.type) << ")\n";
                ++differences;
            } else if (leftInfo.type == FileInfo::Type::Regular) {
                if (leftInfo.size != rightInfo.size) {
                    output << "Files differ: " << key << " (" << leftInfo.size
                           << " bytes vs " << rightInfo.size << " bytes)\n";
                    ++differences;
                } else {
                    std::string leftHash;
                    std::string rightHash;
                    try {
                        leftHash = SHA256::hashFile(left / key);
                        rightHash = SHA256::hashFile(right / key);
                    } catch (const std::exception& exception) {
                        output << "dirdiff: " << exception.what() << '\n';
                        return 2;
                    }

                    if (leftHash != rightHash) {
                        output << "Files differ: " << key;
                        if (options.showHashes) {
                            output << " (" << leftHash << " vs " << rightHash << ")";
                        } else {
                            output << " (same size, different content)";
                        }
                        output << '\n';
                        ++differences;
                    }
                }
            }

            ++leftIt;
            ++rightIt;
        }
    }

    if (options.showSummary) {
        output << differences << (differences == 1 ? " difference found\n"
                                                    : " differences found\n");
    }

    return differences == 0 ? 0 : 1;
}
