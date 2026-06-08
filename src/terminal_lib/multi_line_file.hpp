#pragma once

#include <memory>
#include <string>
#include <iostream>
#include <vector>
#include "entry.hpp"
#include "directory.hpp"

namespace til {

class MultiLineFile final : public Entry {
private:
    std::vector<std::string> buff;

public:
    MultiLineFile(std::weak_ptr<Entry> parent) : Entry(parent) {}

    bool is_directory() const override {
        return false;
    }

    void ls(std::ostream& os) const override {
        os << get_name();
        os << std::endl;
    }

    void cat(std::ostream& os) const override {
        for (const auto& line : buff) {
            os << line << std::endl;
        }
    }

    void edit(std::ostream& os, std::istream& is) override {
        std::cout << "Current content:" << std::endl;
        cat(os);
        os << "Enter new lines (empty line to finish):" << std::endl;
        std::vector<std::string> new_buff;
        std::string line;
        while (std::getline(is, line)) {
            if (line.empty())
                break;
            new_buff.push_back(line);
        }
        std::swap(buff, new_buff);
    }

    void add_line(const std::string& s) {
        buff.push_back(s);
    }
};
}  // namespace til