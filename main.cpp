#include "csv.h"

void print_vec(const std::vector<std::string>& vec) {
    std::cout << std::endl;

    for (const auto& x: vec) {
        std::cout << x << std::endl;
    }

    std::cout << std::endl;
}

int main() {
    csv::CSVTable table = csv::from_file(std::string("C:/Users/kucer/CLionProjects/vs_code_c/second_project/csv_project/people-100.csv"), ',');
    table.debug();
    csv::to_file(table, "my_table.csv", ',');

    csv::CSVTable new_table = csv::from_file(std::string("C:/Users/kucer/CLionProjects/vs_code_c/second_project/csv_project/cmake-build-debug/my_table.csv"), ',');
    new_table.debug();
    csv::to_file(new_table, "new_table.csv", ',');

    new_table[0].debug();
    csv::to_file(new_table[0], "col.csv");
}