#include <iostream>

#include "Employee.h"
#include "Manager.h"
#include "workflow.h"
int main() {
    int choice = 0;
    do {
        choice = Workflow::banner();
        switch (choice) {
            case 1: {
                std::vector<std::shared_ptr<Worker> > new_hire;
                for (int i = 0; i < 5; i++) {
                    new_hire.push_back(std::make_shared<Boss>(std::to_string(3*i+1), names[3*i+1], Level::boss));
                    new_hire.push_back(std::make_shared<Manager>(std::to_string(3*i+2), names[3*i+2], Level::manager));
                    new_hire.push_back(std::make_shared<Employee>(std::to_string(3*i+3), names[3*i+3], Level::employee));
                }
                Workflow::createEmployees(new_hire);
                break;
            }
            case 2:
                Workflow::retrieveEmployees();
                break;
            case 3:
                Workflow::deleteEmployees();
                break;
            case 4:
                Workflow::updateEmployees();
                break;
            case 5: {
                std::cout << "输入员工编号：";
                std::string workerId;
                std::cin >> workerId;
                auto pos_iterator = Workflow::findEmployee(workerId);
                if (pos_iterator != Workflow::vec_workers.end()) {
                    std::cout <<"已找到员工" << (*pos_iterator)->toString() << std::endl;
                } else {
                    std::cout << "未找到该员工" << std::endl;
                }
                break;
            }
            case 6:
                Workflow::sortEmployees();
                break;
            case 7:
                Workflow::clearFile(FILE_NAME);
                break;
            default:
                break;
        }
    } while (choice != 0);

    return 0;
}
