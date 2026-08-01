#include "cli/ArgParser.h"

#include <algorithm>
#include <cctype>
#include <sstream>
#include <stdexcept>

namespace cli {

namespace {

// Lowercases a string so "Compress", "COMPRESS", "compress" all match.
std::string toLower(const std::string& s) {
    std::string result = s;
    std::transform(result.begin(), result.end(), result.begin(),
                    [](unsigned char c) { return static_cast<char>(std::tolower(c)); });
    return result;
}

} // namespace

std::string ArgParser::usage() {
    std::ostringstream out;
    out << "Smart File Compression Utility\n\n"
        << "Usage:\n"
        << "  sfc compress   <input-file> <output-file>\n"
        << "  sfc decompress <input-file> <output-file>\n\n"
        << "Examples:\n"
        << "  sfc compress input.txt output.huff\n"
        << "  sfc decompress output.huff restored.txt\n";
    return out.str();
}

CliOptions ArgParser::parse(int argc, char* argv[]) {
    // argv[0] is the program name, so a valid call has exactly 4 entries:
    // sfc <mode> <input> <output>
    if (argc != 4) {
        throw std::invalid_argument(
            "expected 3 arguments (mode, input file, output file), got " +
            std::to_string(argc - 1) + "\n\n" + usage());
    }

    const std::string modeArg = toLower(argv[1]);
    Mode mode;
    if (modeArg == "compress") {
        mode = Mode::Compress;
    } else if (modeArg == "decompress") {
        mode = Mode::Decompress;
    } else {
        throw std::invalid_argument(
            "unknown mode '" + std::string(argv[1]) +
            "' (expected 'compress' or 'decompress')\n\n" + usage());
    }

    const std::string inputPath = argv[2];
    const std::string outputPath = argv[3];

    if (inputPath.empty() || outputPath.empty()) {
        throw std::invalid_argument("input and output paths cannot be empty\n\n" + usage());
    }

    return CliOptions{mode, inputPath, outputPath};
}

} // namespace cli