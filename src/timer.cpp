#include "timer.h"

// windows.h підключаємо окремо від raylib, щоб уникнути конфліктів імен.
#define WIN32_LEAN_AND_MEAN
#define NOMINMAX
#include <windows.h>

double Timer::NowMilliseconds() {
    LARGE_INTEGER frequency;
    LARGE_INTEGER counter;
    QueryPerformanceFrequency(&frequency);
    QueryPerformanceCounter(&counter);

    return static_cast<double>(counter.QuadPart) * 1000.0 / frequency.QuadPart;
}