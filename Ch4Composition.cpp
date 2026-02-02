#include "fmt/core.h"
#include <algorithm>
#include <fstream>
#include <iostream>
#include <sstream>
#include <unordered_map>

using namespace std;

static stringstream get_file_content(const string& file_path)
{
    ifstream file(file_path);
    stringstream ss;
    ss << file.rdbuf();
    return ss;
}

static vector<string> tokenize_file_content(stringstream&& file_content)
{
    vector<string> result;
    string word;

    auto tolower = [](string& s)
    {
        for (char& c : s)
        {
            c = ::tolower(c);
        }
    };

    while (file_content >> word)
    {
        tolower(word);
        result.push_back((word));
    }

    return result;
}

template<typename C, typename T = typename C::value_type>
static unordered_map<T, unsigned int> count_occurences(const C& collection)
{
    unordered_map<T, unsigned int> map;

    for (const auto& item : collection)
    {
        map[item]++;
    }

    return map;
}

template<typename T1, typename T2, typename C>
static vector<pair<T1, T2>> reverse_pairs(const C& collection)
{
    vector<pair<T1, T2>> result;

    transform(
        collection.begin(),
        collection.end(),
        back_inserter(result),
        [](const auto& pair) { return  make_pair(pair.second, pair.first); });

    return result;
}

template<typename T1, typename T2, typename C>
static vector<pair<T1, T2>> sort_by_frequency(C&& collection)
{
    sort(collection.begin(), collection.end(), [](const auto& p1, const auto& p2) { return p1.first > p2.first; });
    return collection;
}

template<typename C>
static void print_pairs(const C& collection)
{
    for (const auto& pair : collection)
    {
        fmt::println("({0}, {1})", pair.first, pair.second);
    }
}

static void print_common_words(const string& file_path)
{


    print_pairs(
        sort_by_frequency<unsigned int, string>(
            reverse_pairs<unsigned int, string>(
                count_occurences(
                    tokenize_file_content(
                        get_file_content(file_path)
                    )
                )
            )
        )
    );
}

//int main()
//{
//    const string file_path = R"(D:\Projects\Programming\Tests\FuncCpp\LoremImpsum.txt)";
//    print_common_words(file_path);
//    return 0;
//}