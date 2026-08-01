#include <iostream>

#include "cli/ArgParser.h"
#include "io/FileReader.h"

// Milestone 3: real file reading added. Still no Huffman logic -
// this just proves bytes can be read off disk correctly (any file type,
// including empty files) before we build anything that processes them.
int main(int argc, char* argv[]) {
    try {
        const cli::CliOptions options = cli::ArgParser::parse(argc, argv);

        std::cout << "Mode:   "
                   << (options.mode == cli::Mode::Compress ? "compress" : "decompress")
                   << "\n"
                   << "Input:  " << options.inputPath << "\n"
                   << "Output: " << options.outputPath << "\n";

        const std::vector<unsigned char> bytes = io::FileReader::readAll(options.inputPath);
        std::cout << "Read " << bytes.size() << " byte(s) from " << options.inputPath << "\n"
                   << "(FileReader OK - encoding/decoding arrives in later milestones)\n";
    } catch (const std::exception& e) {
        std::cerr << "Error: " << e.what() << "\n";
        return 1;
    }

    return 0;
}