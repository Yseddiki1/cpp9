#ifndef PMERGEME_HPP
#define PMERGEME_HPP

#include <vector>
#include <deque>
#include <string>
#include <ctime>

class PmergeMe
{
private:
    struct PairVec
    {
        int small;
        int big;
    };

    struct PairDeq
    {
        int small;
        int big;
    };

    struct NodeVec
    {
        int value;
        size_t pairIndex;
        bool isBig;
    };

    struct NodeDeq
    {
        int value;
        size_t pairIndex;
        bool isBig;
    };

    std::vector<int> _vecInput;
    std::deque<int>  _deqInput;
    std::vector<int> _vecSorted;
    std::deque<int>  _deqSorted;
    double _vecTime;
    double _deqTime;

    static bool isPositiveInteger(const std::string& str);
    static int  stringToInt(const std::string& str);

    static std::vector<size_t> buildJacobsthalOrder(size_t n);

    static bool isSorted(const std::vector<int>& data);
    static bool isSorted(const std::deque<int>& data);

    static size_t lowerBoundVector(const std::vector<int>& data, size_t end, int value);
    static size_t lowerBoundDeque(const std::deque<int>& data, size_t end, int value);

    static size_t findVectorBound(const std::vector<NodeVec>& chain, size_t pairIndex);
    static size_t findDequeBound(const std::deque<NodeDeq>& chain, size_t pairIndex);

    static void fordJohnsonVector(std::vector<int>& data);
    static void fordJohnsonDeque(std::deque<int>& data);

public:
    PmergeMe();
    PmergeMe(int argc, char** argv);
    PmergeMe(const PmergeMe& other);
    PmergeMe& operator=(const PmergeMe& other);
    ~PmergeMe();

    void process();
    void display() const;
};

#endif