#include "CLI.h"
#include <iostream>
#include <limits>
#include <string>

CLI::CLI(IRepository& repo) : repo_(repo) {}

void CLI::run() {
    int choice = 0;
    while (true) {
        std::cout << "\n=== Data Persistence PoC ===\n"
                  << "1. Create\n"
                  << "2. List all\n"
                  << "3. Delete all\n"
                  << "4. Exit\n"
                  << "Select: ";

        if (!(std::cin >> choice)) {
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            std::cout << "Invalid input.\n";
            continue;
        }

        switch (choice) {
        case 1: create();    break;
        case 2: listAll();   break;
        case 3: deleteAll(); break;
        case 4: return;
        default: std::cout << "Invalid choice.\n"; break;
        }
    }
}

void CLI::listAll() {
    const auto items = repo_.getAll();
    if (items.empty()) {
        std::cout << "(empty)\n";
        return;
    }
    for (const auto& item : items)
        std::cout << "[" << item.id << "] " << item.name << "\n";
}

void CLI::create() {
    std::cout << "Name: ";
    std::string name;
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    std::getline(std::cin, name);
    if (name.empty()) {
        std::cout << "Name cannot be empty.\n";
        return;
    }
    repo_.add(name);
    std::cout << "Created.\n";
}

void CLI::deleteAll() {
    repo_.deleteAll();
    std::cout << "All items deleted.\n";
}
