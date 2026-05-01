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
#include <memory>
#include <format>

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
    class CSVException : public std::runtime_error {
    public:
        explicit CSVException(const std::string& message)
            : std::runtime_error(message) {}

        template<typename... Args>
        static CSVException format(std::format_string<Args...> fmt, Args&&... args) {
            return CSVException(std::format(fmt, std::forward<Args>(args)...));
        }
    };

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

    class CSVTable {
        std::string M_name;
        std::vector<std::string> M_headers; // в будущем желательно все vector и string заменить на указатели, а то много занимают места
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