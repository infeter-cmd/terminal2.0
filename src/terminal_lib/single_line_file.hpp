#pragma once

#include <memory>
#include <string>
#include <iostream>
#include "entry.hpp"
#include "directory.hpp"

namespace til {
class SingleLineFile final : public Entry {
private:
    std::string buff;

public:
    SingleLineFile(std::weak_ptr<Entry> parent) : Entry(parent) {}

    bool is_directory() const override {
        return false;
    }

    void ls(std::ostream& os) const override {
        os << get_name();
        os << std::endl;
    }

    void cat(std::ostream& os) const override {
        os << buff << std::endl;
    }

    void edit(std::ostream& os, std::istream& is) override {
        os << "Current content: " << buff << std::endl;
        os << "Enter new content (single line): ";
        std::string newLine;
        std::getline(is, newLine);
        std::swap(newLine, buff);
    }

    void mute_edit(std::string s) {
        std::swap(s, buff);
    }
};
}  // namespace til