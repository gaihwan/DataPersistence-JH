#pragma once
#include "IRepository.h"

class CLI {
public:
    explicit CLI(IRepository& repo);
    void run();

private:
    void listAll();
    void create();
    void deleteAll();

    IRepository& repo_;
};
