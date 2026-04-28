#include "csv.h"

void print_vec(const std::vector<std::string>& vec) {
    std::cout << std::endl;

    for (const auto& x: vec) {
        std::cout << x << std::endl;
    }

    std::cout << std::endl;
}

int main() {
    csv::CSVTable table = csv::from_file("customers-100000.csv", ',');
    table.debug();
    csv::to_file(table, "new_customers.csv", ',');

    table[0].debug();
}