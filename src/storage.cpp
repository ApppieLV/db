#include "storage.h"
#include <cstdint>
#include <vector>
#include <iostream>
#include <fstream>

using namespace std;

void writeColumn(const std::filesystem::path &path, const std::vector<uint64_t> &data) {
    char magic_bytes[] = {'M', 'Y', 'D', 'B'};
    const uint8_t version = 1;
    ofstream file;

    file.open(path, fstream::binary);

    uint64_t count = data.size();

    if (file.is_open()) {
        file.write(magic_bytes, 4);
        file.write(reinterpret_cast<const char *>(&version), sizeof(version));
        file.write(reinterpret_cast<const char *>(&count), sizeof(count));
        if (!data.empty()) {
            file.write(reinterpret_cast<const char *>(data.data()), count * sizeof(uint64_t));
        }
    } else {
        throw std::runtime_error("Cannot open file for writing");
    }
}

std::vector<uint64_t> readColumn(const std::filesystem::path &path) {
    std::ifstream file(path, std::ios::binary);
    vector<uint64_t> data;

    if (file.is_open()) {
        const uint8_t magic_bytes_capacity = 4;
        char magic_bytes[magic_bytes_capacity];
        file.read(magic_bytes, magic_bytes_capacity);

        if (std::string_view(magic_bytes, magic_bytes_capacity) != "MYDB") {
            throw std::runtime_error("File extension is broken");
        }

        uint8_t version = 0;
        file.read(reinterpret_cast<char *>(&version), 1);

        if (version != 1) {
            throw std::runtime_error("File extension version is broken");
        }

        uint64_t count = 0;
        file.read(reinterpret_cast<char *>(&count), sizeof(count));

        data.resize(count);

        if (count > 0) {
            file.read(reinterpret_cast<char *> (data.data()), count * sizeof(uint64_t));
        }
    } else {
        throw std::runtime_error("Cannot open file for reading");
    }

    return data;
}
