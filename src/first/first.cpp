#include <windows.h>
#include <iostream>


extern "C" __declspec(dllexport) void firstFunction() {
    std::cout << "firstFunction called!" << std::endl;
}

extern "C" __declspec(dllexport) void multFun(double a, double b, double& result) {
    result = a * b;
}