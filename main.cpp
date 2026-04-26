#include "csv.h"

int main() {
    csv::CSVTable table = csv::from_file(std::string("C:/Users/kucer/CLionProjects/vs_code_c/second_project/csv_project/people-100.csv"), ',');
    table.debug();
}