#include <iostream>

#include "cli/ArgParser.h"

// Milestone 2: real argument parsing, still no compression logic.
// main() stays deliberately thin - it only translates a CliOptions into
// console output for now. Later milestones replace the printouts below
// with an actual call into HuffmanCompressor.
int main(int argc, char* argv[]) {
    try {
        const cli::CliOptions options = cli::ArgParser::parse(argc, argv);

        std::cout << "Mode:   "
                   << (options.mode == cli::Mode::Compress ? "compress" : "decompress")
                   << "\n"
                   << "Input:  " << options.inputPath << "\n"
                   << "Output: " << options.outputPath << "\n"
                   << "(parsing OK - compression engine arrives in a later milestone)\n";
    } catch (const std::exception& e) {
        std::cerr << "Error: " << e.what() << "\n";
        return 1;
    }

    return 0;
}