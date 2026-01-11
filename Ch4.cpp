#include <algorithm>
#include <functional>
#include <numbers>
#include <vector>
#include "fmt/base.h"
#include "fmt/ranges.h"
#include <iostream>

class person_t
{
public:
    person_t(const std::string name, const std::string surname) : _name(name), _surname(surname)
    {
    }

    std::string name() const
    {
        return _name;
    }

    std::string surname() const
    {
        return _surname;
    }

    enum class output_format_t
    {
        name_only,
        full_name
    };

    void print(std::ostream& out, person_t::output_format_t format) const
    {
        if (format == person_t::output_format_t::name_only)
        {
            out << name() << '\n';
        }
        else if (format == person_t::output_format_t::full_name)
        {
            out << name() << ' ' << surname() << '\n';
        }
    }

private:
    std::string _name;
    std::string _surname;
};

//class greater_than
//{
//public:
//    greater_than(int value) : _value(value)
//    {
//    }
//
//    bool operator()(int arg) const
//    {
//        return arg > _value;
//    }
//
//private:
//    int _value;
//};

//template<typename Function, typename SecondArgType>
//class partial_application_on_2nd_impl
//{
//public:
//    partial_application_on_2nd_impl(Function function, SecondArgType second_arg)
//        : _function(function), _second_arg(second_arg)
//    {
//    }
//
//    template<typename FirstArgType>
//    auto operator()(FirstArgType&& first_arg) const
//    {
//        return _function(std::forward<FirstArgType>(first_arg), _second_arg);
//    }
//
//private:
//    const Function _function;
//    const SecondArgType _second_arg;
//};
//
//template<typename Function, typename SecondArgType>
//static partial_application_on_2nd_impl<Function, SecondArgType> bind2nd(Function&& function, SecondArgType&& second_arg)
//{
//    return partial_application_on_2nd_impl<Function, SecondArgType>(std::forward<Function>(function), std::forward<SecondArgType>(second_arg));
//}

static void print_person(const person_t& person, std::ostream& out, person_t::output_format_t format)
{
    if (format == person_t::output_format_t::name_only)
    {
        out << person.name() << '\n';
    }
    else if (format == person_t::output_format_t::full_name)
    {
        out << person.name() << ' ' << person.surname() << '\n';
    }
}


static auto print_person(const person_t& person)
{
    return [&](std::ostream& out)
    {
        return [&](person_t::output_format_t format)
        {
            print_person(person, out, format);
        };
    };
}

static bool greater(double lhs, double rhs)
{
    return lhs > rhs;
}

static auto greater_curried(double lhs)
{
    return [lhs](double rhs) { return lhs > rhs; };
}

//int main()
//{
    //fmt::print("{}", greater_curried(42)(12));
    //greater_than greater_than42(42);

    //fmt::print("{}\n", greater_than42(1));
    //fmt::print("{}\n", greater_than42(51));

    //std::vector<int> numbers{ 1, 43, 2, 65, 3, 12, 78 };
    //auto last = std::partition(numbers.begin(), numbers.end(), greater_than(6));
    //std::vector<int> result;
    //std::copy(numbers.begin(), last, back_inserter(result));
    //std::sort(result.begin(), result.end());
    //fmt::print("{}\n", result);

    //auto greater_than_8 = bind2nd(std::greater<int>(), 8);
    //fmt::print("{}\n", greater_than_8(5));

    //std::vector<double> degrees{ 0, 30, 45, 60 };
    //std::vector<double> radians(degrees.size());
    //std::transform(degrees.cbegin(), degrees.cend(), radians.begin(), bind2nd(std::multiplies<double>(), std::numbers::pi / 180));
    //fmt::print("{}\n", radians);

    //auto bound = std::bind(std::greater<double>(), 56, 42);
    //fmt::print("{}\n", bound());

    //using namespace std::placeholders;

    //auto is_greater_than_42 = std::bind(std::greater<double>(), _1, 42);
    //auto is_less_than_42 = std::bind(std::greater<double>(), 42, _1);
    //fmt::print("{}\n", is_greater_than_42(45));
    //fmt::print("{}\n", is_less_than_42(23));

    //std::vector<int> numbers{ 23, 4, 12, 45, 789 };
    //std::sort(numbers.begin(), numbers.end(), std::bind(std::greater<int>(), _2, _1));
    //fmt::print("{}\n",numbers);

    std::vector<person_t> people{ {"Mikhail", "Prokushenkov"}, {"John", "Doe"}, {"Paul", "McCartney"} };

    //std::for_each(
    //    people.cbegin(),
    //    people.cend(),
    //    std::bind(&person_t::print, _1, std::ref(std::cout), person_t::output_format_t::full_name));

    //std::for_each(
    //    people.cbegin(),
    //    people.cend(),
    //    std::bind(print_person, _1, std::ref(std::cout), person_t::output_format_t::name_only));

//    std::for_each(
//        people.cbegin(),
//        people.cend(),
//        [](const person_t& p) { print_person(p)(std::cout)(person_t::output_format_t::full_name); });
//
//
//
//    return 0;
//}