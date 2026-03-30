#include <iostream>
#include <thread>
#include <chrono>
#include <iomanip>
#include <vector>
#include <mutex>
#include <Windows.h>
#include <cstdlib>   
#include <ctime>
#include "ThreadProgress.h"

std::mutex Mutex;

int main() {
    SetConsoleCP(1251);
    SetConsoleOutputCP(1251);

    const int numThreads = 5;
    const int barWidth = 30;

    std::cout << std::left
        << std::setw(6) << "Поток"
        << " | " << std::setw(18) << "ID"
        << " | Прогресс                              | Время\n";

    for (int i = 0; i < numThreads; i++) {
        std::cout << std::setw(6) << i
            << " | " << std::setw(18) << " "
            << " | " << std::string(barWidth + 2, ' ')
            << " | \n";
    }

    std::srand(static_cast<unsigned int>(std::time(nullptr)));
    std::vector<std::thread> threads;

    for (int i = 0; i < numThreads; i++) {
        int randomDelay = 20 + (std::rand() % (150 - 20 + 1));
        threads.emplace_back([i, randomDelay]() {
            ThreadProgress tp(i, i + 1, 30, randomDelay);
            tp.run();
            });
    }

    for (auto& t : threads) t.join();

    std::cout << "\n\n\n\n";

    return 0;
}