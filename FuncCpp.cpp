#include <fmt/core.h>
#include <fmt/ranges.h>

#include <fstream>
#include <string>
#include <vector>

using namespace std;

static int count_lines(const string& file)
{
    char c = 0;
    int line_count = 0;
    ifstream in(file);

    while (in.get(c))
    {
        if (c == '\n')
        {
            ++line_count;
        }
    }

    return line_count;
}

static vector<int> count_lines_in_files(const vector<string>& files)
{
    vector<int> results;

    for (const auto& file : files)
    {
        results.push_back(count_lines(file));
    }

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
