#pragma once
#include "IRepository.h"

class Repository : public IRepository {
public:
    void add(const std::string& name) override;
    std::vector<Item> getAll() const override;
    void deleteAll() override;

private:
    std::vector<Item> items_;
    int nextId_ = 1;
};
