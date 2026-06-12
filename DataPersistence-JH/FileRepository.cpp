#include "FileRepository.h"
#include <fstream>
#include <cctype>
#include <cstdio>
#include <stdexcept>

// ---------------------------------------------------------------------------
// JSON helpers (no external library)
// ---------------------------------------------------------------------------

static std::string jsonEscape(const std::string& s) {
    std::string out;
    out.reserve(s.size());
    for (char c : s) {
        if      (c == '"')  out += "\\\"";
        else if (c == '\\') out += "\\\\";
        else if (c == '\n') out += "\\n";
        else if (c == '\r') out += "\\r";
        else if (c == '\t') out += "\\t";
        else                out += c;
    }
    return out;
}

static std::string parseStringValue(const std::string& obj, const std::string& key) {
    const std::string token = "\"" + key + "\"";
    auto kpos = obj.find(token);
    if (kpos == std::string::npos) return {};

    auto colon = obj.find(':', kpos + token.size());
    if (colon == std::string::npos) return {};

    auto open = obj.find('"', colon + 1);
    if (open == std::string::npos) return {};

    std::string value;
    bool escape = false;
    for (size_t i = open + 1; i < obj.size(); ++i) {
        char c = obj[i];
        if (escape) {
            if      (c == '"')  value += '"';
            else if (c == '\\') value += '\\';
            else if (c == 'n')  value += '\n';
            else if (c == 'r')  value += '\r';
            else if (c == 't')  value += '\t';
            else                value += c;
            escape = false;
        } else if (c == '\\') {
            escape = true;
        } else if (c == '"') {
            break;
        } else {
            value += c;
        }
    }
    return value;
}

static int parseIntValue(const std::string& obj, const std::string& key) {
    const std::string token = "\"" + key + "\"";
    auto kpos = obj.find(token);
    if (kpos == std::string::npos) return -1;

    auto colon = obj.find(':', kpos + token.size());
    if (colon == std::string::npos) return -1;

    size_t i = colon + 1;
    while (i < obj.size() && std::isspace(static_cast<unsigned char>(obj[i]))) ++i;

    std::string digits;
    while (i < obj.size() && std::isdigit(static_cast<unsigned char>(obj[i])))
        digits += obj[i++];

    return digits.empty() ? -1 : std::stoi(digits);
}

// ---------------------------------------------------------------------------
// FileRepository
// ---------------------------------------------------------------------------

FileRepository::FileRepository(const std::string& filePath)
    : filePath_(filePath)
{
    load();
}

void FileRepository::add(const std::string& name) {
    items_.push_back({ nextId_++, name });
    save();
}

std::vector<Item> FileRepository::getAll() const {
    return items_;
}

void FileRepository::deleteAll() {
    items_.clear();
    nextId_ = 1;
    save();
}

void FileRepository::load() {
    std::ifstream file(filePath_);
    if (!file.is_open()) return;

    std::string content((std::istreambuf_iterator<char>(file)),
                         std::istreambuf_iterator<char>());

    items_.clear();
    nextId_ = 1;

    size_t pos = 0;
    while (true) {
        auto open  = content.find('{', pos);
        if (open == std::string::npos) break;
        auto close = content.find('}', open);
        if (close == std::string::npos) break;

        std::string obj = content.substr(open, close - open + 1);
        int         id   = parseIntValue(obj, "id");
        std::string name = parseStringValue(obj, "name");

        if (id > 0 && !name.empty()) {
            items_.push_back({ id, name });
            if (id >= nextId_) nextId_ = id + 1;
        }

        pos = close + 1;
    }
}

void FileRepository::save() const {
    std::ofstream file(filePath_);
    if (!file.is_open())
        throw std::runtime_error("Cannot open file for writing: " + filePath_);

    file << "[\n";
    for (size_t i = 0; i < items_.size(); ++i) {
        file << "  {\"id\": " << items_[i].id
             << ", \"name\": \"" << jsonEscape(items_[i].name) << "\"}";
        if (i + 1 < items_.size()) file << ",";
        file << "\n";
    }
    file << "]\n";
}
