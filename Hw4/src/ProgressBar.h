#pragma once

#include <iostream>
#include <string>
#include <chrono>
#include <thread>
#include <mutex>

class ProgressBar
{
private:
    int bar_width;
    size_t total;
    size_t current;
    std::string symbol;
    std::string empty;
    bool show_percentage;
    bool show_counters;
    std::mutex mtx;

public:
    ProgressBar(size_t total, int bar_width = 50, std::string symbol = "=", std::string empty = " ", bool show_percentage = true, bool show_counters = true)
        : total(total), bar_width(bar_width), symbol(symbol), empty(empty), show_percentage(show_percentage), show_counters(show_counters), current(0)
    {
        hideCursor();
    }

    ~ProgressBar()
    {
        showCursor();
    }

    void update(size_t progress)
    {
        std::lock_guard<std::mutex> lock(mtx);
        current = progress;
        show();
    }

    void increment(size_t step = 1)
    {
        std::lock_guard<std::mutex> lock(mtx);
        current += step;
        if (current > total)
            current = total;
        show();
    }

    void complete()
    {
        std::lock_guard<std::mutex> lock(mtx);
        current = total;
        show();
        std::cout << std::endl;
        showCursor();
    }

    void reset()
    {
        std::lock_guard<std::mutex> lock(mtx);
        current = 0;
        hideCursor();
    }

private:
    void show()
    {
        float progress_ratio = static_cast<float>(current) / total;
        int filled_length = static_cast<int>(progress_ratio * bar_width);
        int empty_length = bar_width - filled_length;

        std::string bar = std::string(filled_length, symbol[0]) + std::string(empty_length, empty[0]);

        std::cout << "\r["
                  << bar
                  << "]";

        if (show_counters)
        {
            std::cout << " " << current << "/" << total;
        }

        if (show_percentage)
        {
            std::cout << " " << static_cast<int>(progress_ratio * 100) << "%";
        }

        std::cout.flush();
    }

    void hideCursor()
    {
        std::cout << "\033[?25l" << std::flush;
    }

    void showCursor()
    {
        std::cout << "\033[?25h" << std::flush;
    }
};