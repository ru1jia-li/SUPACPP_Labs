#include <iostream>
#include <cmath>

int main() {
    //exercise 1
    std::cout << "Hello World!" << std::endl;

    //exercise 2
    double x = 7.5, y = 3.4;
    std::cout << "Magnitude of (7.5, 3.4): " << std::sqrt(x * x + y * y) << std::endl;

    //exercise 3
    double a, b;
    std::cout << "Enter x and y: ";
    std::cin >> a >> b;
    std::cout << "Magnitude: " << std::sqrt(a * a + b * b) << std::endl;
    return 0;
}