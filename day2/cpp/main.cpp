#include <iostream>
#include <fstream>
#include <string>
#include <filesystem>
#include <unordered_map>
#include <cstring>

using Move = std::pair<char, char>;
using MoveDistanceMap = std::unordered_map<Move, int>;

const char *waypoint_pattern = "roygbv";

int walk(std::string_view program);
int rearrange(std::string_view program);

int main(int argc, char *argv[])
{
    if (argc < 2)
    {
        std::cout << "Error: Missing argument" << std::endl;
        return 0;
    }

    std::string filename(argv[1]);
    std::ifstream file(filename);
    if (!file.is_open())
    {
        std::cout << "Error: Failed to read file" << std::endl;
        return 1;
    }

    std::size_t size = std::filesystem::file_size(filename);
    std::string input(size, ' ');

    file.read(&input[0], size);

    int total_distance = rearrange(input);

    std::cout << "The robot traveled a total distance of " << total_distance << std::endl;

    return 0;
}

int distance(char current_position, char destination)
{
    if (current_position == destination)
    {
        return 6;
    }
    
    const char *p0 = strchr(waypoint_pattern, current_position); 
    const char *p1 = strchr(waypoint_pattern, destination);

    int diff = (int)(p1 - p0);

    return (diff > 0) ? diff : (6 + diff);
}

int walk(std::string_view program)
{
    int total_distance = 0;

    char current_position = 'r';
    for (const char destination : program)
    {
        switch (destination)
        {
            case 'r':
            case 'o':
            case 'y':
            case 'g':
            case 'b':
            case 'v':
            {
                int dist = distance(current_position, destination);

                total_distance += dist;

                current_position = destination;
            } break;
        }
    }

    return total_distance;
}

char destination_at_distance(char position, int distance)
{
    static const char *waypoints = "roygbvroygbv";

    const char *p = strchr(waypoints, position);

    return *(p + distance);
}

void print(const std::unordered_map<char, int> &map)
{
    std::cout << "{" << std::endl;
    for (const auto &it : map)
    {
        std::cout << "\t" << it.first << ": " << it.second << std::endl;
    }
    std::cout << "{" << std::endl;
}

int rearrange(std::string_view program)
{
    std::unordered_map<char, int> destination_count;

    for (const char destination : program)
    {
        switch (destination)
        {

            case 'r':
            case 'o':
            case 'y':
            case 'g':
            case 'b':
            case 'v':
            {
                if (destination_count.find(destination) != destination_count.end())
                {
                    destination_count.insert({ destination, 0 }); 
                }

                destination_count[destination] += 1;
            }
        }
    }

    int total_distance = 0;

    char current_position = 'r';
    while (!destination_count.empty())
    {
        for (int distance = 6; distance > 0; distance--)
        {
            char destination = destination_at_distance(current_position, distance);
            auto it = destination_count.find(destination);
            if (it != destination_count.end())
            {
                destination_count[destination] -= 1;
                if (destination_count[destination] == 0)
                {
                    destination_count.erase(destination);
                }

                current_position = destination;
                total_distance += distance;
                break;
            }
        }
    }

    return total_distance;
}
