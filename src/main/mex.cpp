#include "mex.hpp"
#include "mexAdapter.hpp"
#include "utilities.hpp"
#include <windows.h>

typedef void (*binaryOpFunType)(double, double, double&);

class MexFunction 
    : public matlab::mex::Function {
private:
    HMODULE hProxyDll = nullptr;
    binaryOpFunType multFunctionPtr = nullptr;
    binaryOpFunType addFunctionPtr = nullptr;
    
    void multiply(double a, double b, double& result) {
        if (multFunctionPtr) {
            multFunctionPtr(a, b, result);
        } else {
            throw matlab::engine::Exception("Multiplication function not available.");
        }
    }
    void add(double a, double b, double& result) {
        if (addFunctionPtr) {
            addFunctionPtr(a, b, result);
        } else {
            throw matlab::engine::Exception("Addition function not available.");
        }
    }
public:
    MexFunction() {
        matlabPtr = getEngine();
        std::filesystem::path mexPath = utilities::getMexPath();
        std::filesystem::path resourcePath = mexPath.parent_path() / "proxy.dll";
    
        hProxyDll = LoadLibraryA(resourcePath.string().c_str());
        
        if (!hProxyDll) {
            throw matlab::engine::Exception("Failed to load proxy.dll");
        }
        multFunctionPtr = (binaryOpFunType)GetProcAddress(hProxyDll, "multFun");
        if (!multFunctionPtr) {
            throw matlab::engine::Exception("Failed to find multFun in proxy.dll");
        }
        addFunctionPtr = (binaryOpFunType)GetProcAddress(hProxyDll, "addStuff");
        if (!addFunctionPtr) {
            throw matlab::engine::Exception("Failed to find addStuff in proxy.dll");
        }
    }
    ~MexFunction() {
        if (multFunctionPtr) {
            multFunctionPtr = nullptr;
        }
        if (addFunctionPtr) {
            addFunctionPtr = nullptr;
        }
        if (hProxyDll) {
            FreeLibrary(hProxyDll);
            hProxyDll = nullptr;
        }
    }
    void operator()(matlab::mex::ArgumentList outputs, matlab::mex::ArgumentList inputs) {
        if (inputs.size() != 3) {
            throw matlab::engine::Exception("Three inputs are required.");
        }
        if (outputs.size() != 1) {
            throw matlab::engine::Exception("One output is required.");
        }

        matlab::data::TypedArray<double> op = inputs[0];
        matlab::data::TypedArray<double> a = inputs[1];
        matlab::data::TypedArray<double> b = inputs[2];

        matlab::data::ArrayFactory f;
        matlab::data::TypedArray<double> result = f.createArray<double>({1, 1});
        if (op[0]>0) {
            add(a[0], b[0], result[0]);
        } else {
            multiply(a[0], b[0], result[0]);
        }
        outputs[0] = std::move(result);
    }
};