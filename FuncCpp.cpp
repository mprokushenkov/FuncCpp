#include <fmt/core.h>
#include <fmt/ranges.h>

#include <algorithm>
#include <fstream>
#include <iterator>
#include <numeric>
#include <ranges>
#include <string>
#include <vector>
#include <functional>
#include <cctype>

using namespace std;

static ifstream open_file(const string& file_name)
{
    return ifstream(file_name);
}

static int f(int previous_count, char c)
{
    return (c != '\n') ? previous_count : previous_count + 1;
}

static int count_lines(ifstream file)
{
    return accumulate(istreambuf_iterator<char>(file), istreambuf_iterator<char>(), 0, f);
    //return static_cast<int>(count(istreambuf_iterator<char>(file), istreambuf_iterator<char>(), '\n'));
}

static vector<int> count_lines_in_files(const vector<string>& files)
{
    auto view = files | views::transform(open_file) | views::transform(count_lines);
    return vector<int>(view.begin(), view.end());
}

static double average_score(const vector<int>& scores)
{
    return accumulate(scores.cbegin(), scores.cend(), 0, plus<int>())
        / static_cast<double>(scores.size());
}

static string trim_left(string s)
{
    auto not_is_space = [](char c) { return isspace(c) == 0; };
    s.erase(s.begin(), find_if(s.begin(), s.end(), not_is_space));
    return s;
}

static string trim_right(string s)
{
    auto not_is_space = [](char c) { return isspace(c) == 0; };
    s.erase(find_if(s.rbegin(), s.rend(), not_is_space).base(), s.end());
    return s;
}

static string trim(string s)
{
    return trim_left(trim_right(move(s)));
}

struct person_t
{
    string name;
    bool is_male;
    int age;
};

static bool is_female(const person_t& person)
{
    return !person.is_male;
}

static bool is_not_female(const person_t& person)
{
    return person.is_male;
}

static string name(const person_t& person)
{
    return person.name;
}

template <typename FilterFunction>
vector<string> names_for_native(const vector<person_t>& people, FilterFunction filter)
{
    vector<string> result;

    for (const person_t& person : people)
    {
        if (filter(person))
        {
            result.push_back(person.name);
        }
    }

    return result;
}

//template <typename FilterFunction>
//vector<string> names_for_recursive(const vector<person_t>& people, FilterFunction filter)
//{
//    if (people.empty())
//    {
//        return {};
//    }
//
//    const auto head = people.front();
//    const auto processed_tail = names_for_recursive(tail(people), filter);
//
//    if (filter(head))
//    {
//        return prepend(name(head), processed_tail);
//    }
//
//    return processed_tail;
//}

template <typename FilterFunction, typename Iterator>
static vector<string> names_for_helper(
    Iterator people_begin,
    Iterator people_end,
    FilterFunction filter,
    vector<string> previously_collected)
{
    if (people_begin == people_end)
    {
        return previously_collected;
    }

    const auto head = *people_begin;

    if (filter(head))
    {
        previously_collected.push_back(name(head));
    }

    return names_for_helper(people_begin + 1, people_end, filter, move(previously_collected));
}

template <typename FilterFunction, typename Iterator>
static vector<string> names_for(
    Iterator people_begin,
    Iterator people_end,
    FilterFunction filter)
{
    return names_for_helper(people_begin, people_end, filter, {});
}

template <typename Object, typename Function>
decltype(auto) call_on_object(Object&& object, Function function)
{
    return function(forward<Object>(object));
}

int ask() { return 42; }

typedef decltype(ask)* function_ptr;

class convertible_to_function_ptr
{
public:
    operator function_ptr()
    {
        return ask;
    }

};

//int main()
//{
//    auto ask_ptr = &ask;
//    fmt::println("{}", ask_ptr());
//
//    auto ask_ref = ask;
//    fmt::println("{}", ask_ref());
//
//    convertible_to_function_ptr ask_wrapper;
//    fmt::println("{}", ask_wrapper());
//
//    return 0;
//}

//static bool older_than_42(const person_t& person)
//{
//    return person.age > 42;
//}

class older_than
{
public:
    older_than(int limit) : _limit(limit)
    {
    }

    template<typename T>
    bool operator()(T&& object)
    {
        return forward<T>(object).age > _limit;
    }

private:
    int _limit;
};

class error_test_t
{
public:
    error_test_t(bool error = true) : _error(error)
    {
    }

    template<typename T>
    bool operator()(T&& value) const
    {
        return forward<T>(value).error();
    }

    error_test_t operator==(bool flag) const
    {
        return error_test_t(flag ? _error : !_error);
    }

    error_test_t operator!() const
    {
        return error_test_t(!_error);
    }

private:
    bool _error;
};

error_test_t error(true);
error_test_t no_error(false);

int main()
{
    return 0;
}

//int main()
//{
//    auto print = [&](const vector<string> strings) {
//        for (const auto& s : strings)
//        {
//            fmt::println("{}", s);
//        }
//    };
//
//    vector<person_t> people
//    {
//        {"Peter", true, 50},
//        {"Jane", false, 22},
//        {"Tom", true, 33},
//        {"Rose", false, 56},
//        {"Martha", false, 16},
//        {"David", true, 43}
//    };
//
//    older_than older_than_42(42);
//    older_than older_than_44(44);
//
//    //vector<string> names = names_for(people.begin(), people.end(), older_than_42);
//    //print(names);
//
//    vector<string> names = names_for(people.begin(), people.end(), older_than_44);
//    print(names);
//
//    return 0;
//}

//int main()
//{
//    auto printP = [&](const vector<person_t> people) {
//        for (const auto& p : people)
//        {
//            fmt::println("{}", p.name);
//        }
//    };
//
//    auto printS = [&](const vector<string> strings) {
//        for (const auto& s : strings)
//        {
//            fmt::println("{}", s);
//        }
//    };
//
//    vector<person_t> people
//    {
//        {"Peter", true}, {"Jane", false}, {"Tom", true}, {"Rose", false}, {"Martha", false}, {"David", true}
//    };
//
//    vector<person_t> females;
//
//    copy_if(people.cbegin(), people.cend(), back_inserter(females), is_female);
//
//    people.erase(remove_if(people.begin(), people.end(), is_not_female), people.end());
//
//    vector<string> names(females.size());
//    transform(females.cbegin(), females.cend(), names.begin(), name);
//
//    printP(females);
//    fmt::println("");
//    printP(people);
//    fmt::println("");
//    printS(names);
//
//
//    return 0;
//}

//int main()
//{
//    fmt::print("{}", trim("                            Hello!!!                 "));
//    return 0;
//}

//int main()
//{
//    vector<int> scores{ 1, 2, 3, 4, 5, 6, 7, 8, 9, 10 };
//    double average = average_score(scores);
//    fmt::print("Average is: {}", average);
//    return 0;
//}

//int main()
//{
//    vector<string> files
//    {
//        "c:\\Users\\mprok\\AppData\\Local\\nvim-data\\lsp.log",
//        "c:\\Users\\mprok\\AppData\\Local\\nvim-data\\luasnip.log",
//        "c:\\Users\\mprok\\AppData\\Local\\nvim-data\\mason.log"
//    };
//
//    auto lines_count = count_lines_in_files(files);
//    fmt::print("{}\n", lines_count);
//}
