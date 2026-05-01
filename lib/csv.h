#pragma once

// FIRST NO AI PROJECT

#include <filesystem>
#include <fstream>

#include "csv_exception.h"
#include "csv_column.h"
#include "csv_table.h"

inline std::string vec_str_to_str(const std::vector<std::string>& vec, char delim) {
    std::string buff{};

    for (const auto& x: vec)
        buff += x + delim;

    buff.erase(buff.end() - 1, buff.end());

    return buff;
}

inline std::vector<std::string> split_line(const std::string& line, const char delim) {
    std::vector<std::string> out{};
    std::string token{};
    bool in_quotes = false;

    for (size_t i = 0; i < line.length(); i++) {
        char c = line[i];

        if (c == '"') {
            in_quotes = !in_quotes;
            token += c;
        }
        else if (c == delim && !in_quotes) {
            out.push_back(token);
            token.clear();
        }
        else
            token += c;
    }

    out.push_back(token);

    return out;
}

namespace csv {
    inline CSVTable from_file(const std::string& path, char delim) {
        std::ifstream in(path);
        std::string line;

        if (!in.is_open())
            throw CSVException::format("File is closed, can`t read csv from {}\n", path);

        if (!std::getline(in, line))
            throw CSVException::format("Csv file is empty by path {}\n", path);

        std::vector<std::string> headers = split_line(line, delim);
        size_t table_size = headers.size();

        auto cols = std::make_unique<CSVCol[]>(table_size);

        for (size_t i = 0; i < table_size; i++)
            cols[i] = CSVCol(headers[i]);

        while (std::getline(in, line)) {
            std::vector<std::string> values = split_line(line, delim);

            for (size_t i = 0; i < values.size() && i < table_size; i++)
                cols[i].push(values[i]);
        }

        std::filesystem::path p = path;
        std::string name = p.filename().string();

        if (name.size() >= 4)
            name.erase(name.end() - 4, name.end());

        return CSVTable{std::move(cols), table_size, headers, name};
    }

    inline void to_file(const CSVCol& col, const std::string& path) {
        std::ofstream csv_file(path);

        if (!csv_file.is_open())
            throw CSVException::format("Can`t open file {}\n", path);

        csv_file << col.get_header() << std::endl;

        for (const std::string& raw: col)
            csv_file << raw << std::endl;

        csv_file.close();
    }

    inline void to_file(const CSVTable& table, const std::string& path, char delim) {
        std::ofstream csv_file(path);

        if (!csv_file.is_open())
            throw CSVException::format("Can`t open file {}\n", path);

        csv_file << vec_str_to_str(table.get_headers(), delim) << std::endl;

        size_t col_size = table[0].size();

        for (size_t i = 0; i < col_size; i++)
            csv_file << vec_str_to_str(table.get_row(i), delim) << std::endl;

        csv_file.close();
    }
}