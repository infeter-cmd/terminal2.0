#include <iostream>

#include "terminal.hpp"

int main() {
    til::Terminal terminal{std::cin, std::cout};
    terminal.run();
    return 0;
}