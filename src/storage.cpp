#include "storage.h"
#include <cstdint>
#include <vector>
#include <iostream>
#include <fstream>

using namespace std;

void writeColumn(const std::filesystem::path& path, const std::vector<uint64_t>& data) {
    char magic_bytes[] = {'M', 'Y', 'D', 'B'};
    const uint8_t version = 1;
    ofstream file;

    file.open(path, fstream::binary);

    uint64_t data_size = data.size();

    if (file.is_open()) {
        file.write(magic_bytes, 4);
        file.write(reinterpret_cast<const char *>(&version), sizeof(version));
        file.write(reinterpret_cast<const char *>(&data_size), sizeof(data_size));
        if (!data.empty()) {
            file.write(reinterpret_cast<const char *>(data.data()), data_size * sizeof(uint64_t));
        }
    } else {
        throw std::runtime_error("Cannot open file for writing");
    }
}
