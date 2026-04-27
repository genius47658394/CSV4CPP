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
}