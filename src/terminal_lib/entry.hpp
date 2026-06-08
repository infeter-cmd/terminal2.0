#pragma once

#include <memory>
#include <iostream>
#include <string>

namespace til {

class Entry {
private:
    std::string name;
    bool is_hidden_f = false;

protected:
    std::weak_ptr<Entry> parent;
    Entry(std::weak_ptr<Entry> parent) : parent{parent} {}

public:
    std::weak_ptr<Entry> get_parent() {
        return parent;
    }

    void hide() {
        is_hidden_f = true;
    }
    void restore() {
        is_hidden_f = false;
    }
    bool is_hidden() const {
        return is_hidden_f;
    }
    void set_name(const std::string& new_name) {
        name = new_name;
    }
    const std::string& get_name() const {
        return name;
    }

    // Error
    virtual std::weak_ptr<Entry> go_down(const std::string&) const {
        return std::weak_ptr<Entry>();
    }
    virtual void save_file(std::shared_ptr<Entry>) {}
    virtual void make_dir(const std::string&) {}
    virtual void remove(const std::string&) {}

    virtual bool is_directory() const {
        return true;
    }
    virtual void ls(std::ostream&) const {}
    virtual void cat(std::ostream&) const {}
    virtual void edit(std::ostream&, std::istream&) {}
};
}  // namespace til