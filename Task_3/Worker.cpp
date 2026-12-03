#include "Worker.h"

#include <sstream>
#include <utility>

Worker::Worker() = default;

Worker::Worker(std::string worker_id, std::string worker_name, Level level) :
    worker_id(std::move(worker_id)), worker_name(std::move(worker_name)), level(level) {
}

Worker::~Worker() = default;
std::string Worker::toString() const {
    std::ostringstream output;
    output << worker_id << " " << worker_name << " " << level;
    return output.str();
}

std::ostream &operator<<(std::ostream &os, const Worker &worker) {
    std::string content = worker.toString();
    return os << content;
}
std::string Worker::getWorkerId() const {
    return worker_id;
}
Level Worker::getLevel() const {
    return level;
}