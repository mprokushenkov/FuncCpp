#include "fmt/core.h"
#include <cassert>
#include <vector>
#include <algorithm>
#include <iostream>
#include <random>

using namespace std;


static double max(const vector<int>& numbers)
{
    assert(!numbers.empty());
    double result = *max_element(numbers.begin(), numbers.end());
    cerr << fmt::format("Maximum is: {}", result);
    return result;
}

static void print_max_element()
{
    random_device rnd;
    mt19937 generator{ rnd()};
    uniform_int_distribution<int> distibution{ 1, 52 };
    auto gen = [&]() { return distibution(generator); };
    vector<int> vec(10);
    std::generate(vec.begin(), vec.end(), gen);
    max(vec);
}

enum class direction_t
{
    Left,
    Right,
    Up,
    Down
};

struct position_t
{
    int x = 0;
    int y = 0;

    position_t(const position_t& original, direction_t dir) :
        x { dir == direction_t::Left ? original.x - 1 : dir == direction_t::Right ? original.x + 1 : original.x},
        y { dir == direction_t::Down ? original.y - 1 : dir == direction_t::Up ? original.y + 1 : original.y}
    {
    }
};

class person_t
{
public:
    person_t(string name, string surname) : _name{ name }, _surname{ surname }
    {
    }

    string get_name() const
    {
        return _name;
    }

    string get_surname() const
    {
        return _surname;
    }

    string to_string() const
    {
        return fmt::format("{0} {1}", get_name(), get_surname());
    }

    person_t with_name(const string& name) const &
    {
        cerr << "in copy for name\n";
        person_t result{ *this };
        result._name = name;
        return result;
    }

    person_t with_name(const string& name) &&
    {
        cerr << "in move for name\n";
        person_t result{ move(*this) };
        result._name = name;
        return result;
    }

    person_t with_surname(const string& surname) const &
    {
        cerr << "in copy for surname\n";
        person_t result{ *this };
        result._surname = surname;
        return result;
    }

    person_t with_surname(const string&& surname) &&
    {
        cerr << "in move for surname\n";
        person_t result{ move(*this) };
        result._surname = surname;
        return result;
    }

private:
    string _name;
    string _surname;
};

static ostream& operator <<(ostream& out, const person_t& person)
{
    out << person.to_string();
    return out;
}

//int main()
//{
//    //print_max_element();
//    //const string name{ "John Smith" };
//    //string name_copy = name;
//    //string& name_ref = name;
//    //const string& name_constref = name;
//    //string* name_ptr = &name;
//    //const string* name_ptr = &name;
//
//    person_t p1{ "John", "Doe" };
//    cout << p1 << endl;
//    person_t p2 = move(p1).with_name("Don").with_surname("Johnson");
//    cout << p2;
//
//
//
//    return 0;
//}