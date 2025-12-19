#include <algorithm>
#include <vector>
#include "boost/phoenix.hpp"
#include "fmt/ranges.h"

//int main()
//{
//    using namespace boost::phoenix::arg_names;
//    std::vector numbers{ 21, 5, 62, 42, 53 };
//    fmt::println("{}", numbers);
//    //std::partition(numbers.cbegin(), numbers.cend(), arg1 <= 42);
//    //fmt::println("{}", numbers);
//
//    std::vector numbers2{ 21, 5, 62, 42, 53 };
//    auto result = std::accumulate(numbers2.cbegin(), numbers2.cend(), 0, arg1 + arg2 * arg2 / 2);
//    fmt::println("{}", result);
//
//    return 0;
//}