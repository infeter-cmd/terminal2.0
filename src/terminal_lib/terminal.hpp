#pragma once

#include <memory>
#include <iostream>
#include <vector>
#include <algorithm>
#include "entry.hpp"
#include "directory.hpp"
#include "single_line_file.hpp"
#include "multi_line_file.hpp"
#include "postponed_file.hpp"
#include "token.hpp"

namespace til {
class Terminal final {
private:
    std::istream& is;
    std::ostream& os;
    std::shared_ptr<Directory> root = construct_root();
    std::weak_ptr<Entry> current = root;
    bool is_running;

public:
    Terminal(std::istream& is, std::ostream& os) : is(is), os(os) {}

    void show_help() const {
        os << "Available commands:\n"
           << "  help          - show this help\n"
           << "  exit          - terminate program\n"
           << "  ls            - list current directory\n"
           << "  cd <dir>      - change directory (.. for parent)\n"
           << "  cat <file>    - show file content\n"
           << "  touch <file>  - create postponed file (type resolved on first edit)\n"
           << "  mkdir <dir>   - create new directory\n"
           << "  rm <name>     - hide entry (soft delete)\n"
           << "  restore <name>- restore hidden entry\n"
           << "  mv <old> <new>- rename entry\n"
           << "  edit <file>   - modify file content (polymorphic)\n";
    }

    void processCommand(const std::string& line) {
        std::istringstream iss(line);
        std::string word;

        std::vector<std::string> tokens;
        while (iss >> word) {
            tokens.push_back(word);
        }
        if (tokens.empty())
            return;
        Command command = s2command[tokens[0]];
        if (command == Command::error) {
            os << "Unknown command. Type 'help' for list." << std::endl;
            return;
        }

        std::weak_ptr<Entry> file;
        std::weak_ptr<Entry> new_file;
        Path path;
        std::shared_ptr<Entry> new_file_ptr;
        switch (command) {
            case Command::help:
                show_help();
                break;
            case Command::exit:
                is_running = false;
                break;
            case Command::ls:
                current.lock()->ls(os);
                break;
            case Command::cd:
                path.fill_buff(tokens[1]);
                if ((path.buff[0] != "/") && (path.buff[0] != ".")) {
                    os << "Directory not found: " << tokens[1] << std::endl;
                    break;
                }
                new_file = current;
                if (path.buff[0] == "/") {
                    new_file = root;
                }
                for (int i = 1; i < path.buff.size(); ++i) {
                    if (path.buff[i] == ".") {
                        if (!new_file.lock()->get_parent().lock()) {
                            os << "Already at root" << std::endl;
                            break;
                        }
                        new_file = new_file.lock()->get_parent();
                        continue;
                    }
                    if (!new_file.lock()->is_directory()) {
                        os << "Not a directory" << new_file.lock()->get_name();
                    }
                    file = new_file.lock()->go_down(path.buff[i]);
                    if (!file.lock() || file.lock()->is_hidden()) {
                        os << "File not found: " << path.buff[i] << std::endl;
                        break;
                    }
                    new_file = file;
                }
                current = new_file;
                break;
            case Command::cat:
                file = current.lock()->go_down(tokens[1]);
                if (!file.lock() || file.lock()->is_hidden()) {
                    os << "File not found: " << tokens[1] << std::endl;
                    break;
                }
                file.lock()->cat(os);
                break;
            case Command::touch:
                file = current.lock()->go_down(tokens[1]);
                if (file.lock()) {
                    os << "Entry already exists: " << tokens[1] << std::endl;
                    break;
                }
                if (!current.lock()->is_directory()) {
                    os << "Not a directory" << std::endl;
                    break;
                }
                new_file_ptr = std::make_shared<PostponedFile>(current);
                new_file_ptr->set_name(tokens[1]);
                current.lock()->save_file(new_file_ptr);
                os << "Created postponed file: " << tokens[1] << std::endl;
                break;
            case Command::mkdir:
                file = current.lock()->go_down(tokens[1]);
                if (file.lock()) {
                    os << "Entry already exists: " << tokens[1] << std::endl;
                    break;
                }
                current.lock()->make_dir(tokens[1]);
                std::cout << "Created directory: " << tokens[1] << std::endl;
                break;
            case Command::rm:
                file = current.lock()->go_down(tokens[1]);
                if (!file.lock() || file.lock()->is_hidden()) {
                    os << "File not found: " << tokens[1] << std::endl;
                    break;
                }
                file.lock()->hide();
                std::cout << "Removed: " << tokens[1] << std::endl;
                break;
            case Command::restore:
                file = current.lock()->go_down(tokens[1]);
                if (!file.lock() || !file.lock()->is_hidden()) {
                    os << "No removed entry found: " << tokens[1] << std::endl;
                    break;
                }
                file.lock()->restore();
                std::cout << "Restored: " << tokens[1] << std::endl;
                break;
            case Command::mv:
                file = current.lock()->go_down(tokens[1]);
                if (!file.lock() || file.lock()->is_hidden()) {
                    os << "File not found: " << tokens[1] << std::endl;
                    break;
                }
                new_file = current.lock()->go_down(tokens[2]);
                if (new_file.lock()) {
                    os << "Entry already exists: " << tokens[2] << std::endl;
                    break;
                }
                file.lock()->set_name(tokens[2]);
                break;
            case Command::edit:
                file = current.lock()->go_down(tokens[1]);
                if (!file.lock() || file.lock()->is_hidden()) {
                    os << "File not found: " << tokens[1] << std::endl;
                    break;
                }
                file.lock()->edit(os, is);
                break;
        };
    }

    void run() {
        os << "Virtual Terminal started. Type 'help' for commands.\n";
        std::string line;
        is_running = true;
        while (is_running) {
            os << current.lock()->get_name() << "> ";
            std::getline(is, line);
            processCommand(line);
        }
    }
};
}  // namespace til
