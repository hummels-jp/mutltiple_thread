#include <iostream>
#include <thread>
#include <chrono>
#include <string>
#include <vector>
#include <functional>

// ========== 可调用对象类型示例 ==========

// 1. 普通函数
void simple_function(const std::string& name) {
    std::cout << "普通函数线程: " << name << " 正在运行" << std::endl;
    std::this_thread::sleep_for(std::chrono::milliseconds(500));
    std::cout << "普通函数线程: " << name << " 完成" << std::endl;
}

// 2. 函数对象(仿函数)
class MyFunctor {
    std::string message;
public:
    MyFunctor(const std::string& msg) : message(msg) {}
    
    void operator()(const std::string& name) {
        std::cout << "函数对象线程: " << name << " - " << message << std::endl;
        std::this_thread::sleep_for(std::chrono::milliseconds(500));
        std::cout << "函数对象线程: " << name << " 完成" << std::endl;
    }
};

// 3. 类的成员函数
class Worker {
    std::string worker_id;
public:
    Worker(const std::string& id) : worker_id(id) {}
    
    void do_work(const std::string& task_name) {
        std::cout << "成员函数线程: " << worker_id << " 执行任务 " << task_name << std::endl;
        std::this_thread::sleep_for(std::chrono::milliseconds(500));
        std::cout << "成员函数线程: " << worker_id << " 完成任务 " << task_name << std::endl;
    }
    
    static void static_work(const std::string& task_name) {
        std::cout << "静态成员函数线程: 执行静态任务 " << task_name << std::endl;
        std::this_thread::sleep_for(std::chrono::milliseconds(500));
        std::cout << "静态成员函数线程: 完成静态任务 " << task_name << std::endl;
    }
};

int main() {
    std::cout << "=== C++ 可调用对象创建线程示例 ===" << std::endl;
    
    std::vector<std::thread> threads;
    
    // ========== 1. 使用普通函数 ==========
    std::cout << "\n1. 使用普通函数创建线程:" << std::endl;
    threads.emplace_back(simple_function, "Thread-1");
    
    // ========== 2. 使用函数对象 ==========
    std::cout << "\n2. 使用函数对象创建线程:" << std::endl;
    MyFunctor functor("自定义消息");
    threads.emplace_back(functor, "Thread-2");
    
    // ========== 3. 使用临时函数对象 ==========
    std::cout << "\n3. 使用临时函数对象创建线程:" << std::endl;
    threads.emplace_back(MyFunctor("临时对象消息"), "Thread-3");
    
    // ========== 4. 使用Lambda表达式 ==========
    std::cout << "\n4. 使用Lambda表达式创建线程:" << std::endl;
    threads.emplace_back([](const std::string& name) {
        std::cout << "Lambda线程: " << name << " 正在运行" << std::endl;
        std::this_thread::sleep_for(std::chrono::milliseconds(500));
        std::cout << "Lambda线程: " << name << " 完成" << std::endl;
    }, "Thread-4");
    
    // ========== 5. 使用捕获变量的Lambda ==========
    std::cout << "\n5. 使用捕获变量的Lambda创建线程:" << std::endl;
    std::string prefix = "特殊前缀";
    int thread_id = 5;
    threads.emplace_back([prefix, thread_id](const std::string& name) {
        std::cout << "捕获Lambda线程: " << prefix << "-" << thread_id << " " << name << std::endl;
        std::this_thread::sleep_for(std::chrono::milliseconds(500));
        std::cout << "捕获Lambda线程: " << prefix << "-" << thread_id << " 完成" << std::endl;
    }, "Thread-5");
    
    // ========== 6. 使用类的成员函数 ==========
    std::cout << "\n6. 使用类的成员函数创建线程:" << std::endl;
    Worker worker("Worker-001");
    threads.emplace_back(&Worker::do_work, &worker, "重要任务");
    
    // ========== 7. 使用静态成员函数 ==========
    std::cout << "\n7. 使用静态成员函数创建线程:" << std::endl;
    threads.emplace_back(Worker::static_work, "静态任务");
    
    // ========== 8. 使用std::bind ==========
    std::cout << "\n8. 使用std::bind创建可调用对象:" << std::endl;
    auto bound_function = std::bind(simple_function, std::placeholders::_1);
    threads.emplace_back(bound_function, "Bound-Thread");
    
    // ========== 9. 使用函数指针 ==========
    std::cout << "\n9. 使用函数指针创建线程:" << std::endl;
    void (*func_ptr)(const std::string&) = simple_function;
    threads.emplace_back(func_ptr, "FuncPtr-Thread");
    
    // 等待所有线程完成
    std::cout << "\n等待所有线程执行完成...\n" << std::endl;
    for (auto& t : threads) {
        if (t.joinable()) {
            t.join();
        }
    }
    
    std::cout << "\n=== 所有线程执行完毕 ===" << std::endl;
    
    // ========== 10. 显示可调用对象的特点 ==========
    std::cout << "\n=== 可调用对象总结 ===" << std::endl;
    std::cout << "1. 普通函数 - 最简单的可调用对象" << std::endl;
    std::cout << "2. 函数对象(仿函数) - 可以保存状态" << std::endl;
    std::cout << "3. Lambda表达式 - 灵活便捷，可以捕获外部变量" << std::endl;
    std::cout << "4. 成员函数 - 需要对象实例" << std::endl;
    std::cout << "5. 静态成员函数 - 不需要对象实例" << std::endl;
    std::cout << "6. std::bind - 可以绑定参数" << std::endl;
    std::cout << "7. 函数指针 - C风格的函数调用" << std::endl;
    
    return 0;
}