//
// Created by kucer on 01.05.2026.
//

#pragma once

#include <string>
#include <memory>
#include <algorithm>
#include <iostream>
#include <sstream>

#include "csv_exception.h"

namespace csv {
    class CSVCol {
        std::string M_header{};
        std::unique_ptr<std::string[]> M_rows = nullptr; // мб заменить на shared_ptr, чтобы при копировании,
                                                         // передавалсь эта ссылка, и при уничтожении объекта,
                                                         // там срабатывал счетчик ссылок,
                                                         // и нормально удалялся объект
        size_t M_size = 0;
        size_t M_cap = 0;
    public:
        CSVCol() = default;

        CSVCol(const CSVCol& other) : M_header(other.M_header), M_size(other.M_size), M_cap(other.M_cap) {
            if (other.M_rows) {
                M_rows = std::make_unique<std::string[]>(M_cap);

                std::copy_n(M_rows.get(), other.M_size, other.M_rows.get());
            }
        }

        CSVCol(CSVCol&& other) noexcept = default;

        CSVCol& operator=(const CSVCol& other) {
            if (this != &other) {
                M_header = other.M_header;
                M_size = other.M_size;
                M_cap = other.M_cap;

                if (other.M_rows) {
                    M_rows = std::make_unique<std::string[]>(M_cap);
                    std::copy_n(M_rows.get(), other.M_size, other.M_rows.get());
                } else
                    M_rows.reset();
            }
            return *this;
        }

        CSVCol& operator=(CSVCol&& other) noexcept = default;

        explicit CSVCol(std::string name) : M_header(std::move(name)) {}

        template<typename T>
        CSVCol(std::string header, std::initializer_list<T> lst) : M_header(std::move(header)) {
            for (const T& x: lst) {
                std::ostringstream oss;
                oss << x;
                push(oss.str());
            }
        }

        std::string& operator[](size_t idx) const {
            if (idx >= M_size)
                throw CSVException::format("Index '{}' is more than column size\n", idx);

            return M_rows[idx];
        }

        void push(const std::string& val) {
            if (M_rows == nullptr) {
                M_cap = 2;
                M_rows = std::make_unique<std::string[]>(M_cap);
            }

            if (M_size + 1 >= M_cap) {
                M_cap *= 2;
                auto new_rows = std::make_unique<std::string[]>(M_cap);
                std::copy_n(M_rows.get(), M_size, new_rows.get());
                M_rows.reset();
                M_rows = std::move(new_rows);
            }

            M_rows[M_size++] = val;
        }

        [[nodiscard]] size_t size() const {
            return M_size;
        }

        [[nodiscard]] std::string get_header() const {
            return M_header;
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

        class CSVIter {
        public:
            using iterator_category = std::random_access_iterator_tag;
            using value_type = std::string;
            using difference_type = std::ptrdiff_t;
            using pointer = std::string*;
            using reference = std::string&;

            CSVIter(pointer ptr) : M_ptr(ptr) {}

            reference operator*() const { return *M_ptr; }
            pointer operator->() const { return M_ptr; }

            CSVIter& operator++() { M_ptr++; return *this; }
            CSVIter operator++(int) { CSVIter tmp = *this; ++(*this); return tmp; }

            CSVIter& operator--() { M_ptr--; return *this; }
            CSVIter operator--(int) { CSVIter tmp = *this; --(*this); return tmp; }

            CSVIter operator+(int a) const { return M_ptr + a; }
            CSVIter operator-(int a) const { return M_ptr - a; }

            CSVIter& operator+=(int a) { M_ptr += a; return *this; }
            CSVIter& operator-=(int a) { M_ptr -= a; return *this; }

            CSVIter operator[](size_t idx) const { return &M_ptr[idx]; }

            friend bool operator==(const CSVIter &a, const CSVIter &b) { return a.M_ptr == b.M_ptr; }
            friend bool operator!=(const CSVIter &a, const CSVIter &b) { return a.M_ptr != b.M_ptr; }
        private:
            pointer M_ptr;
        };

        [[nodiscard]] CSVIter begin() const { return CSVIter{ M_rows.get() }; }
        [[nodiscard]] CSVIter end() const { return CSVIter{ M_rows.get() + M_size }; }

        ~CSVCol() {
            M_rows.reset();
            M_cap = 0;
            M_size = 0;
        }
    };
}
