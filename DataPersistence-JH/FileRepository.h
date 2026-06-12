#pragma once
#include "IRepository.h"
#include <string>

// JSON file-backed repository. Loads on construction, saves on every mutation.
class FileRepository : public IRepository {
public:
    explicit FileRepository(const std::string& filePath);

    void              add(const std::string& name) override;
    std::vector<Item> getAll() const override;
    void              deleteAll() override;

private:
    void load();
    void save() const;

    std::string       filePath_;
    std::vector<Item> items_;
    int               nextId_ = 1;
};
