#include <iostream>
#include <thread>
#include <vector>
#include <chrono>
#include <mutex>
#include <iomanip>
#include <sstream>
#include <cstdlib>


std::mutex cout_mtx;   
const int PROGRESS_LEN = 30; 


void worker(int index, int steps, int delay_ms)
{
    using clock = std::chrono::steady_clock;
    auto start = clock::now();
    auto id = std::this_thread::get_id();

    for (int i = 1; i <= steps; ++i)
    {
        std::this_thread::sleep_for(std::chrono::milliseconds(delay_ms));

        std::ostringstream oss;
        oss << std::setw(2) << index << "  "
            << id << "  [";  

        for (int j = 0; j < PROGRESS_LEN; ++j)
            oss << (j < i * PROGRESS_LEN / steps ? '#' : ' ');

        oss << "]";

        {
            std::lock_guard<std::mutex> lock(cout_mtx);
            std::cout << "\033[" << (index + 1) << ";1H" 
                << oss.str() << std::flush;
        }
    }

    auto end = clock::now();
    std::chrono::duration<double> diff = end - start;

    {
        std::lock_guard<std::mutex> lock(cout_mtx);
        std::cout << "\033[" << (index + 1) << ";1H"
            << std::setw(2) << index << "  "
            << id << "  "
            << std::string(PROGRESS_LEN, '#')
            << "   " << std::fixed << std::setprecision(3)
            << diff.count() << "s" << std::flush;
    }
}


int main()
{
    int num_threads = 4;
    int steps = 40;          
    int delay_ms = 100;     

    std::cout << "\033[2J\033[H"; 

    std::vector<std::thread> threads;
    for (int i = 0; i < num_threads; ++i)
    {
        threads.emplace_back(worker, i, steps, delay_ms + i * 10); 
    }

    for (auto& t : threads) t.join();

    std::cout << "\nAll calculations are completed.\n";

    return EXIT_SUCCESS;
}
