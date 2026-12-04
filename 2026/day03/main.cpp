#include <iostream>
#include <cassert>
#include <chrono>

#include <sstream>
#include <string>
#include <iterator>

#include "FileHandler.hpp"
#include "StringParser.hpp"

int part1(const std::vector<std::string> & input) 
{
    int result = 0;

    for (int x = 0; x < input[0].size(); x++)
    {
        for (int y = 0; y < input.size(); y++)
        {
            if (input[y][x] == '#')
            {
                int offset = 1;
                while (y + offset < input.size() && x + offset < input[0].size())
                {
                    if (input[y + offset][x + offset] == '#' &&
                        input[y + offset][x] == '#' &&
                        input[y][x + offset] == '#')
                    {
                        result++;
                    }
                    offset++;
                }
            }
        }
    }
    
    return result;
}

int part2(const std::vector<std::string> & input) 
{
    int result = 0;

    for (int x = 0; x < input[0].size(); x++)
    {
        for (int y = 0; y < input.size(); y++)
        {
            if (input[y][x] == '#')
            {
                for (int offset = 1; offset < std::max({input[0].size() - x, input.size() - y}); offset++)
                {
                    for (int secondSlice = 0; secondSlice < offset; secondSlice++)
                    {
                        int firstSlice = offset - secondSlice;
                        // check bounds
                        if (y + secondSlice >= 0 && y + secondSlice < input.size() &&
                            y + secondSlice + firstSlice >= 0 && y + secondSlice + firstSlice < input.size() &&
                            y + firstSlice >= 0 && y + firstSlice < input.size() &&
                            x + firstSlice >= 0 && x + firstSlice < input[0].size() &&
                            x + firstSlice - secondSlice >= 0 && x + firstSlice - secondSlice < input[0].size() &&
                            x - secondSlice >= 0 && x - secondSlice < input[0].size())
                        {
                            if (input[y + secondSlice][x + firstSlice] == '#' &&
                            input[y + secondSlice + firstSlice][x + firstSlice - secondSlice] == '#' &&
                            input[y + firstSlice][x - secondSlice] == '#')
                            {
                                result++;
                            }
                        }
                    } 
                }
            }
        }
    }
    
    return result;
}

int main(void) 
{
    FileHandler testFileHandler("input-files/2026/day03_testinput1.txt");
    std::vector<std::string> testinput = StringParser::toVector(testFileHandler.getBuffer(), "\n\n");
    assert(part1(StringParser::toVector(testinput[0], "\n")) == 5);
    assert(part1(StringParser::toVector(testinput[1], "\n")) == 30);

    FileHandler fileHandler("input-files/2026/day03.txt");
    std::vector<std::string> input = StringParser::toVector(fileHandler.getBuffer(), "\n");

    auto t_begin = std::chrono::high_resolution_clock::now();
    std::cout << "Day 3, puzzle 1: " << std::flush << part1(input) << std::endl;
    auto t_end = std::chrono::high_resolution_clock::now();
    std::cout << "Completed in: " << std::chrono::duration<double, std::milli>(t_end - t_begin).count() << " ms" << std::endl;

    FileHandler testFileHandler2("input-files/2026/day03_testinput2.txt");
    std::vector<std::string> testinput2 = StringParser::toVector(testFileHandler2.getBuffer(), "\n\n");

    assert(part2(StringParser::toVector(testinput2[0], "\n")) == 1);
    assert(part2(StringParser::toVector(testinput2[1], "\n")) == 1);
    assert(part2(StringParser::toVector(testinput2[2], "\n")) == 1);
    assert(part2(StringParser::toVector(testinput2[3], "\n")) == 1);
    assert(part2(StringParser::toVector(testinput2[4], "\n")) == 6);
    assert(part2(StringParser::toVector(testinput2[5], "\n")) == 6);
    assert(part2(StringParser::toVector(testinput2[6], "\n")) == 5);
    assert(part2(StringParser::toVector(testinput2[7], "\n")) == 196 );

    t_begin = std::chrono::high_resolution_clock::now();
    std::cout << "Day 3, puzzle 2: " << std::flush << part2(input) << std::endl;
    t_end = std::chrono::high_resolution_clock::now();
    std::cout << "Completed in: " << std::chrono::duration<double, std::milli>(t_end - t_begin).count() << " ms" << std::endl;
}