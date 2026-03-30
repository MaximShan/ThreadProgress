#pragma once



#include <iostream>
#include <thread>
#include <chrono>
#include <iomanip>
#include <vector>
#include <mutex>
#include <Windows.h>

class ThreadProgress {
private:
    int threadNum;  // номер потока
    int width;      // ширина прогресс-бара
    int delayMs;    // задержка между обновлениями (мс)
    int row;        // строка в консоли, где будет отображаться этот поток

public:
    ThreadProgress(int num, int rowNum, int w = 30, int d = 50);
    void run();
};


