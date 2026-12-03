#include "Manager.h"

#include <iostream>
#include <ostream>
#include <sstream>
#include <vector>

std::istream &operator>>(std::istream &is, Manager &manager) {
    std::string line;
    if (!std::getline(is, line)) {
        is.setstate(std::ios::failbit);
        return is;
    }
    std::istringstream input(line);
    std::vector<std::string> parameters;
    parameters.resize(3);
    input >> parameters[0] >> parameters[1] >> parameters[2];

    manager = Manager(parameters[0], parameters[1], static_cast<Level>(std::stoi(parameters[2])));
    return is;
}

void Manager::work() {
    std::cout << *this << "Working..." << std::endl;
}
