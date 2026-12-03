#include "Employee.h"
#include <iostream>
#include <ostream>
#include <sstream>
#include <vector>

std::istream &operator>>(std::istream &is, Employee &employee) {
    std::string line;
    if (!std::getline(is, line)) {
        is.setstate(std::ios::failbit);
        return is;
    }
    std::istringstream input(line);
    std::vector<std::string> parameters;
    parameters.resize(3);
    input >> parameters[0] >> parameters[1] >> parameters[2];

    employee = Employee(parameters[0], parameters[1], static_cast<Level>(std::stoi(parameters[2])));
    return is;
}


void Employee::work() {
    std::cout << *this << "Working..." << std::endl;
}
