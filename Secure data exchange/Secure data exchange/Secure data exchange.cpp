#include <iostream>
#include <mutex>
#include <thread>
#include <utility>   
#include <cstdlib>


class Data 
{
public:
    explicit Data(int value = 0) : value_(value) {}

    int get() const { return value_; }

    
    friend void swap_lock(Data& a, Data& b)
    {
        if (&a == &b) return;  

        std::lock(a.mtx_, b.mtx_);
        
        std::lock_guard<std::mutex> lg1(a.mtx_, std::adopt_lock);
        std::lock_guard<std::mutex> lg2(b.mtx_, std::adopt_lock);

        std::swap(a.value_, b.value_);
    }

    
    friend void swap_scoped(Data& a, Data& b)
    {
        if (&a == &b) return;

        std::scoped_lock lock(a.mtx_, b.mtx_);
        std::swap(a.value_, b.value_);
    }

    
    friend void swap_unique(Data& a, Data& b)
    {
        if (&a == &b) return;

        std::unique_lock<std::mutex> lk1(a.mtx_, std::defer_lock);
        std::unique_lock<std::mutex> lk2(b.mtx_, std::defer_lock);

        std::lock(lk1, lk2);
        std::swap(a.value_, b.value_);
    }


private:
    int value_{};
    mutable std::mutex mtx_;
};


int main()
{
    Data d1(42), d2(100);

    std::cout << "Before swap: d1=" << d1.get() << ", d2=" << d2.get() << '\n';

    swap_scoped(d1, d2); 
    std::cout << "After swap_scoped: d1=" << d1.get() << ", d2=" << d2.get() << '\n';

    swap_lock(d1, d2); 
    std::cout << "After swap_lock: d1=" << d1.get() << ", d2=" << d2.get() << '\n';

    swap_unique(d1, d2); 
    std::cout << "After swap_unique: d1=" << d1.get() << ", d2=" << d2.get() << '\n';

    return EXIT_SUCCESS;
}
