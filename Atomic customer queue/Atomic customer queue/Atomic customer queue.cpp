#include <iostream>
#include <thread>
#include <chrono>
#include <atomic>
#include <cstdlib>


std::atomic<bool> finished{ false };
std::atomic<int> clients{ 0 };        
int MAX_CLIENTS = 10;               


void client_thread()
{
    while (!finished.load(std::memory_order_acquire))
    {
        int current = clients.load(std::memory_order_relaxed);
        if (current < MAX_CLIENTS)
        {
            int old = clients.fetch_add(1, std::memory_order_acq_rel);
            if (old < MAX_CLIENTS) 
            {
                std::cout << "[Customer] A new customer has arrived. Total in queue: " << (old + 1) << std::endl;
            }
            else 
            {
                clients.fetch_sub(1, std::memory_order_acq_rel);
            }
        }
        std::this_thread::sleep_for(std::chrono::seconds(1));
    }
}


void operator_thread()
{
    while (true)
    {
        std::this_thread::sleep_for(std::chrono::seconds(2));

        int current = clients.load(std::memory_order_acquire);
        if (current > 0)
        {
            int old = clients.fetch_sub(1, std::memory_order_acq_rel);
            std::cout << "[Operator] Customer served. Remaining in queue: " << (old - 1) << std::endl;
        }
        else if (finished.load(std::memory_order_acquire))
        {
            std::cout << "[Operator] There are no more customers. Work is complete.." << std::endl;
            break;
        }
    }
}


int main()
{
    std::cout << "Enter the maximum number of customers: ";
    std::cin >> MAX_CLIENTS;

    std::thread t1(client_thread);
    std::thread t2(operator_thread);

    
    std::this_thread::sleep_for(std::chrono::seconds(MAX_CLIENTS));
    finished.store(true, std::memory_order_release);

    t1.join();
    t2.join();

    std::cout << "Simulation complete." << std::endl;

    return EXIT_SUCCESS;
}
