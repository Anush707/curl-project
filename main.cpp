#include <iostream>
#include <cstdlib>
#include <ctime>
#include "appdev.h"
int main() {
    rock r;
    std::cout << "Application Developers Rock!\n";
    std::cout << "Enter Rockers' name: ";
    std::cin >> r.rname;
    srand(time(NULL));
    r.max = rand() % 50 + 51;
    r.min = rand() % 50 + 1;
    send_data(r);
    std::cout << "Rockn' Roll\n";
    return 0;
}
