#include <functional>
#include <charconv>
#include <iostream>
#include <mutex>
#include <string_view>
#include <thread>

int coins = 101;
int Bob_coins = 0;
int Tom_coins = 0;
bool bobTurn = true;
std::mutex m;

void coin_sharing(bool isBob, int& pocket, bool showSteps) {
    while (true) {
        {
            std::lock_guard lock(m);
            if (coins == 0 || (coins == 1 && bobTurn)) return;

            if (isBob == bobTurn) {
                --coins;
                ++pocket;
                bobTurn = !bobTurn;
                if (showSteps) {
                    std::cout << (isBob ? "Боб" : "Том") << " взял монету. Боб: " << Bob_coins
                              << ", Том: " << Tom_coins << ", в мешке: " << coins << '\n';
                }
            }
        }
        std::this_thread::yield();
    }
}

void run(int total, bool showSteps) {
    coins = total;
    Bob_coins = Tom_coins = 0;
    bobTurn = true;
    std::thread bob(coin_sharing, true, std::ref(Bob_coins), showSteps);
    std::thread tom(coin_sharing, false, std::ref(Tom_coins), showSteps);
    bob.join();
    tom.join();

    std::cout << "Старт: " << total << " | Боб: " << Bob_coins
              << " | Том: " << Tom_coins << " | Покойнику: " << coins
              << " | Всего: " << Bob_coins + Tom_coins + coins << '\n';
}

int main(int argc, char* argv[]) {
    if (argc == 2 && std::string_view(argv[1]) == "--summary") {
        constexpr int examples[] = {0, 1, 2, 5, 100, 101};
        for (int total : examples) {
            run(total, false);
        }
        return 0;
    }

    int total = 101;
    if (argc == 2) {
        const std::string_view input = argv[1];
        const auto result = std::from_chars(input.data(), input.data() + input.size(), total);
        if (result.ec != std::errc{} || result.ptr != input.data() + input.size() || total < 0) {
            std::cerr << "Укажи целое неотрицательное количество монет.\n";
            return 1;
        }
    } else if (argc > 2) {
        std::cerr << "Использование: lab03 [число | --summary]\n";
        return 1;
    }
    run(total, true);
}
