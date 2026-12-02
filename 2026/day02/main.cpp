#include <iostream>
#include <cassert>
#include <chrono>

#include <sstream>
#include <string>
#include <iterator>

#include "FileHandler.hpp"
#include "StringParser.hpp"

int getDistance(const int & currentLocation, const char & nextInstruction)
{
    std::string waypoints = "roygbv";
    int newLocation = waypoints.find(nextInstruction);
    if (newLocation < currentLocation)
    {
        return (waypoints.size() - currentLocation) + newLocation;
    }
    else if (newLocation == currentLocation)
    {
        return waypoints.size();
    }
    return newLocation - currentLocation;
}

int part1(const std::string & input) 
{
    int result = 0;
    std::string waypoints = "roygbv";
    int location = 0;
    for (const char & c : input)
    {
        int newLocation = waypoints.find(c);
        if (newLocation < location)
        {
            result += (waypoints.size() - location) + newLocation;
        }
        else if (newLocation == location)
        {
            result += waypoints.size();
        }
        else
        {
            result += newLocation - location;
        }
        location = newLocation;
    }
    return result;
}

int part2(const std::string & input) 
{
    int result = 0;
    std::string waypoints = "roygbv";
    int location = 0;
    
    // furthest in order is r -> v -> b -> g -> y -> o
    std::string order = "rvbgyo";
    for (const char & c : order)
    {
        if (input.find(c) == std::string::npos)
        {
            continue;
        }
        
        int newLocation = waypoints.find(c);
        if (newLocation < location)
        {
            result += (waypoints.size() - location) + newLocation;
        }
        else if (newLocation == location)
        {
            result += waypoints.size();
        }
        else
        {
            result += newLocation - location;
        }
        location = newLocation;

        result += (std::count(input.begin(), input.end(), c) - 1)* waypoints.length();
    }
    
    return result;
}

int main(void) 
{
    FileHandler testFileHandler("input-files/2026/day02_testinput1.txt");
    std::vector<std::string> testinput = StringParser::toVector(testFileHandler.getBuffer(), "\n");
    assert(part1(testinput[0]) == 16);
    assert(part1(testinput[1]) == 11);
    assert(part1(testinput[2]) == 30);
    assert(part1(testinput[3]) == 35);

    FileHandler fileHandler("input-files/2026/day02.txt");
    std::vector<std::string> input = StringParser::toVector(fileHandler.getBuffer(), "\n");

    auto t_begin = std::chrono::high_resolution_clock::now();
    std::cout << "Day 2, puzzle 1: " << std::flush << part1(input[0]) << std::endl;
    auto t_end = std::chrono::high_resolution_clock::now();
    std::cout << "Completed in: " << std::chrono::duration<double, std::milli>(t_end - t_begin).count() << " ms" << std::endl;

    FileHandler testFileHandler2("input-files/2026/day02_testinput2.txt");
    std::vector<std::string> testinput2 = StringParser::toVector(testFileHandler2.getBuffer(), "\n");
    assert(part2(testinput2[0]) == 32);
    assert(part2(testinput2[1]) == 33);
    assert(part2(testinput2[2]) == 55);
    assert(part2(testinput2[3]) == 103);

    t_begin = std::chrono::high_resolution_clock::now();
    std::cout << "Day 2, puzzle 2: " << std::flush << part2(input[0]) << std::endl;
    t_end = std::chrono::high_resolution_clock::now();
    std::cout << "Completed in: " << std::chrono::duration<double, std::milli>(t_end - t_begin).count() << " ms" << std::endl;
}