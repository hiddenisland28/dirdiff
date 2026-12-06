#include "dirdiff.hpp"

#include <iostream>
#include <string>
#include <vector>

namespace {

void printUsage() {
    std::cout << "Usage: dirdiff [options] LEFT_DIRECTORY RIGHT_DIRECTORY\n"
                 "\n"
                 "Compare two directory trees recursively.\n"
                 "\n"
                 "Options:\n"
                 "  -h, --help     Show this help message\n"
                 "      --version  Show version information\n"
                 "      --hashes   Print SHA-256 hashes for differing files\n"
                 "      --summary  Print the number of differences found\n";
}

} // namespace

int main(int argc, char** argv) {
    CompareOptions options;
    std::vector<std::string> positional;

    for (int i = 1; i < argc; ++i) {
        std::string argument = argv[i];
        if (argument == "-h" || argument == "--help") {
            printUsage();
            return 0;
        }
        if (argument == "--version") {
            std::cout << "dirdiff 0.1.0\n";
            return 0;
        }
        if (argument == "--hashes") {
            options.showHashes = true;
            continue;
        }
        if (argument == "--summary") {
            options.showSummary = true;
            continue;
        }
        if (argument.rfind("-", 0) == 0) {
            std::cerr << "dirdiff: unknown option: " << argument << '\n';
            return 2;
        }
        positional.push_back(argument);
    }

    if (positional.size() != 2) {
        printUsage();
        return 2;
    }

    return compareDirectories(positional[0], positional[1], std::cout, options);
}
