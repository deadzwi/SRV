#include <chrono>
#include <coroutine>
#include <exception>
#include <iostream>
#include <string>
#include <thread>

struct Task {
    struct promise_type {
        int current_value = 0;

        Task get_return_object() {
            return Task{std::coroutine_handle<promise_type>::from_promise(*this)};
        }

        std::suspend_always initial_suspend() { return {}; }
        std::suspend_always final_suspend() noexcept { return {}; }
        void return_void() {}
        void unhandled_exception() { std::terminate(); }

        std::suspend_always yield_value(int value) {
            current_value = value;
            return {};
        }
    };

    std::coroutine_handle<promise_type> handle;

    explicit Task(std::coroutine_handle<promise_type> h) : handle(h) {}
    Task(const Task&) = delete;
    Task& operator=(const Task&) = delete;
    ~Task() { handle.destroy(); }

    void resume() { handle.resume(); }
    bool done() const { return handle.done(); }
    int value() const { return handle.promise().current_value; }
};

Task countProgress(int steps) {
    for (int step = 1; step <= steps; ++step) {
        std::this_thread::sleep_for(std::chrono::milliseconds(50));
        co_yield step;
    }
}

void printProgress(int current, int total, bool stages) {
    const char* name[] = {"Н", "и", "к", "и", "т", "а"};
    constexpr int width = 24;
    const int filled = current * width / total;
    const int percent = current * 100 / total;
    if (!stages) {
        std::cout << '\r';
    }
    std::cout << '[';
    for (int i = 0; i < width; ++i) {
        std::cout << (i < filled ? name[i % 6] : " ");
    }
    std::cout << "] " << percent << '%';
    if (stages) {
        std::cout << '\n';
    } else {
        std::cout << std::flush;
    }
}

int main(int argc, char* argv[]) {
    bool stages = argc == 2 && std::string(argv[1]) == "--stages";

    std::cout << "Пункт 1 — запуск корутины\n";
    auto example = [](int number) -> Task {
        std::cout << "Число из корутины: " << number << '\n';
        co_return;
    }(2607);
    example.resume();

    std::cout << "Пункт 2 — шкала прогресса. Имя: Никита\n";
    constexpr int steps = 20;
    auto task = countProgress(steps);
    printProgress(0, steps, stages);
    while (!task.done()) {
        task.resume();
        if (!task.done() && (!stages || task.value() % (steps / 4) == 0)) {
            printProgress(task.value(), steps, stages);
        }
    }
    if (!stages) {
        std::cout << '\n';
    }
    std::cout << "Корутина завершена.\n";
}
