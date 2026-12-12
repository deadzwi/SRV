#include <chrono>
#include <iomanip>
#include <iostream>
#include <mutex>
#include <string>
#include <thread>

std::mutex m;
bool useMutex = true;

void Func(std::string name) {
    using namespace std::chrono;
    long double i = 0;
    const auto end = steady_clock::now() + seconds(1);
    while (steady_clock::now() < end) {
        i += 1e-9L;
    }

    if (useMutex) m.lock();
    std::cout << name << ": " << i << std::endl;
    if (useMutex) m.unlock();
}

int main(int argc, char* argv[]) {
    useMutex = argc == 1 || std::string(argv[1]) != "--no-mutex";
    std::cout << (useMutex ? "With mutex\n" : "Without mutex\n");
    std::cout << std::fixed << std::setprecision(9);

    std::thread thread1(Func, "t1");
    std::thread thread2(Func, "t2");
    std::thread thread3(Func, "t3");
    thread1.join();
    thread2.join();
    thread3.join();
}
