#include "io/FileReader.h"

#include <fstream>
#include <stdexcept>

namespace io {

std::vector<unsigned char> FileReader::readAll(const std::string& path) {
    // ios::binary is the whole reason this works identically for a .txt
    // and a .jpg - without it, some platforms translate line endings on
    // read, silently corrupting non-text data.
    // ios::ate seeks to the end immediately so tellg() gives us the size
    // up front, letting us allocate the buffer in one shot instead of
    // growing it as we read.
    std::ifstream file(path, std::ios::binary | std::ios::ate);
    if (!file) {
        throw std::runtime_error("cannot open file for reading: " + path);
    }

    const std::streamsize size = file.tellg();
    if (size < 0) {
        throw std::runtime_error("failed to determine size of file: " + path);
    }

    file.seekg(0, std::ios::beg);

    std::vector<unsigned char> buffer(static_cast<size_t>(size));
    if (size > 0) {
        if (!file.read(reinterpret_cast<char*>(buffer.data()), size)) {
            throw std::runtime_error("failed to read file contents: " + path);
        }
    }

    return buffer;
}

} // namespace io