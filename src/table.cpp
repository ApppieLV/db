#include "table.h"
#include <fstream>
#include <iostream>
#include "storage.h"


Table::Table(const std::filesystem::path &path, const std::string &name, const std::vector<ColumnSchema> &columns) {
    this->path = path;
    this->name = name;
    this->columns = columns;
}

void Table::create_table() {
    std::filesystem::create_directories(path / name);

    // init empty vectors at buffers to avoid an error when sum
    for (const ColumnSchema &column : this->columns) {
        buffer[column.name];
    }

    create_table_meta();
}

void Table::create_table_meta() {
    std::ofstream file;

    file.open(path / name / "data.meta");

    if (file.is_open()) {
        for (const ColumnSchema &column: columns) {
            file << column.name << ":" << get_column_type_name(column.type) << "\n";
        }
    } else {
        throw std::runtime_error("Cannot open file for writing");
    }
}

void Table::insert(const std::vector<uint64_t> &row) {
    if (row.size() != columns.size()) {
        throw std::invalid_argument("Count of values is not equal to count of columns");
    }

    for (size_t i = 0; i < columns.size(); i++) {
        this->buffer[columns[i].name].push_back(row[i]);
    }
}

void Table::flush() {
    if (columns.empty() || buffer.empty() || buffer.begin()->second.empty()) {
        return;
    }

    std::filesystem::path dir_path = path / name / ("part_" + std::to_string(part_counter));
    std::filesystem::create_directories(dir_path);

    for (const auto &column: columns) {
        writeColumn((dir_path / (column.name + ".bin")),
                    this->buffer.at(column.name));
    }

    this->part_counter++;

    clear();
}

void Table::clear() {
    for (auto &buffer: this->buffer) {
        buffer.second.clear();
    }
}

uint64_t Table::select_sum(const std::string &column_name) const {
    if (!this->buffer.contains(column_name)) {
        throw std::invalid_argument("Passed column is missing");
    }

    uint64_t total = 0;

    for (uint64_t i = 0; i < part_counter; i++) {
        std::filesystem::path file_path = path / name / ("part_" + std::to_string(i)) / (column_name + ".bin");

        std::vector<uint64_t> result = readColumn(file_path);

        for (const uint64_t &cell_value : result) {
            total += cell_value;
        }
    }

    const auto &buffer_vector = this->buffer.at(column_name);

    for (const uint64_t &cell_value : buffer_vector) {
        total += cell_value;
    }


    return total;
}

std::string Table::get_column_type_name(const ColumnType &type) {
    switch (type) {
        case ColumnType::UInt64:
            return "uint64_t";

        default:
            return "";
    }
}
