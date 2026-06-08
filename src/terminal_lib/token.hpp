#pragma once

#include <vector>
#include <string>
#include <map>

namespace til {
enum Command { error, help, exit, ls, cd, cat, touch, mkdir, rm, restore, mv, edit };

std::map<std::string, Command> s2command{
    {"help", Command::help},   {"exit", Command::exit}, {"ls", Command::ls},
    {"cd", Command::cd},       {"cat", Command::cat},   {"touch", Command::touch},
    {"mkdir", Command::mkdir}, {"rm", Command::rm},     {"restore", Command::restore},
    {"mv", Command::mv},       {"edit", Command::edit}};

struct Path {
    std::vector<std::string> buff;
    void fill_buff(const std::string& s) {
        if (s.empty()) {
            return;
        }
        if (s[0] == '/')
            buff.push_back("/");
        std::string name;
        bool read_name = false;
        for (int i = 0; i < s.size(); ++i) {
            if (s[i] == '.' && !read_name) {
                buff.push_back(".");
                continue;
            }
            if (s[i] == '/') {
                if (read_name)
                    buff.push_back(name);
                name.clear();
                read_name = false;
                continue;
            }
            read_name = true;
            name.push_back(s[i]);
        }
        if (read_name)
            buff.push_back(name);
    }
};

}  // namespace til