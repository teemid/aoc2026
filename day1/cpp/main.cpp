#include <fstream>
#include <iostream>
#include <string>
#include <unordered_map>
#include <vector>
#include <algorithm>

using Pair = std::pair<int, int>;

void print(const std::unordered_map<int, int> &map)
{
    std::cout << "{" << std::endl;
    for (const Pair &p : map)
    {
        std::cout << p.first << "=" << p.second << std::endl;
    }
    std::cout << "}" << std::endl;
}

#if 0
#define DEBUG_PRINT(x) print(x)
#else
#define DEBUG_PRINT(x)
#endif

int main(int argc, char *argv[])
{
    if (argc < 2)
    {
        std::cout << "Error: Missing argument" << std::endl;
        return 1;
    }

    std::string filename = argv[1];
    std::ifstream file(filename);

    if (!file.is_open())
    {
        std::cerr << "Error: Failed to open file." << std::endl;
        return 1;
    }

    std::unordered_map<int, int> ids;

    std::string line;
    while (std::getline(file, line))
    {
        int i = std::stoi(line);
        auto it = ids.find(i);
        if (it == ids.end())
        {
            ids.insert({i, 0}); 
        }

        ids[i] += 1;

        DEBUG_PRINT(ids);
    }

    std::vector<Pair> list;
    std::transform(ids.begin(), ids.end(), std::back_inserter(list), [](const Pair &item)
    {
        return item;
    });

    std::sort(list.begin(), list.end(), [](const Pair &a, const Pair &b)
    {
        return a.second < b.second;
    });

    int prod = 1;
    for (int i = 0; i < 3; i++)
    {
        const std::pair<int, int> &p = list[i];
        std::cout << p.first << " " << p.second << std::endl;

        prod *= p.first;
    }

    std::cout << "The solution is: " << prod << std::endl;

    return 0;
}
