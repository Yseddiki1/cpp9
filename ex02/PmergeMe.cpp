#include "PmergeMe.hpp"
#include <iostream>
#include <sstream>
#include <stdexcept>
#include <climits>
#include <iomanip>

// ************************************************************************** //
// Orthodox Canonical Form
// ************************************************************************** //

PmergeMe::PmergeMe() : _vecTime(0.0), _deqTime(0.0)
{
}

PmergeMe::PmergeMe(int argc, char** argv) : _vecTime(0.0), _deqTime(0.0)
{
    if (argc < 2)
        throw std::runtime_error("Error");

    for (int i = 1; i < argc; ++i)
    {
        std::string token(argv[i]);

        if (!isPositiveInteger(token))
            throw std::runtime_error("Error");

        int value = stringToInt(token);
        if (value <= 0)
            throw std::runtime_error("Error");

        _vecInput.push_back(value);
        _deqInput.push_back(value);
    }

    _vecSorted = _vecInput;
    _deqSorted = _deqInput;
}

PmergeMe::PmergeMe(const PmergeMe& other)
    : _vecInput(other._vecInput),
      _deqInput(other._deqInput),
      _vecSorted(other._vecSorted),
      _deqSorted(other._deqSorted),
      _vecTime(other._vecTime),
      _deqTime(other._deqTime)
{
}

PmergeMe& PmergeMe::operator=(const PmergeMe& other)
{
    if (this != &other)
    {
        _vecInput = other._vecInput;
        _deqInput = other._deqInput;
        _vecSorted = other._vecSorted;
        _deqSorted = other._deqSorted;
        _vecTime = other._vecTime;
        _deqTime = other._deqTime;
    }
    return *this;
}

PmergeMe::~PmergeMe()
{
}

// ************************************************************************** //
// Helpers
// ************************************************************************** //

bool PmergeMe::isPositiveInteger(const std::string& str)
{
    if (str.empty())
        return false;

    for (size_t i = 0; i < str.size(); ++i)
    {
        if (str[i] < '0' || str[i] > '9')
            return false;
    }

    std::istringstream iss(str);
    long value = 0;

    iss >> value;
    if (iss.fail() || !iss.eof())
        return false;
    if (value > INT_MAX)
        return false;

    return true;
}

int PmergeMe::stringToInt(const std::string& str)
{
    std::istringstream iss(str);
    int value = 0;
    iss >> value;
    return value;
}

std::vector<size_t> PmergeMe::buildJacobsthalOrder(size_t n)
{
    std::vector<size_t> order;

    if (n <= 1)
        return order;

    std::vector<size_t> jacob;
    jacob.push_back(1);
    jacob.push_back(3);

    while (jacob.back() < n)
    {
        size_t size = jacob.size();
        jacob.push_back(jacob[size - 1] + 2 * jacob[size - 2]);
    }

    size_t previous = 1;
    for (size_t i = 1; i < jacob.size(); ++i)
    {
        size_t current = jacob[i];
        if (current > n)
            current = n;

        for (size_t j = current; j > previous; --j)
            order.push_back(j - 1);

        previous = current;
        if (previous >= n)
            break;
    }

    return order;
}

bool PmergeMe::isSorted(const std::vector<int>& data)
{
    for (size_t i = 1; i < data.size(); ++i)
    {
        if (data[i - 1] > data[i])
            return false;
    }
    return true;
}

bool PmergeMe::isSorted(const std::deque<int>& data)
{
    for (size_t i = 1; i < data.size(); ++i)
    {
        if (data[i - 1] > data[i])
            return false;
    }
    return true;
}

size_t PmergeMe::lowerBoundVector(const std::vector<int>& data, size_t end, int value)
{
    size_t left = 0;
    size_t right = end;

    while (left < right)
    {
        size_t mid = left + (right - left) / 2;
        if (data[mid] < value)
            left = mid + 1;
        else
            right = mid;
    }
    return left;
}

size_t PmergeMe::lowerBoundDeque(const std::deque<int>& data, size_t end, int value)
{
    size_t left = 0;
    size_t right = end;

    while (left < right)
    {
        size_t mid = left + (right - left) / 2;
        if (data[mid] < value)
            left = mid + 1;
        else
            right = mid;
    }
    return left;
}

