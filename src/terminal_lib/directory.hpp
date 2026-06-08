#pragma once

#include <memory>
#include <vector>
#include <string>
#include <ostream>
#include "entry.hpp"

namespace til {
class Directory;
std::shared_ptr<Directory> construct_directory(std::weak_ptr<Directory> parent);

class Directory final : public Entry {
private:
    std::vector<std::shared_ptr<Entry>> children;
    std::weak_ptr<Directory> weak_this;
    Directory(std::weak_ptr<Directory> parent) : Entry{parent}, weak_this{} {}

public:
    std::weak_ptr<Entry> go_down(const std::string& go_name) const override {
        for (auto child : children) {
            if (child->get_name() == go_name) {
                return child;
            }
        }
        return std::weak_ptr<Entry>();
    }

    void make_dir(const std::string& dir_name) {
        std::shared_ptr<Directory> new_dir_ptr = construct_directory(weak_this);
        new_dir_ptr->set_name(dir_name);
        children.push_back(new_dir_ptr);
    }

    void remove(const std::string& file_name) {
        auto file = std::find_if(children.begin(), children.end(), [&file_name](auto child) {
            return child->get_name() == file_name;
        });
        children.erase(file);
    }

    void save_file(std::shared_ptr<Entry> file) override {
        children.push_back(file);
    }

    bool is_directory() const override {
        return true;
    }

    void ls(std::ostream& os) const override {
        for (auto child : children) {
            if (child->is_hidden()) {
                continue;
            }
            os << child->get_name();
            if (child->is_directory()) {
                os << '/';
            }
            os << ' ' << ' ';
        }
        os << std::endl;
    }

    void cat(std::ostream& os) const override {
        os << "Error: cannot cat a directory" << std::endl;
    }

    void edit(std::ostream& os, std::istream&) override {
        os << "Error: cannot edit a directory" << std::endl;
    }

    friend std::shared_ptr<Directory> construct_directory(std::weak_ptr<Directory> parent);
};

std::shared_ptr<Directory> construct_directory(std::weak_ptr<Directory> parent) {
    Directory* new_dir = new Directory(parent);
    std::shared_ptr<Directory> new_dir_ptr(new_dir);
    new_dir_ptr->weak_this = new_dir_ptr;
    return new_dir_ptr;
}

std::shared_ptr<Directory> construct_root() {
    return construct_directory(std::weak_ptr<Directory>());
}

}  // namespace til