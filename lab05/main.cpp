#include <atomic>
#include <algorithm>
#include <chrono>
#include <condition_variable>
#include <functional>
#include <iomanip>
#include <iostream>
#include <mutex>
#include <thread>

class AtomicMutex {
    std::atomic<bool> locked{false};

public:
    void lock() {
        bool expected = false;
        while (!locked.compare_exchange_weak(expected, true)) {
            expected = false;
        }
    }

    void unlock() {
        locked.store(false);
    }
};

using namespace std::chrono;

struct Table {
    AtomicMutex mutex;
    std::condition_variable_any changed;
    int dish[3] = {3000, 3000, 3000};
    int eaten[3] = {};
    int round = 0;
    int remaining = 0;
    int alive = 3;
    const char* result = nullptr;
};

void eat(Table& table, int i, int gluttony) {
    int lastRound = 0;
    std::unique_lock lock(table.mutex);
    while (table.eaten[i] <= 10000) {
        table.changed.wait(lock, [&] {
            return table.result || table.round != lastRound;
        });
        if (table.result) return;

        lastRound = table.round;
        int portion = std::min(table.dish[i], gluttony);
        table.dish[i] -= portion;
        table.eaten[i] += portion;
        if (table.eaten[i] > 10000) --table.alive;
        if (table.dish[i] == 0) table.result = "Кука уволили";
        else if (table.alive == 0) table.result = "Кук не получил зарплату.";
        --table.remaining;
        table.changed.notify_all();
    }
}

void cook(Table& table, int efficiency) {
    const auto end = steady_clock::now() + 5s;
    while (true) {
        std::unique_lock lock(table.mutex);
        if (steady_clock::now() >= end) {
            table.result = "Кук уволился сам!";
            table.changed.notify_all();
            return;
        }

        for (int i = 0; i < 3; ++i) {
            if (table.eaten[i] <= 10000) table.dish[i] += efficiency;
        }
        ++table.round;
        table.remaining = table.alive;
        table.changed.notify_all();
        table.changed.wait(lock, [&] {
            return table.result || table.remaining == 0;
        });
        if (table.result) return;
        lock.unlock();
        std::this_thread::sleep_for(10ms);
    }
}

void run(int number, int gluttony, int efficiency) {
    Table table;
    std::cout << "Сценарий " << number << ": прожорливость " << gluttony
              << ", производительность на тарелку " << efficiency << '\n';
    const auto start = steady_clock::now();
    std::thread first(eat, std::ref(table), 0, gluttony);
    std::thread second(eat, std::ref(table), 1, gluttony);
    std::thread third(eat, std::ref(table), 2, gluttony);
    std::thread chef(cook, std::ref(table), efficiency);
    chef.join();
    first.join();
    second.join();
    third.join();

    duration<double> elapsed = steady_clock::now() - start;
    std::cout << table.result << '\n';
    for (int i = 0; i < 3; ++i) {
        std::cout << "Толстяк " << i + 1 << ": съел " << table.eaten[i]
                  << ", осталось на тарелке " << table.dish[i]
                  << (table.eaten[i] > 10000 ? ", лопнул\n" : ", жив\n");
    }
    std::cout << "Раундов: " << table.round << ", прошло "
              << std::fixed << std::setprecision(3) << elapsed.count() << " с\n\n";
}

int main() {
    std::cout << "Самодельный мьютекс на атомарной переменной\n";
    run(1, 4000, 1);
    run(2, 11000, 11000);
    run(3, 1, 1);
}
