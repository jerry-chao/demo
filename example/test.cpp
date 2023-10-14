#include <iostream>
#include <future>
#include <chrono>
#include <thread>

void retry_operation(int max_retries, std::chrono::seconds retry_interval)
{
    int retries = 0;
    while (retries < max_retries) {
        try {
            // perform operation here
            // if successful, break out of the loop
            std::cout << retries << std::endl;
            std::cout << "Operation successful." << std::endl;
            throw std::exception();
            break;
        } catch (const std::exception& e) {
            std::cerr << "Operation failed: " << e.what() << std::endl;
            ++retries;
            if (retries >= max_retries) {
                std::cerr << "Max retries reached, giving up." << std::endl;
                break;
            }
            std::cerr << "Retrying in " << retry_interval.count() << " minutes..." << std::endl;
            std::this_thread::sleep_for(retry_interval);
        }
    }
}

int main()
{
    auto future = std::async(std::launch::async, retry_operation, 10, std::chrono::seconds(5));
    // continue with normal execution here
    while (true)
    {
        std::cout << "main thread" << std::endl;
        std::this_thread::sleep_for(std::chrono::seconds(1));
    }
    
    return 0;
}