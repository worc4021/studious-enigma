#include <iostream>

extern "C" __declspec(dllexport) void secondFunction() {
    std::cout << "secondFunction called!" << std::endl;
}


extern "C" __declspec(dllexport) void addStuff(double a, double b, double& result) {
    result = a + b;
}