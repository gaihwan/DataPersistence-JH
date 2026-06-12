#pragma once
#include <vector>
#include <string>
#include "Item.h"

class IRepository {
public:
    virtual ~IRepository() = default;
    virtual void add(const std::string& name) = 0;
    virtual std::vector<Item> getAll() const = 0;
    virtual void deleteAll() = 0;
};
