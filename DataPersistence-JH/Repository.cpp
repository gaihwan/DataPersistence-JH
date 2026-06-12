#include "Repository.h"

void Repository::add(const std::string& name) {
    items_.push_back({ nextId_++, name });
}

std::vector<Item> Repository::getAll() const {
    return items_;
}

void Repository::deleteAll() {
    items_.clear();
    nextId_ = 1;
}
