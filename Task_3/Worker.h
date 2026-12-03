#ifndef WORKER_H
#define WORKER_H
#include <string>

#include "CONSTRAIN.h"


class Worker {
protected:
    std::string worker_id;
    std::string worker_name;
    Level level = Level::employee;
public:
    Worker();
    Worker(std::string worker_id, std::string worker_name, Level level);
    virtual ~Worker();
    virtual void work() = 0;
    virtual std::string toString() const;
    friend std::ostream &operator<<(std::ostream &os, const Worker &worker);
    std::string getWorkerId() const;
    Level getLevel() const;

};



#endif //WORKER_H
