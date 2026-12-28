#ifndef DATABASE_STORAGE_H
#define DATABASE_STORAGE_H
#include <vector>
#include <filesystem>

void writeColumn(const std::filesystem::path& path, const std::vector<uint64_t>& data);
void readColumn();

#endif //DATABASE_STORAGE_H
