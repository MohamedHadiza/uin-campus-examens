#include <iostream>

#include "uincampus/examens/common/version.hpp"

int main() {
    const bool ok = !uin::examens::version().empty();
    std::cout << (ok ? "OK" : "ECHEC") << " : la version n'est pas vide\n";
    return ok ? 0 : 1;
}