size_t PmergeMe::findVectorBound(const std::vector<NodeVec>& chain, size_t pairIndex)
{
    for (size_t i = 0; i < chain.size(); ++i)
    {
        if (chain[i].isBig && chain[i].pairIndex == pairIndex)
            return i;
    }
    return chain.size();
}

size_t PmergeMe::findDequeBound(const std::deque<NodeDeq>& chain, size_t pairIndex)
{
    for (size_t i = 0; i < chain.size(); ++i)
    {
        if (chain[i].isBig && chain[i].pairIndex == pairIndex)
            return i;
    }
    return chain.size();
}

// ************************************************************************** //
// Ford-Johnson for vector
// ************************************************************************** //

void PmergeMe::fordJohnsonVector(std::vector<int>& data)
{
    if (data.size() <= 1)
        return;

    std::vector<PairVec> pairs;
    std::vector<int> bigs;
    bool hasStraggler = false;
    int straggler = 0;

    for (size_t i = 0; i + 1 < data.size(); i += 2)
    {
        PairVec p;

        if (data[i] <= data[i + 1])
        {
            p.small = data[i];
            p.big = data[i + 1];
        }
        else
        {
            p.small = data[i + 1];
            p.big = data[i];
        }

        pairs.push_back(p);
        bigs.push_back(p.big);
    }

    if (data.size() % 2 != 0)
    {
        hasStraggler = true;
        straggler = data[data.size() - 1];
    }

    fordJohnsonVector(bigs);

    std::vector<PairVec> sortedPairs;
    std::vector<int> used(pairs.size(), 0);

    for (size_t i = 0; i < bigs.size(); ++i)
    {
        for (size_t j = 0; j < pairs.size(); ++j)
        {
            if (!used[j] && pairs[j].big == bigs[i])
            {
                sortedPairs.push_back(pairs[j]);
                used[j] = 1;
                break;
            }
        }
    }

    std::vector<NodeVec> chain;

    if (!sortedPairs.empty())
    {
        NodeVec firstSmall;
        firstSmall.value = sortedPairs[0].small;
        firstSmall.pairIndex = 0;
        firstSmall.isBig = false;
        chain.push_back(firstSmall);

        NodeVec firstBig;
        firstBig.value = sortedPairs[0].big;
        firstBig.pairIndex = 0;
        firstBig.isBig = true;
        chain.push_back(firstBig);

        for (size_t i = 1; i < sortedPairs.size(); ++i)
        {
            NodeVec node;
            node.value = sortedPairs[i].big;
            node.pairIndex = i;
            node.isBig = true;
            chain.push_back(node);
        }

        std::vector<size_t> order = buildJacobsthalOrder(sortedPairs.size());

        for (size_t k = 0; k < order.size(); ++k)
        {
            size_t idx = order[k];
            if (idx == 0)
                continue;

            size_t bound = findVectorBound(chain, idx);

            std::vector<int> values;
            for (size_t i = 0; i < chain.size(); ++i)
                values.push_back(chain[i].value);

            size_t pos = lowerBoundVector(values, bound, sortedPairs[idx].small);

            NodeVec node;
            node.value = sortedPairs[idx].small;
            node.pairIndex = idx;
            node.isBig = false;
            chain.insert(chain.begin() + pos, node);
        }
    }

    std::vector<int> result;
    for (size_t i = 0; i < chain.size(); ++i)
        result.push_back(chain[i].value);

    if (hasStraggler)
    {
        size_t pos = lowerBoundVector(result, result.size(), straggler);
        result.insert(result.begin() + pos, straggler);
    }

    data = result;
}

// ************************************************************************** //
// Ford-Johnson for deque
// ************************************************************************** //

