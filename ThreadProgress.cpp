#include "ThreadProgress.h"

extern std::mutex Mutex;

ThreadProgress::ThreadProgress(int num, int rowNum, int w, int d)
    : threadNum(num), width(w), delayMs(d), row(rowNum) {
}

void ThreadProgress::run() {
    auto start = std::chrono::steady_clock::now();
    auto thread_id = std::this_thread::get_id();

    for (int i = 0; i <= 100; i++) {
        int pos = width * i / 100;
        auto now = std::chrono::steady_clock::now();
        std::chrono::duration<double> elapsed = now - start;

        {
            std::lock_guard<std::mutex> lock(Mutex);

            COORD coord;
            coord.X = 0;
            coord.Y = row;
            SetConsoleCursorPosition(GetStdHandle(STD_OUTPUT_HANDLE), coord);

            std::cout << std::setw(6) << threadNum
                << " | " << std::setw(18) << thread_id
                << " | [";

            for (int j = 0; j < width; j++) {
                if (j < pos) std::cout << "#";
                else std::cout << "-";
            }

            std::cout << "] "
                << std::setw(3) << i << "% | "
                << std::fixed << std::setprecision(5)
                << elapsed.count() << "s"
                << std::flush;
        }

        std::this_thread::sleep_for(std::chrono::milliseconds(delayMs));
    }
}