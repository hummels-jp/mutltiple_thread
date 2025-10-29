#include <iostream>
#include <thread>
#include <chrono>
#include <string>
#include <vector>
#include <functional>

// 1. 普通函数 - 可调用对象
void function_thread(const std::string& name, int count) {
    for (int i = 0; i < count; ++i) {
        std::cout << "Function thread " << name << ": " << i << std::endl;
        std::this_thread::sleep_for(std::chrono::milliseconds(100));
    }
}

// 2. 函数对象(仿函数) - 可调用对象
class FunctionObject {
public:
    void operator()(const std::string& name, int count) {
        for (int i = 0; i < count; ++i) {
            std::cout << "Function object thread " << name << ": " << i << std::endl;
            std::this_thread::sleep_for(std::chrono::milliseconds(100));
        }
    }
};

// 3. 带状态的函数对象
class CounterFunctor {
private:
    int start_value;
    
public:
    CounterFunctor(int start) : start_value(start) {}
    
    void operator()(const std::string& name, int count) {
        for (int i = start_value; i < start_value + count; ++i) {
            std::cout << "Counter functor thread " << name << ": " << i << std::endl;
            std::this_thread::sleep_for(std::chrono::milliseconds(100));
        }
    }
};

// 4. 类的成员函数
class TaskRunner {
public:
    void run_task(const std::string& name, int count) {
        for (int i = 0; i < count; ++i) {
            std::cout << "Member function thread " << name << ": " << i << std::endl;
            std::this_thread::sleep_for(std::chrono::milliseconds(100));
        }
    }
    
    static void static_task(const std::string& name, int count) {
        for (int i = 0; i < count; ++i) {
            std::cout << "Static member function thread " << name << ": " << i << std::endl;
            std::this_thread::sleep_for(std::chrono::milliseconds(100));
        }
    }
};

int main() {
    std::cout << "=== 使用可调用对象创建线程示例 ===" << std::endl;
    
    std::vector<std::thread> threads;
    
    // 1. 使用普通函数创建线程
    std::cout << "\n1. 使用普通函数创建线程:" << std::endl;
    threads.emplace_back(function_thread, "Func1", 3);
    
    // 2. 使用函数对象创建线程
    std::cout << "\n2. 使用函数对象创建线程:" << std::endl;
    FunctionObject func_obj;
    threads.emplace_back(func_obj, "FuncObj1", 3);
    
    // 3. 使用带状态的函数对象
    std::cout << "\n3. 使用带状态的函数对象:" << std::endl;
    CounterFunctor counter(10);
    threads.emplace_back(counter, "Counter1", 3);
    
    // 4. 使用lambda表达式
    std::cout << "\n4. 使用lambda表达式:" << std::endl;
    auto lambda_task = [](const std::string& name, int count) {
        for (int i = 0; i < count; ++i) {
            std::cout << "Lambda thread " << name << ": " << i << std::endl;
            std::this_thread::sleep_for(std::chrono::milliseconds(100));
        }
    };
    threads.emplace_back(lambda_task, "Lambda1", 3);
    
    // 5. 使用捕获变量的lambda
    std::cout << "\n5. 使用捕获变量的lambda:" << std::endl;
    int start_num = 100;
    std::string prefix = "Captured";
    threads.emplace_back([start_num, prefix](const std::string& name, int count) {
        for (int i = start_num; i < start_num + count; ++i) {
            std::cout << prefix << " lambda thread " << name << ": " << i << std::endl;
            std::this_thread::sleep_for(std::chrono::milliseconds(100));
        }
    }, "CapturedLambda", 3);
    
    // 6. 使用类的成员函数
    std::cout << "\n6. 使用类的成员函数:" << std::endl;
    TaskRunner runner;
    threads.emplace_back(&TaskRunner::run_task, &runner, "Member1", 3);
    
    // 7. 使用类的静态成员函数
    std::cout << "\n7. 使用类的静态成员函数:" << std::endl;
    threads.emplace_back(TaskRunner::static_task, "Static1", 3);
    
    // 8. 使用std::bind创建可调用对象
    std::cout << "\n8. 使用std::bind创建可调用对象:" << std::endl;
    auto bound_func = std::bind(function_thread, std::placeholders::_1, 2);
    threads.emplace_back(bound_func, "Bound1");
    
    // 9. 使用临时函数对象
    std::cout << "\n9. 使用临时函数对象:" << std::endl;
    threads.emplace_back(FunctionObject{}, "TempObj1", 3);
    
    // 10. 使用函数指针
    std::cout << "\n10. 使用函数指针:" << std::endl;
    void (*func_ptr)(const std::string&, int) = function_thread;
    threads.emplace_back(func_ptr, "FuncPtr1", 3);
    
    // 等待所有线程完成
    std::cout << "\n等待所有线程完成..." << std::endl;
    for (auto& t : threads) {
        if (t.joinable()) {
            t.join();
        }
    }
    
    std::cout << "\n=== 所有线程执行完毕 ===" << std::endl;
    
    return 0;
}