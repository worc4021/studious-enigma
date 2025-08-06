#include <windows.h>
#include <iostream>

typedef void (*FirstFunctionType)();
typedef void (*SecondFunctionType)();

int main() {
    HMODULE hProxyDll = LoadLibraryA("proxy.dll");
    if (!hProxyDll) {
        std::cerr << "Failed to load proxy.dll" << std::endl;
        return 1;
    }
    FirstFunctionType firstFunction = (FirstFunctionType)GetProcAddress(hProxyDll, "firstFunction");
    SecondFunctionType secondFunction = (SecondFunctionType)GetProcAddress(hProxyDll, "secondFunction");
    if (!firstFunction || !secondFunction) {
        std::cerr << "Failed to find functions in proxy.dll" << std::endl;
        FreeLibrary(hProxyDll);
        return 1;
    }
    firstFunction();
    secondFunction();
    FreeLibrary(hProxyDll);
    return 0;
}
