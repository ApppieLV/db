#include "table.h"
#include <fstream>
#include <iostream>


Table::Table(const std::filesystem::path &path, const std::string &name, const std::vector<ColumnSchema> &columns) {
    this->path = path;
    this->name = name;
    this->columns = columns;
}

void Table::create_table() {
    std::filesystem::create_directories(path / name);

    create_table_meta();
}

void Table::create_table_meta() {
    std::ofstream file;

    file.open(path / name / "data.meta", std::fstream::binary);

    if (file.is_open()) {
        for (const ColumnSchema& column: columns) {
            file << column.name << ":" << get_column_type_name(column.type) << "\n";
        }
    } else {
        throw std::runtime_error("Cannot open file for writing");
    }
}

std::string Table::get_column_type_name(const ColumnType &type) {
    switch (type) {
        case ColumnType::UInt64:
            return "uint64_t";

        default:
            return "";
    }
}
