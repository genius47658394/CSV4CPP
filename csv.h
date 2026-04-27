#pragma once

// FIRST NO AI PROJECT

#include <filesystem>
#include <string>
#include <iostream>
#include <fstream>
#include <sstream>
#include <algorithm>
#include <stdexcept>
#include <utility>
#include <vector>

inline bool contain(const std::string& str, char c) {
    return str.find(c) != std::string::npos;
}

inline std::vector<std::string> split_line(const std::string& line, const char delim) {
    std::vector<std::string> out{};
    std::stringstream ss(line);
    std::string token{};
    std::string buff{};

    while (std::getline(ss, token, delim)) {
        if (!buff.empty() && contain(token, '\"')) {
            buff += token;
            out.push_back(buff);
            continue;
        }
        if (contain(token, '\"')) {
            buff += token;
            continue;
        }
        out.push_back(token);
    }

    return out;
}

namespace csv {
    class CSVCol {
    private:
        std::string M_header{};
        std::string* M_rows = nullptr;  
        size_t M_size = 0;
        size_t M_cap = 0;
    public:
        CSVCol() = default;

        explicit CSVCol(std::string name) : M_header(std::move(name)) {}

        template<typename T>
        CSVCol(std::string  header, std::initializer_list<T> lst) : M_header(std::move(header)) {
            for (const T& x: lst) {
                std::ostringstream oss;
                oss << x;
                push(oss.str());
            }
        }

        void push(const std::string& val) {
            if (M_rows == nullptr) {
                M_cap = 2;
                M_rows = new std::string[M_cap];
            }

            if (M_size + 1 >= M_cap) {
                M_cap *= 2;
                auto* new_rows = new std::string[M_cap];
                std::copy_n(M_rows, M_size, new_rows);
                delete[] M_rows;
                M_rows = new_rows;
            }

            M_rows[M_size++] = val;
        }

        void debug() const {
            std::cout << "Column header: "             << M_header << std::endl;
            std::cout << "Column header size: "        << M_size   << std::endl;
            std::cout << "Column header capacity: "    << M_cap    << std::endl;
            std::cout << std::endl;

            for (size_t i = 0; i < M_size; i++) 
                std::cout << '[' << i << "] " << M_rows[i] << std::endl;

            std::cout << std::endl;
        }

        ~CSVCol() {
            delete[] M_rows;
            M_cap = 0;
            M_size = 0;
        }
    };

    class CSVTable {
    private:
        std::string M_name;
        std::vector<std::string> M_headers; // в будущем желательно все vector и string заменить на указатели, а то много занимают места
        CSVCol* M_cols = nullptr;
        size_t M_size = 0;
        size_t M_cap = 0;
    public:
        CSVTable() = default;

        explicit CSVTable(std::string name): M_name(std::move(name)) {}
        CSVTable(CSVCol* cols, size_t size, std::vector<std::string> headers, std::string  name) :
            M_name(std::move(name)), M_headers(std::move(headers)), M_cols(cols), M_size(size), M_cap(size) {}

        CSVTable(const CSVTable&) = delete;
        CSVTable(CSVTable&&) = default;

        CSVTable& operator=(const CSVTable&) = delete;
        CSVTable& operator=(CSVTable&&) = default;

        void push(const CSVCol& col) {
            if (M_cols == nullptr) {
                M_cap = 2;
                M_cols = new CSVCol[M_cap];
            }
            if (M_size + 1 >= M_cap) {
                M_cap *= 2;
                auto* new_cols = new CSVCol[M_cap];
                std::copy_n(M_cols, M_size, new_cols);
                delete[] M_cols;
                M_cols = new_cols;
            }
            M_cols[M_size++] = col;
        }

        void debug() const {
            std::cout << "Table name: "     << M_name << std::endl;
            std::cout << "Table size: "     << M_size << std::endl;
            std::cout << "Table capacity: " << M_cap  << std::endl;
            std::cout << std::endl;

            for (size_t i = 0; i < M_size; i++) 
                M_cols[i].debug();

            std::cout << std::endl;
        }

        ~CSVTable() {
            delete[] M_cols;
            M_size = 0;
            M_cap = 0;
        }
    };

    inline CSVTable from_file(const std::string& path, char delim) {
        std::ifstream in(path);
        std::string line;

        if (!in.is_open())
            throw std::runtime_error("File is closed, can`t read csv from it\n");

        if (!std::getline(in, line)) 
            throw std::runtime_error("Csv file is empty\n");
        
        std::vector<std::string> headers = split_line(line, delim);    

        auto* cols = new CSVCol[headers.size()];

        for (size_t i = 0; i < headers.size(); i++)
            cols[i] = CSVCol(headers[i]);
        
        while (std::getline(in, line)) {
            std::vector<std::string> values = split_line(line, delim);

            for (size_t i = 0; i < values.size(); i++) 
                cols[i].push(values[i]);
        }

        std::filesystem::path p = path;

        std::string name = p.filename().string();
        name.erase(name.end() - 4, name.end());

        CSVTable table = CSVTable(cols, headers.size(), headers, name);

        in.close();

        return table;
    }

    void to_file(const CSVCol& col, const std::string& path) {
        // TODO: implement function to convert data in csv col in file .csv
    }

    void to_file(const CSVTable& table, const std::string& path) {
        // TODO: implement function to convert data in csv table in file .csv
    }
}