void PmergeMe::fordJohnsonDeque(std::deque<int>& data)
{
    if (data.size() <= 1)
        return;

    std::deque<PairDeq> pairs;
    std::deque<int> bigs;
    bool hasStraggler = false;
    int straggler = 0;

    for (size_t i = 0; i + 1 < data.size(); i += 2)
    {
        PairDeq p;

        if (data[i] <= data[i + 1])
        {
            p.small = data[i];
            p.big = data[i + 1];
        }
        else
        {
            p.small = data[i + 1];
            p.big = data[i];
        }

        pairs.push_back(p);
        bigs.push_back(p.big);
    }

    if (data.size() % 2 != 0)
    {
        hasStraggler = true;
        straggler = data[data.size() - 1];
    }

    fordJohnsonDeque(bigs);

    std::deque<PairDeq> sortedPairs;
    std::deque<int> used(pairs.size(), 0);

    for (size_t i = 0; i < bigs.size(); ++i)
    {
        for (size_t j = 0; j < pairs.size(); ++j)
        {
            if (!used[j] && pairs[j].big == bigs[i])
            {
                sortedPairs.push_back(pairs[j]);
                used[j] = 1;
                break;
            }
        }
    }

    std::deque<NodeDeq> chain;

    if (!sortedPairs.empty())
    {
        NodeDeq firstSmall;
        firstSmall.value = sortedPairs[0].small;
        firstSmall.pairIndex = 0;
        firstSmall.isBig = false;
        chain.push_back(firstSmall);

        NodeDeq firstBig;
        firstBig.value = sortedPairs[0].big;
        firstBig.pairIndex = 0;
        firstBig.isBig = true;
        chain.push_back(firstBig);

        for (size_t i = 1; i < sortedPairs.size(); ++i)
        {
            NodeDeq node;
            node.value = sortedPairs[i].big;
            node.pairIndex = i;
            node.isBig = true;
            chain.push_back(node);
        }

        std::vector<size_t> order = buildJacobsthalOrder(sortedPairs.size());

        for (size_t k = 0; k < order.size(); ++k)
        {
            size_t idx = order[k];
            if (idx == 0)
                continue;

            size_t bound = findDequeBound(chain, idx);

            std::deque<int> values;
            for (size_t i = 0; i < chain.size(); ++i)
                values.push_back(chain[i].value);

            size_t pos = lowerBoundDeque(values, bound, sortedPairs[idx].small);

            NodeDeq node;
            node.value = sortedPairs[idx].small;
            node.pairIndex = idx;
            node.isBig = false;
            chain.insert(chain.begin() + pos, node);
        }
    }

    std::deque<int> result;
    for (size_t i = 0; i < chain.size(); ++i)
        result.push_back(chain[i].value);

    if (hasStraggler)
    {
        size_t pos = lowerBoundDeque(result, result.size(), straggler);
        result.insert(result.begin() + pos, straggler);
    }

    data = result;
}

// ************************************************************************** //
// Public methods
// ************************************************************************** //

void PmergeMe::process()
{
    clock_t startVec = clock();
    std::vector<int> vecCopy = _vecInput;
    fordJohnsonVector(vecCopy);
    clock_t endVec = clock();

    _vecSorted = vecCopy;
    _vecTime = static_cast<double>(endVec - startVec) * 1000000.0 / CLOCKS_PER_SEC;

    clock_t startDeq = clock();
    std::deque<int> deqCopy = _deqInput;
    fordJohnsonDeque(deqCopy);
    clock_t endDeq = clock();

    _deqSorted = deqCopy;
    _deqTime = static_cast<double>(endDeq - startDeq) * 1000000.0 / CLOCKS_PER_SEC;

    if (!isSorted(_vecSorted) || !isSorted(_deqSorted))
        throw std::runtime_error("Error");

    if (_vecSorted.size() != _deqSorted.size())
        throw std::runtime_error("Error");

    for (size_t i = 0; i < _vecSorted.size(); ++i)
    {
        if (_vecSorted[i] != _deqSorted[i])
            throw std::runtime_error("Error");
    }
}

void PmergeMe::display() const
{
    std::cout << "Before: ";
    for (size_t i = 0; i < _vecInput.size(); ++i)
    {
        std::cout << _vecInput[i];
        if (i + 1 < _vecInput.size())
            std::cout << " ";
    }
    std::cout << std::endl;

    std::cout << "After:  ";
    for (size_t i = 0; i < _vecSorted.size(); ++i)
    {
        std::cout << _vecSorted[i];
        if (i + 1 < _vecSorted.size())
            std::cout << " ";
    }
    std::cout << std::endl;

    std::cout << std::fixed << std::setprecision(2);

    std::cout << "Time to process a range of " << _vecInput.size()
              << " elements with std::vector : "
              << _vecTime << " us" << std::endl;

    std::cout << "Time to process a range of " << _deqInput.size()
              << " elements with std::deque : "
              << _deqTime << " us" << std::endl;
}