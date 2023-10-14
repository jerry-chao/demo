#include <chrono>
#include <iostream>
#include <mutex>
#include <thread>

class Timer {
public:
    Timer() : m_start_time(std::chrono::steady_clock::now()) {}

    void reset() {
        std::lock_guard<std::mutex> lock(m_mutex);
        m_start_time = std::chrono::steady_clock::now();
    }

    double elapsed() const {
        std::lock_guard<std::mutex> lock(m_mutex);
        auto elapsed_time = std::chrono::duration_cast<std::chrono::milliseconds>(std::chrono::steady_clock::now() - m_start_time);
        return elapsed_time.count() / 1000.0;
    }

private:
    std::chrono::steady_clock::time_point m_start_time;
    mutable std::mutex m_mutex;
};