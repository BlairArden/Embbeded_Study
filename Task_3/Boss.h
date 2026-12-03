#ifndef BOSS_H
#define BOSS_H
#include "Worker.h"


class Boss final : public Worker {
public:
    using Worker::Worker;

    void work() override;

    friend std::istream &operator>>(std::istream &is, Boss &boss);
};


#endif //BOSS_H
