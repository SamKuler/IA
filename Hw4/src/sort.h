#pragma once

#include <iterator>
#include <functional>
#include <concepts>
#include <random>
namespace algo
{
    template <typename Iterator, typename Compare>
    concept sortable = std::random_access_iterator<Iterator> &&
                       std::predicate<Compare,
                                      typename std::iterator_traits<Iterator>::value_type,
                                      typename std::iterator_traits<Iterator>::value_type>;

    static inline thread_local std::mt19937 gen(std::random_device{}());

    template <typename RandomAccessIterator>
        requires std::random_access_iterator<RandomAccessIterator>
    RandomAccessIterator randomPivot(RandomAccessIterator first, RandomAccessIterator last)
    {
        std::uniform_int_distribution<> dis(0, std::distance(first, last) - 1);
        return std::next(first, dis(gen));
    }

    template <typename RandomAccessIterator, typename Compare = std::less<>>
        requires sortable<RandomAccessIterator, Compare>
    void quickSort(RandomAccessIterator begin, RandomAccessIterator end, Compare comp = Compare())
    {
        if (std::distance(begin, end) <= 1)
            return;

        RandomAccessIterator pivotIterator = randomPivot(begin, end);
        std::iter_swap(pivotIterator, end - 1);
        auto pivot = *(end - 1);

        RandomAccessIterator partitionPos = begin;

        for (RandomAccessIterator it = begin; it != end - 1; ++it)
        {
            if (comp(*it, pivot))
            {
                std::iter_swap(it, partitionPos);
                ++partitionPos;
            }
        }

        std::iter_swap(partitionPos, end - 1);

        quickSort(begin, partitionPos, comp);
        quickSort(partitionPos + 1, end, comp);
    }

    template <typename RandomAccessIterator, typename Compare = std::less<>,
              typename Buffer = std::vector<typename std::iterator_traits<RandomAccessIterator>::value_type>>
        requires std::random_access_iterator<RandomAccessIterator>
    static void inplaceMerge(RandomAccessIterator first, RandomAccessIterator mid, RandomAccessIterator last,
                             Compare comp = Compare(), Buffer &buffer = Buffer())
    {
        using ValueType = typename std::iterator_traits<RandomAccessIterator>::value_type;
        if (buffer.size() < std::distance(first, last))
        {
            buffer.resize(std::distance(first, last));
        }
        RandomAccessIterator left = first;
        RandomAccessIterator right = mid;

        auto bufferIt = buffer.begin();
        while (left != mid && right != last)
        {
            if (comp(*left, *right))
            {
                *bufferIt = std::move(*left);
                ++left;
            }
            else
            {
                *bufferIt = std::move(*right);
                ++right;
            }
            ++bufferIt;
        }
        bufferIt = std::move(left, mid, bufferIt);
        bufferIt = std::move(right, last, bufferIt);

        std::move(buffer.begin(), bufferIt, first);
    }

    template <typename RandomAccessIterator, typename Compare = std::less<>>
        requires sortable<RandomAccessIterator, Compare>
    void mergeSort(RandomAccessIterator begin, RandomAccessIterator end, Compare comp = Compare())
    {
        using ValueType = typename std::iterator_traits<RandomAccessIterator>::value_type;
        auto size = std::distance(begin, end);
        if (size <= 1)
            return;

        static thread_local std::vector<ValueType> buffer(size);

        RandomAccessIterator mid = begin + size / 2;

        mergeSort(begin, mid, comp);
        mergeSort(mid, end, comp);
        inplaceMerge(begin, mid, end, comp, buffer);
    }

    template <typename RandomAccessIterator, typename Compare = std::less<>>
        requires sortable<RandomAccessIterator, Compare>
    void insertionSort(RandomAccessIterator begin, RandomAccessIterator end, Compare comp = Compare())
    {
        for (RandomAccessIterator it = begin + 1; it != end; ++it)
        {
            RandomAccessIterator jt = it;
            while (jt != begin && comp(*jt, *(jt - 1)))
            {
                std::iter_swap(jt, jt - 1);
                --jt;
            }
        }
    }

