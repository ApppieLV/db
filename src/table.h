#ifndef DB_TABLE_H
#define DB_TABLE_H
#include <filesystem>
#include <unordered_map>

enum class ColumnType {
    UInt64
};

struct ColumnSchema {
    std::string name;
    ColumnType type;
};

class Table {
private:
    std::filesystem::path path;
    std::string name;
    std::vector<ColumnSchema> columns;
    std::unordered_map<std::string, std::vector<uint64_t>> buffer;
    uint64_t part_counter = 0;

    void create_table_meta();
    void clear();
    std::string get_column_type_name(const ColumnType &type);

public:
    Table(const std::filesystem::path &path, const std::string &name, const std::vector<ColumnSchema> &columns);
    void create_table();
    void insert(const std::vector<uint64_t> &row);
    void flush();
    uint64_t select_sum(const std::string &column_name) const;
};


#endif //DB_TABLE_H
