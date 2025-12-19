#include <functional>
#include "boost/phoenix.hpp"
#include <fmt/base.h>
#include <fmt/color.h>

//int main()
//{
//    using namespace boost::phoenix::arg_names;
//
//    std::function<float(float, float)> test_function;
//    test_function = std::fmaxf;
//    test_function = std::multiplies<float>();
//    test_function = std::multiplies<>();
//    test_function = [x = 2](float a, float b) { return a * x + b; };
//    test_function = [](auto a, auto b) { return a * b; };
//    test_function = (arg1 + arg2) / 2;
//
//    std::string str{ "A small pond" };
//    std::function<bool(std::string)> is_empty;
//    is_empty = &std::string::empty;
//    fmt::print(fmt::fg(fmt::color::green) | fmt::bg(fmt::color::alice_blue) | fmt::emphasis::bold, "{}", is_empty(str));
//
//    return 0;
//}