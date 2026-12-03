#ifndef MANAGER_H
#define MANAGER_H
#include "Worker.h"


class Manager final : public Worker {
public:
    using Worker::Worker;
    void work() override;
    friend std::istream& operator>>(std::istream& is, Manager& manager);
};



#endif //MANAGER_H
