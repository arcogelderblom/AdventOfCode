#include <iostream>
#include <cassert>
#include <chrono>

#include <sstream>
#include <string>
#include <iterator>

#include "FileHandler.hpp"
#include "StringParser.hpp"

#include <map>
#include <set>

long long part1(const std::vector<int> & input) 
{
    long long result = 1;

    std::map<int, int> amounts;
    for (const int & i : input)
    {
        amounts[i]++;
    }
    
    int mostCommonAppears = 0;
    for (const std::pair<int, int> amount : amounts)
    {
        if (amount.second > mostCommonAppears)
        {
            mostCommonAppears = amount.second;
        }
    }

    std::vector<int> mostCommon;
    for (int times = mostCommonAppears; mostCommon.size() < 3; times--)
    {
        for (const std::pair<int, int> amount : amounts)
        {
            if (amount.second == times)
            {
                mostCommon.push_back(amount.first);
            }
        }
    }

    for (const int & i : mostCommon)
    {
        result *= i;
    }

    return result;
}

int part2(const std::vector<int> & input) 
{
    long long result = 1;

    std::map<int, int> amounts;
    for (const int & i : input)
    {
        amounts[i]++;
    }
    
    std::vector<int> leastCommon;
    for (int times = 1; leastCommon.size() < 3; times++)
    {
        for (const std::pair<int, int> amount : amounts)
        {
            if (amount.second == times)
            {
                leastCommon.push_back(amount.first);
            }
        }
    }

    for (const int & i : leastCommon)
    {
        result *= i;
    }

    return result;
}

int main(void) 
{
    FileHandler testFileHandler("input-files/2026/day01_testinput1.txt");
    std::vector<int> testinput = StringParser::toIntVector(testFileHandler.getBuffer(), "\n");
    assert(part1(testinput) == 186276);

    FileHandler fileHandler("input-files/2026/day01.txt");
    std::vector<int> input = StringParser::toIntVector(fileHandler.getBuffer(), "\n");

    auto t_begin = std::chrono::high_resolution_clock::now();
    std::cout << "Day 1, puzzle 1: " << std::flush << part1(input) << std::endl;
    auto t_end = std::chrono::high_resolution_clock::now();
    std::cout << "Completed in: " << std::chrono::duration<double, std::milli>(t_end - t_begin).count() << " ms" << std::endl;

    assert(part2(testinput) == 193050);

    t_begin = std::chrono::high_resolution_clock::now();
    std::cout << "Day 1, puzzle 2: " << std::flush << part2(input) << std::endl;
    t_end = std::chrono::high_resolution_clock::now();
    std::cout << "Completed in: " << std::chrono::duration<double, std::milli>(t_end - t_begin).count() << " ms" << std::endl;
}