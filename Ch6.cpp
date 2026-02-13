#include "fmt/core.h"
#include <vector>
//#include <functional>
//#include <string>
//#include <iostream>
//#include <mutex>
//#include <optional>


//template <typename F>
//class lazy_val
//{
//private:
//    F m_computation;
//    mutable std::optional<decltype(m_computation())> m_value;
//    mutable std::mutex m_value_lock;
//
//public:
//    lazy_val(F function) : m_computation(function)
//    {
//    }
//
//    lazy_val(lazy_val&& other) : m_computation(std::move(other.m_computation))
//    {
//    }
//
//    operator decltype(m_computation()) () const
//    {
//        std::lock_guard<std::mutex> lock(m_value_lock);
//
//        if (!m_value)
//        {
//            m_value = std::invoke(m_computation);
//        }
//
//        return *m_value;
//    }
//
//};
//
//template <typename F>
//lazy_val<F> make_lazy_val(F&& function)
//{
//    return lazy_val<F>(std::forward<F>(function));
//}
//
//struct _make_lazy_val_helper
//{
//    template <typename F>
//    auto operator - (F&& function) const
//    {
//        return lazy_val<F>(function);
//    }
//} make_lazy_val_helper;
//
//#define lazy make_lazy_val_helper - [=]
//
//int main(int argc, char* argv[])
//{
//    int number = 6;
//
//    auto val = lazy
//    {
//        std::cout << "Calculating the answer..." << std::endl;
//        std::cout << "while the number is: " << number << std::endl;
//        return 42;
//    };
//
//    number = 2;
//
//    std::cout << "Lazy value defined" << std::endl;
//
//    std::cout << val << std::endl;
//}


class fib_cache
{
public:
    fib_cache() : m_previous{ 0 }, m_last{ 1 }, m_size{ 2 }
    {
    }

    size_t size() const
    {
        return m_size;
    }

    unsigned int operator[](unsigned int n) const
    {
        return n == m_size - 1 ? m_last :
            n == m_size - 2 ? m_previous :
            throw std::out_of_range("The value is no longer in the cache");
    }

    void push_back(unsigned int value)
    {
        m_size++;
        m_previous = m_last;
        m_last = value;
    }


private:
    unsigned int m_previous;
    unsigned int m_last;
    size_t m_size;
} cache;

static unsigned int fib(unsigned int n)
{
    if (cache.size() > n)
    {
        return cache[n];
    }

    const auto result = fib(n - 1) + fib(n - 2);
    cache.push_back(result);
    return result;
}

int main()
{
    for (int i = 0; i < 10; ++i)
    {
        fmt::println("{}", fib(i));
    }
    return 0;
}
