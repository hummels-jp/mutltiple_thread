#include <iostream>
#include <thread>
#include <chrono>
#include <string>
#include <vector>
#include <functional>

// ========== Callable Object Examples ==========

// 1. Regular Function
void simple_function(const std::string& name) {
    std::cout << "Regular Function Thread: " << name << " is running" << std::endl;
    std::this_thread::sleep_for(std::chrono::milliseconds(500));
    std::cout << "Regular Function Thread: " << name << " completed" << std::endl;
}

// 2. Function Object (Functor)
class MyFunctor {
    std::string message;
public:
    MyFunctor(const std::string& msg) : message(msg) {}
    
    void operator()(const std::string& name) {
        std::cout << "Function Object Thread: " << name << " - " << message << std::endl;
        std::this_thread::sleep_for(std::chrono::milliseconds(500));
        std::cout << "Function Object Thread: " << name << " completed" << std::endl;
    }
};

// 3. Class Member Functions
class Worker {
    std::string worker_id;
public:
    Worker(const std::string& id) : worker_id(id) {}
    
    void do_work(const std::string& task_name) {
        std::cout << "Member Function Thread: " << worker_id << " executing task " << task_name << std::endl;
        std::this_thread::sleep_for(std::chrono::milliseconds(500));
        std::cout << "Member Function Thread: " << worker_id << " completed task " << task_name << std::endl;
    }
    
    static void static_work(const std::string& task_name) {
        std::cout << "Static Member Function Thread: executing static task " << task_name << std::endl;
        std::this_thread::sleep_for(std::chrono::milliseconds(500));
        std::cout << "Static Member Function Thread: completed static task " << task_name << std::endl;
    }
};

int main() {
    std::cout << "=== C++ Callable Objects for Thread Creation Demo ===" << std::endl;
    
    std::vector<std::thread> threads;
    
    // ========== 1. Using Regular Function ==========
    std::cout << "\n1. Creating thread with Regular Function:" << std::endl;
    threads.emplace_back(simple_function, "Thread-1");
    
    // ========== 2. Using Function Object ==========
    std::cout << "\n2. Creating thread with Function Object:" << std::endl;
    MyFunctor functor("Custom Message");
    threads.emplace_back(functor, "Thread-2");
    
    // ========== 3. Using Temporary Function Object ==========
    std::cout << "\n3. Creating thread with Temporary Function Object:" << std::endl;
    threads.emplace_back(MyFunctor("Temporary Object Message"), "Thread-3");
    
    // ========== 4. Using Lambda Expression ==========
    std::cout << "\n4. Creating thread with Lambda Expression:" << std::endl;
    threads.emplace_back([](const std::string& name) {
        std::cout << "Lambda Thread: " << name << " is running" << std::endl;
        std::this_thread::sleep_for(std::chrono::milliseconds(500));
        std::cout << "Lambda Thread: " << name << " completed" << std::endl;
    }, "Thread-4");
    
    // ========== 5. Using Lambda with Captured Variables ==========
    std::cout << "\n5. Creating thread with Lambda (capturing variables):" << std::endl;
    std::string prefix = "Special Prefix";
    int thread_id = 5;
    threads.emplace_back([prefix, thread_id](const std::string& name) {
        std::cout << "Capturing Lambda Thread: " << prefix << "-" << thread_id << " " << name << std::endl;
        std::this_thread::sleep_for(std::chrono::milliseconds(500));
        std::cout << "Capturing Lambda Thread: " << prefix << "-" << thread_id << " completed" << std::endl;
    }, "Thread-5");
    
    // ========== 6. Using Class Member Function ==========
    std::cout << "\n6. Creating thread with Class Member Function:" << std::endl;
    Worker worker("Worker-001");
    threads.emplace_back(&Worker::do_work, &worker, "Important Task");
    
    // ========== 7. Using Static Member Function ==========
    std::cout << "\n7. Creating thread with Static Member Function:" << std::endl;
    threads.emplace_back(Worker::static_work, "Static Task");
    
    // ========== 8. Using std::bind ==========
    std::cout << "\n8. Creating thread with std::bind:" << std::endl;
    auto bound_function = std::bind(simple_function, std::placeholders::_1);
    threads.emplace_back(bound_function, "Bound-Thread");
    
    // ========== 9. Using Function Pointer ==========
    std::cout << "\n9. Creating thread with Function Pointer:" << std::endl;
    void (*func_ptr)(const std::string&) = simple_function;
    threads.emplace_back(func_ptr, "FuncPtr-Thread");
    
    // Wait for all threads to complete
    std::cout << "\nWaiting for all threads to complete...\n" << std::endl;
    for (auto& t : threads) {
        if (t.joinable()) {
            t.join();
        }
    }
    
    std::cout << "\n=== All threads completed ===" << std::endl;
    
    // ========== 10. Summary of Callable Objects ==========
    std::cout << "\n=== Callable Objects Summary ===" << std::endl;
    std::cout << "1. Regular Function - Simplest callable object" << std::endl;
    std::cout << "2. Function Object (Functor) - Can maintain state" << std::endl;
    std::cout << "3. Lambda Expression - Flexible and convenient, can capture external variables" << std::endl;
    std::cout << "4. Member Function - Requires object instance" << std::endl;
    std::cout << "5. Static Member Function - No object instance required" << std::endl;
    std::cout << "6. std::bind - Can bind parameters" << std::endl;
    std::cout << "7. Function Pointer - C-style function calling" << std::endl;
    
    return 0;
}