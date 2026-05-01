#include "csv.h"

void print_vec(const std::vector<std::string>& vec) {
    std::cout << std::endl;

    for (const auto& x: vec) {
        std::cout << x << std::endl;
    }

    std::cout << std::endl;
}

int main() {
    csv::CSVTable table = csv::from_file("people-100.csv", ',');
    table["Index"].debug();
    // auto _ = table.get_row(1000); check exception
}