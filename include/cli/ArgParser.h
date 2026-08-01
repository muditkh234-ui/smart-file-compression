#ifndef CLI_ARGPARSER_H
#define CLI_ARGPARSER_H

#include <string>

namespace cli {

// The two operations this tool supports. An enum class (not a plain enum)
// so "Mode::Compress" can't accidentally compare equal to an unrelated int.
enum class Mode {
    Compress,
    Decompress
};

// Plain data produced by parsing argv - no behavior, just the parsed result.
struct CliOptions {
    Mode mode;
    std::string inputPath;
    std::string outputPath;
};

// Parses and validates command-line arguments into a CliOptions.
// This class has one job: turn argv into a CliOptions or fail clearly.
// It does not touch the filesystem and does not know anything about
// compression - that separation is what keeps it independently testable.
class ArgParser {
public:
    // Throws std::invalid_argument with a human-readable message if
    // argc/argv don't match the expected "sfc <mode> <input> <output>" form.
    static CliOptions parse(int argc, char* argv[]);

    // Returns the usage string shown on --help or on a parse error.
    static std::string usage();
};

} // namespace cli

#endif // CLI_ARGPARSER_H