#include "workflow.h"
#include <iostream>
#include <limits>
#include <sstream>
#include <algorithm>

#include "Employee.h"
#include "Manager.h"

std::vector<std::shared_ptr<Worker>> Workflow::vec_workers{};

void bannerContent() {
    std::cout << "********************************************" << std::endl;
    std::cout << "********* 欢迎使用职工管理系统！ **********" << std::endl;
    std::cout << "************* 0.退出管理程序 *************" << std::endl;
    std::cout << "************* 1.增加职工信息 *************" << std::endl;
    std::cout << "************* 2.显示职工信息 *************" << std::endl;
    std::cout << "************* 3.删除离职职工 *************" << std::endl;
    std::cout << "************* 4.修改职工信息 *************" << std::endl;
    std::cout << "************* 5.查找职工信息 *************" << std::endl;
    std::cout << "************* 6.按照编号排序 *************" << std::endl;
    std::cout << "************* 7.清空所有文档 *************" << std::endl;
    std::cout << "********************************************" << std::endl;
    std::cout << "请输入您的选择：";
}

int Workflow::banner() {
    bannerContent();
    int choice = 0;
    while (!(std::cin >> choice) || (choice < 0 || choice > 7)) {
        bannerContent();
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    }
    return choice;
}

int Workflow::createEmployees(const std::vector<std::shared_ptr<Worker> > &workers) {
    copy(workers.begin(), workers.end(), std::back_inserter(vec_workers));
    if (!saveWorkers(FILE_NAME)) return -1;
    return static_cast<int>(workers.size());
}

void Workflow::retrieveEmployees(bool print) {
    if (vec_workers.empty()) {
        readFile(vec_workers, FILE_NAME);
    }

    if (print) {
        for (const auto &worker: vec_workers) {
            std::cout << worker->toString() << std::endl;
        }
    }
}

bool Workflow::saveWorkers(const std::string &fileName) {
    return std::all_of(vec_workers.begin(), vec_workers.end(), [](const std::shared_ptr<Worker> &worker) -> bool {
        if (auto boss = std::dynamic_pointer_cast<Boss>(worker))
            return writeFile(*boss, FILE_NAME);
        if (auto manager = std::dynamic_pointer_cast<Manager>(worker))
            return writeFile(*manager, FILE_NAME);
        if (auto employee = std::dynamic_pointer_cast<Employee>(worker))
            return writeFile(*employee, FILE_NAME);
        return true;
    });
}

int Workflow::updateEmployees() {
    retrieveEmployees(false);
    int cnt = 0;
    while (true) {
        std::vector<std::string> parameters;
        parameters.resize(3);
        std::cout << "更新员工信息：";
        std::cin >> parameters[0];
        if (QUIT_CODE == parameters[0]) break;
        std::cin >> parameters[1] >> parameters[2];
        auto found = findEmployee(parameters[0]);
        if (found != vec_workers.end()) {
            auto level = (*found)->getLevel();
            switch (level) {
                case Level::boss:
                    *found = std::make_shared<Boss>(parameters[0], parameters[1],
                                                    static_cast<Level>(stoi(parameters[2])));
                    break;
                case Level::manager:
                    *found = std::make_shared<Manager>(parameters[0], parameters[1],
                                                       static_cast<Level>(stoi(parameters[2])));
                    break;
                default:
                    *found = std::make_shared<Employee>(parameters[0], parameters[1],
                                                        static_cast<Level>(stoi(parameters[2])));
                    break;
            }
            ++cnt;
        } else {
            std::cout << "未找到该员工" << std::endl;
        }
    }
    refreshFile(FILE_NAME);
    return cnt;
}

int Workflow::deleteEmployees() {
    retrieveEmployees(false);
    int cnt = 0;
    while (true) {
        std::vector<std::string> parameters;
        parameters.resize(3);
        std::cout << "删除员工信息：输入员工编号";
        std::cin >> parameters[0];
        if (QUIT_CODE == parameters[0]) break;
        auto found = findEmployee(parameters[0]);
        if (found != vec_workers.end()) {
            vec_workers.erase(found);
            ++cnt;
        } else {
            std::cout << "未找到该员工" << std::endl;
        }
    }
    refreshFile(FILE_NAME);
    return cnt;
}

std::vector<std::shared_ptr<Worker> >::iterator Workflow::findEmployee(const std::string &workerId) {
    retrieveEmployees(false);
    return std::find_if(vec_workers.begin(), vec_workers.end(),
                        [&workerId](const std::shared_ptr<Worker> &worker) {
                            return worker->getWorkerId() == workerId;
                        });
}

void Workflow::sortEmployees() {
    retrieveEmployees(false);
    std::sort(vec_workers.begin(), vec_workers.end(),
              [](const std::shared_ptr<Worker> &lhs, const std::shared_ptr<Worker> &rhs) {
                  return std::stoi(lhs->getWorkerId()) < std::stoi(rhs->getWorkerId());
              });
    std::for_each(vec_workers.begin(), vec_workers.end(),[](const std::shared_ptr<Worker> &worker) {
        std::cout << worker->toString() << std::endl;
    });
}

bool Workflow::clearFile(const std::string &fileName) {
    return writeFile("", FILE_NAME, std::ios::out | std::ios::trunc, false);
}

bool Workflow::readFile(std::vector<std::shared_ptr<Worker> > &workers, const std::string &fileName,
                        std::ios::openmode mode) {
    std::ifstream input(fileName, mode);
    if (!input.is_open()) {
        return false;
    }

    std::string line;
    while (std::getline(input, line)) {
        std::istringstream iss(line);
        std::vector<std::string> parameters;
        parameters.resize(3);
        iss >> parameters[0] >> parameters[1] >> parameters[2];
        auto level = static_cast<Level>(std::stoi(parameters[2]));
        switch (level) {
            case Level::boss:
                workers.push_back(std::make_shared<Boss>(parameters[0], parameters[1], level));
                break;
            case Level::manager:
                workers.push_back(std::make_shared<Manager>(parameters[0], parameters[1], level));
                break;
            default:
                workers.push_back(std::make_shared<Employee>(parameters[0], parameters[1], level));
                break;
        }
    }

    return true;
}

bool Workflow::refreshFile(const std::string &fileName) {
    if (clearFile(fileName) && saveWorkers(fileName)) return true;
    return false;
}
