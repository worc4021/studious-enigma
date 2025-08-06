#ifndef HEADER_HPP
#define HEADER_HPP

extern "C" __declspec(dllexport) void firstFunction();
extern "C" __declspec(dllexport) void secondFunction();
extern "C" __declspec(dllexport) void multFun(double a, double b, double& result);
extern "C" __declspec(dllexport) void addStuff(double a, double b, double& result);

#endif // HEADER_HPP