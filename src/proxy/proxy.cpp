#include <windows.h>
#include <iostream>
#include <filesystem>
#include "header.hpp"

typedef void (*voidFunType)();
typedef void (*binaryOpFunType)(double, double, double &);

static HMODULE hFirstDll = nullptr;
static HMODULE hSecondDll = nullptr;
static voidFunType firstFunctionPtr = nullptr;
static voidFunType secondFunctionPtr = nullptr;

static binaryOpFunType addFunctionPtr = nullptr;
static binaryOpFunType multFunctionPtr = nullptr;

BOOL APIENTRY DllMain(HMODULE hModule, DWORD ul_reason_for_call, LPVOID lpReserved)
{
    switch (ul_reason_for_call)
    {
        case DLL_PROCESS_ATTACH:
        {
            char path[MAX_PATH];
            GetModuleFileNameA(hModule, path, MAX_PATH);
            std::filesystem::path dllPath(path);
            std::filesystem::path firstPath = dllPath.parent_path() / "first.dll";
            std::filesystem::path secondPath = dllPath.parent_path() / "second.dll";
            hFirstDll = LoadLibraryA(firstPath.string().c_str());
            if (hFirstDll)
            {
                firstFunctionPtr = (voidFunType)GetProcAddress(hFirstDll, "firstFunction");
                if (!firstFunctionPtr)
                {
                    std::cerr << "proxy.dll: Failed to find firstFunction in first.dll" << std::endl;
                }
                multFunctionPtr = (binaryOpFunType)GetProcAddress(hFirstDll, "multFun");
                if (!multFunctionPtr)
                {
                    std::cerr << "proxy.dll: Failed to find multFun in first.dll" << std::endl;
                }
            }
            else
            {
                std::cerr << "proxy.dll: Failed to load first.dll" << std::endl;
            }
            hSecondDll = LoadLibraryA(secondPath.string().c_str());
            if (hSecondDll)
            {
                secondFunctionPtr = (voidFunType)GetProcAddress(hSecondDll, "secondFunction");
                if (!secondFunctionPtr)
                {
                    std::cerr << "proxy.dll: Failed to find secondFunction in second.dll" << std::endl;
                }
                addFunctionPtr = (binaryOpFunType)GetProcAddress(hSecondDll, "addStuff");
                if (!addFunctionPtr)
                {
                    std::cerr << "proxy.dll: Failed to find addStuff in second.dll" << std::endl;
                }
            }
            else
            {
                std::cerr << "proxy.dll: Failed to load second.dll" << std::endl;
            }
            break;
        }
        case DLL_PROCESS_DETACH:
        {
            if (hFirstDll)
            {
                FreeLibrary(hFirstDll);
                hFirstDll = nullptr;
                firstFunctionPtr = nullptr;
                multFunctionPtr = nullptr;
            }
            if (hSecondDll)
            {
                FreeLibrary(hSecondDll);
                hSecondDll = nullptr;
                secondFunctionPtr = nullptr;
                addFunctionPtr = nullptr;
            }
            break;
        }
    }
    return TRUE;
}

void firstFunction()
{
    if (firstFunctionPtr)
    {
        firstFunctionPtr();
    }
    else
    {
        std::cerr << "proxy.dll: firstFunction not available" << std::endl;
    }
}

void secondFunction()
{
    if (secondFunctionPtr)
    {
        secondFunctionPtr();
    }
    else
    {
        std::cerr << "proxy.dll: secondFunction not available" << std::endl;
    }
}

void addStuff(double a, double b, double &result)
{
    if (addFunctionPtr)
    {
        addFunctionPtr(a, b, result);
    }
    else
    {
        std::cerr << "proxy.dll: addStuff not available" << std::endl;
    }
}


void multFun(double a, double b, double &result)
{
    if (multFunctionPtr)
    {
        multFunctionPtr(a, b, result);
    }
    else
    {
        std::cerr << "proxy.dll: multFun not available" << std::endl;
    }
}