#ifndef EMPLOYEE_H
#define EMPLOYEE_H
#include "Boss.h"
#include "Worker.h"


class Employee final : public Worker {
public:
    using Worker::Worker;

    void work() override;

    friend std::istream &operator>>(std::istream &is, Employee &employee);
};


#endif //EMPLOYEE_H
