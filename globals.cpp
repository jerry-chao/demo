#include "define.h"
#include <chrono>
#include <ctime>

FILE *logfile;
char time_str[100];

void get_time_str()
{
    auto now = std::chrono::system_clock::now();
    std::time_t time = std::chrono::system_clock::to_time_t(now);
    strftime(time_str, sizeof(time_str), "%Y-%m-%d %H:%M:%S", localtime(&time));
}