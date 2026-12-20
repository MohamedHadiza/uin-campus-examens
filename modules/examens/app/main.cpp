#include <iostream>

#include "common/version.hpp"

int main() {
    std::cout << "uin-examens " << uin::examens::version() << '\n';
    return 0;
}
