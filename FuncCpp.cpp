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

//int main()
//{
//    vector<int> scores{ 1, 2, 3, 4, 5, 6, 7, 8, 9, 10 };
//    double average = average_score(scores);
//    fmt::print("Average is: {}", average);
//    return 0;
//}

int main()
{
    vector<string> files
    {
        "c:\\Users\\mprok\\AppData\\Local\\nvim-data\\lsp.log",
        "c:\\Users\\mprok\\AppData\\Local\\nvim-data\\luasnip.log",
        "c:\\Users\\mprok\\AppData\\Local\\nvim-data\\mason.log"
    };

    auto lines_count = count_lines_in_files(files);
    fmt::print("{}\n", lines_count);
}
