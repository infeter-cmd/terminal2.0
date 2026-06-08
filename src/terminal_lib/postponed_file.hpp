#pragma once

#include <memory>
#include <string>
#include <iostream>
#include <sstream>
#include <limits>
#include "entry.hpp"
#include "directory.hpp"
#include "single_line_file.hpp"
#include "multi_line_file.hpp"

namespace til {

class PostponedFile final : public Entry {
private:
    std::string buff;

public:
    PostponedFile(std::weak_ptr<Entry> parent) : Entry(parent) {}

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
        os << "Choose file type:\n";
        os << "1 - Single line (SingleLineFile)\n";
        os << "2 - Multi line (MultiLineFile)\n";
        os << "Enter choice: ";

        int choice;
        is >> choice;
        is.ignore(std::numeric_limits<std::streamsize>::max(), '\n');

        if (choice == 1) {
            std::shared_ptr<SingleLineFile> sf = std::make_shared<SingleLineFile>(parent);
            sf->set_name(get_name());
            sf->mute_edit(buff);
            parent.lock()->save_file(sf);

        } else if (choice == 2) {
            std::shared_ptr<MultiLineFile> mf = std::make_shared<MultiLineFile>(parent);
            mf->set_name(get_name());
            if (!buff.empty()) {
                mf->add_line(buff);
            }
            parent.lock()->save_file(mf);
        } else {
            std::cout << "Invalid choice. File remains postponed.\n";
            return;
        }

        parent.lock()->remove(get_name());
    }
};
}  // namespace til