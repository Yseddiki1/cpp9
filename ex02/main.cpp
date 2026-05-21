#include "PmergeMe.hpp"
#include <iostream>
#include <exception>

int main(int argc, char** argv)
{
    try
    {
        PmergeMe sorter(argc, argv);
        sorter.process();
        sorter.display();
    }
    catch (const std::exception& e)
    {
        std::cerr << "Error" << std::endl;
        return 1;
    }
    return 0;
}