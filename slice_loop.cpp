#include <cstdint>
#include <chrono>
#include <functional>
#include <iostream>
#include <thread>

void thread_work(uint64_t iterations, uint64_t& result){
    uint64_t x{1};
    for(uint64_t i = 0; i < iterations; i++){
        x = (x * 3) % 7;
    }
    result = x;
}

int main(){
    const uint64_t iterations_thread{5000000000}, iterations_main{6000000000};
    uint64_t x_thread{0}, x_main{1}, checksum{};

    const auto start = std::chrono::steady_clock::now();

    for(uint64_t i = 1; i <= iterations_main; i++){
        x_main = (x_main * 3) % 7;
    }

    std::thread t1(thread_work, iterations_thread, std::ref(x_thread));
    t1.join();

    checksum = x_main + x_thread;
    std::cout << "Checksum: " << checksum << std::endl;

    auto end = std::chrono::steady_clock::now();
    std::chrono::duration<double> diff = end - start;
    std::cout << "Duration [seconds]: " << diff.count() << std::endl;

    return 0;
}
