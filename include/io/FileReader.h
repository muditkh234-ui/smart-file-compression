#ifndef IO_FILEREADER_H
#define IO_FILEREADER_H

#include <string>
#include <vector>

namespace io {

// Reads files as raw bytes, with no assumption about their content.
// This is what makes the whole pipeline work on both text and binary
// files identically - everything downstream just sees a byte buffer.
class FileReader {
public:
    // Reads the entire file at `path` into memory.
    // Returns an empty vector for a genuinely empty file (that's not an
    // error at this layer - whether an empty input is *meaningful* is a
    // decision for the compressor, not the file reader).
    // Throws std::runtime_error if the file cannot be opened or read
    // (missing file, no permission, path is a directory, etc.).
    static std::vector<unsigned char> readAll(const std::string& path);
};

} // namespace io

#endif // IO_FILEREADER_H