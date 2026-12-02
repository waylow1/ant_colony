#include <cstdlib>
#include <ctime>
#include <iostream>
using namespace std;

int main() {
    std::srand(static_cast<unsigned int>(std::time(nullptr)));
    cout << "Hello, World!" << std::endl;
    return 0;
}