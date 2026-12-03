#include <iostream>
#include <fstream>
#include <vector>


using Map = std::vector<std::vector<char>>;

void print(const Map &map);
int find_squares(const Map &map);
int search_for_squares(const Map &map, int x, int y, int rows, int cols);

int main(int argc, char *argv[])
{
    if (argc < 2)
    {
        std::cout << "Error: Missing argument" << std::endl;
        return 1;
    }

    std::string filename(argv[1]);
    std::ifstream file(filename);
    if (!file.is_open())
    {
        std::cout << "Error: Failed to read file" << std::endl;
        return 1;
    }

    Map map;
    std::string line;
    while (std::getline(file, line))
    {
        std::vector<char> l;
        for (const char c : line)
        {
            l.push_back(c); 
        }

        map.push_back(l);
    }

    print(map);

    int total_square_count = find_squares(map);

    return 0;
}

void print(const Map &map)
{
    for (const std::vector<char> &line : map)
    {
        for (const char c : line)
        {
            std::cout << c;
        }

        std::cout << std::endl;
    }
}

int find_squares(const Map &map)
{
    int rows = map.size();
    int cols = map[0].size();

    int total_square_count = 0;
    for (int y = 0; y < rows; y++)
    {
        const std::vector<char> &line = map[y];
        for (int x = 0; x < cols; x++)
        {
            const char &c = line[x];
            if (c == '#')
            {
                total_square_count += search_for_squares(map, x, y, rows, cols);
            }
        }
    }

    return total_square_count;
}

int search_for_squares(const Map &map, int x, int y, int rows, int cols)
{
    int max_x = (cols - x);
    int max_y = (rows - y);

    int square_count = 0;
    for (int d = 1; (d < max_x) && (d < max_y); d++)
    {
        char upper_left = map[y][x];
        char upper_right = map[y][x + d];
        char lower_left = map[y + d][x];
        char lower_right = map[y + d][x + d];

        if (upper_left == '#' && upper_right == '#' && lower_left == '#' && lower_right == '#')
        {
            square_count += 1;
        }
    }

    return square_count;
}
