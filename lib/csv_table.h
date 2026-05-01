//
// Created by kucer on 01.05.2026.
//

#pragma once
#include <string>
#include <vector>
#include <memory>
#include <iostream>

#include "csv_column.h"

namespace csv {
    class CSVTable {
        std::string M_name;
        std::vector<std::string> M_headers; // в будущем желательно все vector и string заменить на указатели,
                                            // а то много занимают места

        std::unique_ptr<CSVCol[]> M_cols = nullptr;
        size_t M_size = 0;
        size_t M_cap = 0;
    public:
        CSVTable() = default;

        explicit CSVTable(std::string name): M_name(std::move(name)) {}
        CSVTable(std::unique_ptr<CSVCol[]> cols, size_t size, std::vector<std::string> headers, std::string name) :
            M_name(std::move(name)),
            M_headers(std::move(headers)),
            M_cols(std::move(cols)),
            M_size(size),
            M_cap(size) {}

        CSVTable(const CSVTable&) = delete;
        CSVTable(CSVTable&&) = default;

        CSVTable& operator=(const CSVTable&) = delete;
        CSVTable& operator=(CSVTable&&) = default;

        CSVCol& operator[](size_t idx) const {
            if (idx >= M_size)
                throw CSVException::format("Index '{}' is more than table size\n", idx);

            return M_cols[idx];
        }

        CSVCol& operator[](const std::string& header) {
            for (size_t i = 0; i < M_size; i++)
                if (header == M_headers[i])
                    return M_cols[i];

            throw CSVException::format("Column isn`t exist by header '{}'\n", header);

            /*
             * in future add creation of CSVCol by header
             * rn only throwing exception
             */
        }

        void push(const CSVCol& col) {
            if (M_cols == nullptr) {
                M_cap = 2;
                M_cols = std::make_unique<CSVCol[]>(M_cap);
            }

            if (M_size + 1 >= M_cap) {
                M_cap *= 2;
                auto new_cols = std::make_unique<CSVCol[]>(M_cap);
                std::copy_n(M_cols.get(), M_size, new_cols.get());
                M_cols.reset();
                M_cols = std::move(new_cols);
            }

            M_cols[M_size++] = col;
        }

        [[nodiscard]] size_t size() const {
            return M_size;
        }

        [[nodiscard]] std::vector<std::string> get_headers() const {
            return M_headers;
        }

        [[nodiscard]] std::vector<std::string> get_row(size_t idx) const {
            if (idx > this->operator[](0).size())
                throw CSVException::format("Error in function get_row, index '{}' is more than col size\n", idx);

            std::vector<std::string> out;

            for (size_t i = 0; i < M_size; i++)
                out.push_back(this->operator[](i)[idx]);

            return out;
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

        class CSVIterT {
        public:
            using iterator_category = std::random_access_iterator_tag;
            using value_type = CSVCol;
            using difference_type = std::ptrdiff_t;
            using pointer = CSVCol*;
            using reference = CSVCol&;

            CSVIterT(pointer ptr) : M_ptr(ptr) {}

            reference operator*() const { return *M_ptr; }
            pointer operator->() const { return M_ptr; }

            CSVIterT& operator++() { M_ptr++; return *this; }
            CSVIterT operator++(int) { CSVIterT tmp = *this; ++(*this); return tmp; }

            CSVIterT& operator--() { M_ptr--; return *this; }
            CSVIterT operator--(int) { CSVIterT tmp = *this; --(*this); return tmp; }

            CSVIterT operator+(int a) const { return M_ptr + a; }
            CSVIterT operator-(int a) const { return M_ptr - a; }

            CSVIterT& operator+=(int a) { M_ptr += a; return *this; }
            CSVIterT& operator-=(int a) { M_ptr -= a; return *this; }

            CSVIterT operator[](size_t idx) const { return &M_ptr[idx]; }

            friend bool operator==(const CSVIterT &a, const CSVIterT &b) { return a.M_ptr == b.M_ptr; }
            friend bool operator!=(const CSVIterT &a, const CSVIterT &b) { return a.M_ptr != b.M_ptr; }
        private:
            pointer M_ptr;
        };

        [[nodiscard]] CSVIterT begin() const { return CSVIterT{ M_cols.get() }; }
        [[nodiscard]] CSVIterT end() const { return CSVIterT{ M_cols.get() + M_size }; }

        ~CSVTable() {
            M_cols.reset();
            M_size = 0;
            M_cap = 0;
        }
    };
}
