#include <fmt/core.h>
#include <fmt/ranges.h>

#include <algorithm>
#include <fstream>
#include <iterator>
#include <string>
#include <vector>

using namespace std;

static int count_lines(const string& file)
{
    ifstream in(file);
    const int result = static_cast<int>(count(istreambuf_iterator<char>(in), istreambuf_iterator<char>(), '\n'));
    return result;
}

static vector<int> count_lines_in_files(const vector<string>& files)
{
    vector<int> results(files.size());
    transform(files.cbegin(), files.cend(), results.begin(), count_lines);
    return results;
}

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
