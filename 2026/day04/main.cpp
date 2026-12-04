#include <iostream>
#include <cassert>
#include <chrono>

#include <sstream>
#include <string>
#include <iterator>

#include "FileHandler.hpp"
#include "StringParser.hpp"

void getOptions(std::string slice, std::vector<std::string> & options)
{
    if (slice.find('?') == std::string::npos)
    {
        // std::cout << slice << std::endl;
        options.push_back(slice);
        return;
    }
    
    std::vector<char> instructions = {'r', 'o', 'y', 'g', 'b', 'v'};
    int index = slice.find_first_of('?');
    for (const char & instruction : instructions)
    {
        slice[index] = instruction;
        getOptions(slice, options);
    }
}  

int getMinInstructionLength(const std::string & line)
{
    for (int length = 1; length <= line.size(); length++)
    {
        std::string slice = line.substr(0, length);
        std::vector<std::string> options;
        getOptions(slice, options);
        for (const std::string & option : options)
        {
            std::string compare;
            for (int times = line.size() / length; times >= 0; times--)
            {
                compare += option;
            }
            
            bool isMatch = true;
            for (int i = 0; i < line.length(); i++)
            {
                if (line[i] == '?')
                {
                    continue;
                }
                if (line[i] != compare[i])
                {
                    isMatch = false;
                    break;
                }
            }
            if (isMatch)
            {
                return length;
            }
        }
    }
    return -1;
}

int part1(const std::vector<std::string> & input)
{
    int result = 0;
    for (const std::string & line : input)
    {
        result += getMinInstructionLength(line);
    }
    return result;
}



int part2(const std::vector<std::string> & input) 
{
    std::string barcode;
    for (const std::string & line : input)
    {
        barcode += line;
    }

    for (int length = 1; length <= barcode.size(); length++)
    {
        std::string slice = barcode.substr(0, length);
        bool isMatch = true;
        for (int i = 0; i < barcode.length(); i++)
        {
            if (barcode[i] != slice[i % slice.length()])
            {
                if (barcode[i] == '?')
                {
                    continue;
                }
                else if (slice[i % slice.length()] == '?')
                {
                    slice[i % slice.length()] = barcode[i];
                }
                else
                {
                    isMatch = false;
                    break;
                }
            }
            else
            {
                continue;
            }
        }
        if (isMatch)
        {
            return length;
        }
    }

    return -1;
}

int main(void) 
{
    FileHandler testFileHandler("input-files/2026/day04_testinput1.txt");
    std::vector<std::string> testinput = StringParser::toVector(testFileHandler.getBuffer(), "\n");
    assert(part1(testinput) == 16);

    FileHandler fileHandler("input-files/2026/day04.txt");
    std::vector<std::string> input = StringParser::toVector(fileHandler.getBuffer(), "\n");

    auto t_begin = std::chrono::high_resolution_clock::now();
    std::cout << "Day 4, puzzle 1: " << std::flush << part1(input) << std::endl;
    auto t_end = std::chrono::high_resolution_clock::now();
    std::cout << "Completed in: " << std::chrono::duration<double, std::milli>(t_end - t_begin).count() << " ms" << std::endl;


    FileHandler testFileHandler2("input-files/2026/day04_testinput2.txt");
    std::vector<std::string> testinput2 = StringParser::toVector(testFileHandler2.getBuffer(), "\n");
    assert(part2(testinput2) == 16);

    t_begin = std::chrono::high_resolution_clock::now();
    std::cout << "Day 4, puzzle 2: " << std::flush << part2(input) << std::endl;
    t_end = std::chrono::high_resolution_clock::now();
    std::cout << "Completed in: " << std::chrono::duration<double, std::milli>(t_end - t_begin).count() << " ms" << std::endl;
}