    template <typename RandomAccessIterator, typename Compare = std::less<>>
        requires sortable<RandomAccessIterator, Compare>
    void radixSort(RandomAccessIterator begin, RandomAccessIterator end, Compare comp = Compare())
    {
        using ValueType = typename std::iterator_traits<RandomAccessIterator>::value_type;
        static_assert(std::is_integral_v<ValueType>, "Radix sort only works with integers");
        std::vector<ValueType> temp(std::distance(begin, end));
        ValueType max = [&] -> ValueType
        {
            ValueType max = *begin;
            for (RandomAccessIterator it = begin; it != end; ++it)
            {
                if (*it > max)
                {
                    max = *it;
                }
            }
            return max;
        }();
        constexpr int base = 10;
        for (ValueType radix = 1; max / radix > 0; radix *= base)
        {
            std::vector<size_t> count(base, 0);
            for (auto it = begin; it != end; ++it)
            {
                size_t digit = (*it / radix) % base;
                ++count[digit];
            }
            for (size_t i = 1; i < base; ++i)
            {
                count[i] += count[i - 1];
            }
            for (auto it = end; it != begin;)
            {
                --it;
                size_t digit = (*it / radix) % base;
                temp[--count[digit]] = std::move(*it);
            }
            std::move(temp.begin(), temp.end(), begin);
        }
    }

    template <typename RandomAccessIterator, typename Compare = std::less<>>
        requires sortable<RandomAccessIterator, Compare>
    void shellSort(RandomAccessIterator begin, RandomAccessIterator end, Compare comp = Compare())
    {
        auto size = std::distance(begin, end);
        for (int gap = size / 2; gap > 0; gap /= 2)
        {
            for (RandomAccessIterator it = begin + gap; it != end; ++it)
            {
                RandomAccessIterator jt = it;
                auto temp = std::move(*jt);
                while (jt >= begin + gap && comp(temp, *(jt - gap)))
                {
                    *jt = std::move(*(jt - gap));
                    jt -= gap;
                }
                *jt = std::move(temp);
            }
        }
    }

    static constexpr int calculateMinRun(int size)
    {
        if (size < 0)
            throw std::invalid_argument("Size must be positive");
        int r = 0;
        while (size >= 64)
        {
            r |= size & 1;
            size >>= 1;
        }
        return size + r;
    }

    template <typename RandomAccessIterator>
        requires std::random_access_iterator<RandomAccessIterator>
    void reverse(RandomAccessIterator begin, RandomAccessIterator end)
    {
        RandomAccessIterator left = begin;
        RandomAccessIterator right = end - 1;
        while (left < right)
        {
            std::iter_swap(left, right);
            ++left;
            --right;
        }
    }

    template <typename RandomAccessIterator, typename Compare = std::less<>>
        requires sortable<RandomAccessIterator, Compare>
    void timSort(RandomAccessIterator begin, RandomAccessIterator end, Compare comp = Compare())
    {
        auto size = std::distance(begin, end);
        if (size < 1)
        {
            return;
        }
        int minRun = calculateMinRun(size);
        std::vector<std::pair<RandomAccessIterator, RandomAccessIterator>> runs; // store the runs, stack like
        for (RandomAccessIterator runStart = begin; runStart < end;)
        {
            RandomAccessIterator runEnd = runStart + 1;
            if (comp(*(runEnd - 1), *runEnd)) // ascending
            {
                while (runEnd < end && comp(*(runEnd - 1), *runEnd))
                {
                    ++runEnd;
                }
            }
            else // descending
            {
                while (runEnd < end && comp(*runEnd, *(runEnd - 1)))
                {
                    ++runEnd;
                }
                reverse(runStart, runEnd);
            }
            if (std::distance(runStart, runEnd) < minRun)
            {
                runEnd = std::min(runStart + minRun, end);
                insertionSort(runStart, runEnd, comp);
            }
            runs.emplace_back(std::make_pair(runStart, runEnd));
            runStart = runEnd;
        }
        static thread_local std::vector<typename std::iterator_traits<RandomAccessIterator>::value_type> buffer(size);
        while (runs.size() > 1)
        {
            std::vector<std::pair<RandomAccessIterator, RandomAccessIterator>> newRuns;
            for (size_t i = 0; i < runs.size(); i += 2)
            {
                if (i + 1 < runs.size())
                {
                    auto [first, mid] = runs[i];
                    auto [_, last] = runs[i + 1];
                    inplaceMerge(first, mid, last, comp, buffer);
                    newRuns.emplace_back(first, last);
                }
                else
                {
                    newRuns.push_back(runs[i]);
                }
            }
            runs = std::move(newRuns);
        }
    }

} // namespace algo