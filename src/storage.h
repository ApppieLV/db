#ifndef DATABASE_STORAGE_H
#define DATABASE_STORAGE_H
#include <vector>
#include <filesystem>

void writeColumn(const std::filesystem::path& path, const std::vector<uint64_t>& data);
std::vector<uint64_t> readColumn(const std::filesystem::path& path);

#endif //DATABASE_STORAGE_H
