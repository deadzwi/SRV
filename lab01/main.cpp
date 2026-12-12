#include <chrono>
#include <ctime>
#include <iomanip>
#include <iostream>
#include <limits>
#include <mutex>
#include <string>
#include <thread>

#ifndef LAB01_PART
#define LAB01_PART 1
#endif

constexpr unsigned repetitions = 10'000'000;

int factorial(int n) {
    int result = 1;
    for (int factor = 2; factor <= n; ++factor) {
        result *= factor;
    }
    return result;
}

int runFactorials() {
    int result = 0;
    for (unsigned run = 0; run < repetitions; ++run) {
        result = factorial(10);
    }
    return result;
}

void warmup() {
    const std::string s = "01234";
    unsigned int i = static_cast<unsigned int>(s.size() - 1);

    std::cout << "Исходный цикл до первого недопустимого индекса:\n";
    while (i < s.size()) {
        std::cout << "i = " << i << ", символ = " << s[i] << '\n';
        --i;
    }

    std::cout << "Следующий индекс: " << i
              << " (UINT_MAX = " << std::numeric_limits<unsigned int>::max()
              << ")\n";
    std::cout << "Следующее обращение к строке вызовет неопределённое поведение.\n";

    std::cout << "Исправленный цикл: ";
    for (std::size_t position = s.size(); position > 0; --position) {
        std::cout << s[position - 1];
    }
    std::cout << '\n';
}

int factorialBenchmark() {
    const std::clock_t start = std::clock();
    const auto result = runFactorials();
    const std::clock_t end = std::clock();
    if (start == static_cast<std::clock_t>(-1) ||
        end == static_cast<std::clock_t>(-1)) {
        std::cerr << "Не удалось получить время через clock().\n";
        return 1;
    }

    const double seconds = static_cast<double>(end - start) / CLOCKS_PER_SEC;
    std::cout << "Итераций в исходном цикле: " << repetitions
              << "\n10! = " << result
              << "\nВремя по clock(): " << std::fixed << std::setprecision(6)
              << seconds << " с\n";
    return 0;
}

std::mutex outputMutex;

void Func(std::string name) {
    const auto result = runFactorials();
    const std::lock_guard lock(outputMutex);
    std::cout << name << ": 10! = " << result << '\n';
}

void threadBenchmark() {
    using Clock = std::chrono::steady_clock;

    std::cout << "Итераций в исходном цикле за один вызов: " << repetitions << '\n';
    std::cout << "Параллельный запуск:\n";
    const auto parallelStart = Clock::now();
    std::thread thread1(Func, "t1");
    std::thread thread2(Func, "t2");
    thread1.join();
    thread2.join();
    const std::chrono::duration<double> parallel = Clock::now() - parallelStart;

    std::cout << "Последовательный запуск:\n";
    const auto sequentialStart = Clock::now();
    Func("t1");
    Func("t2");
    const std::chrono::duration<double> sequential = Clock::now() - sequentialStart;

    std::cout << std::fixed << std::setprecision(6)
              << "Параллельно:     " << parallel.count() << " с\n"
              << "Последовательно: " << sequential.count() << " с\n"
              << "Ускорение:       " << sequential.count() / parallel.count() << " раза\n";
}

int main() {
    if constexpr (LAB01_PART == 1) {
        warmup();
    } else if constexpr (LAB01_PART == 2) {
        return factorialBenchmark();
    } else {
        threadBenchmark();
    }
}
