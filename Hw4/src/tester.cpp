#include "sort.h"
#include "ProgressBar.h"
#include <iostream>
#include <fstream>
#include <string>
#include <algorithm>
#include <random>
#include <vector>
#include <concepts>
#include <unordered_set>
#include <cassert>
#include <stdexcept>
#include <functional>
#include <numeric>
#include <chrono>
#include <thread>
#include <mutex>
#include <utility>
using namespace std;

void printUsage()
{
    cout << "Usage: tester [options]" << endl;
    cout << "Options:" << endl;
    cout << "  -h, --help                       : Print this message" << endl;
    cout << "  -t, --times TIMES                : Number of times to test each sort function" << endl;
    cout << "  -c, --check                      : Enable checking if the array is sorted after sorting" << endl;
    cout << "  -d, --distinct                   : Generate distinct random array" << endl;
    cout << "  -o, --output FILENAME            : Output file name" << endl;
    cout << "  -n NUM1 NUM2 ...                 : Test for array sizes NUM1, NUM2, ..." << endl;
    cout << "  --enable-all                     : Test all available sort functions" << endl;
    cout << "  --disable-all                    : Test no sort functions" << endl;
    cout << "  --enable-sort SORT1 SORT2 ...    : Enable sort functions SORT1, SORT2, ..." << endl;
    cout << "  --disable-sort SORT1 SORT2 ...   : Disable sort functions SORT1, SORT2, ..." << endl;
    cout << "  --sorts                          : Print all available sort function names" << endl;
}

template <typename T>
vector<T> generateRandomArray(size_t n, T lowerBound, T upperBound, bool isDistinct = true)
{
    assert(lowerBound <= upperBound);
    if (static_cast<size_t>(upperBound - lowerBound + 1) < n)
    {
        throw invalid_argument("Range is smaller than the number of elements");
    }
    vector<T> v(n);
    ProgressBar progressBar(n, 50);
    size_t num_threads = thread::hardware_concurrency();
    size_t chunk_size = n / num_threads;
    if (chunk_size == 0)
    {
        num_threads = 1;
        chunk_size = n;
    }
    cout << "Using " << num_threads << " threads to generate random array with chunk size " << chunk_size << endl;
    vector<thread> threads(num_threads);
    vector<unordered_set<T>> sets(num_threads);
    if (isDistinct)
        cout << "Generating distinct random array..." << endl;
    else
        cout << "Generating random array..." << endl;
    progressBar.update(0);
    for (size_t id = 0; id < num_threads; ++id)
    {
        size_t start = id * chunk_size;
        size_t end = id == num_threads - 1 ? n : (id + 1) * chunk_size;
        threads[id] = thread([start, end, &v, &sets,
                              lowerBound, upperBound,
                              &progressBar, isDistinct, chunk_size, num_threads,
                              id]()
                             {
            random_device rd;   
            mt19937 gen(rd());
            uniform_int_distribution<T> dis(lowerBound, upperBound); 
            auto &s = sets[id];  
            for (size_t i = start; i < end; ++i)
            {
                T val;
                if (isDistinct)
                {
                    while (true)
                    {
                        val = dis(gen);
                        if (s.find(val) == s.end())
                        {
                            s.insert(val);
                            break;
                        }
                    }
                }
                else
                {
                    val = dis(gen);
                }
                v[i] = val;
                if((i+1) % (10000) == 0)
                    progressBar.increment(10000);
            } });
    }
    for (auto &t : threads)
    {
        t.join();
    }
    progressBar.complete();
    if (isDistinct)
    {
        cout << "Merging sets..." << endl;
        progressBar.reset();
        progressBar.update(0);
        unordered_set<T> globalSet;
        for (auto s = sets.begin(); s != sets.end(); ++s)
        {
            globalSet.insert(s->begin(), s->end());
            if (s != sets.end() - 1)
                progressBar.increment(s->size());
        }
        random_device rd;
        mt19937 gen(rd());
        uniform_int_distribution<T> dis(lowerBound, upperBound);
        progressBar.update(globalSet.size());
        int count = 0;
        while (globalSet.size() < n)
        {
            T val = dis(gen);
            globalSet.insert(val);
            ++count;
            if (count % 10000 == 0)
            {
                progressBar.increment(count);
                count = 0;
            }
        }
        progressBar.complete();

        cout << "Copying to vector..." << endl;
        progressBar.reset();
        progressBar.update(0);
        copy(make_move_iterator(globalSet.begin()), make_move_iterator(globalSet.end()), v.begin());
        progressBar.complete();
    }
    return std::move(v);
}

template <typename T, typename SortFunction>
void testSortFunction(const vector<T> &arr, SortFunction sortFunction, const string &sort_name,
                      bool enable_check = false, int times = 1, ostream &result_output = cout)
{
    static bool first_call = true;
    if (first_call)
    {
        result_output << "Sort Name,Array Size,";
        for (int i = 0; i < times; ++i)
        {
            result_output << "Time " << i + 1 << ",";
        }
        result_output << "Average Time" << endl;
        first_call = false;
    }
    double total_time = 0;
    result_output << sort_name << "," << arr.size() << ",";
    for (int i = 0; i < times; ++i)
    {
        auto v = arr;
        if (is_sorted(v.begin(), v.end()))
            throw runtime_error("Array is already sorted");
        auto begin = chrono::high_resolution_clock::now();
        sortFunction(v.begin(), v.end());
        auto end = chrono::high_resolution_clock::now();
        double duration = chrono::duration_cast<chrono::microseconds>(end - begin).count();
        if (enable_check && !is_sorted(v.begin(), v.end()))
        {
            throw runtime_error("Sort function failed");
        }
        result_output << duration << ",";
        total_time += duration;
    }
    result_output << total_time / times << endl;
}

int main(int argc, char *argv[])
{
    // Configurations
    vector<unsigned long long> test_seq_default = {
        10, 100,
        1000, 2000, 4000, 8000,
        10000, 20000, 40000, 80000,
        100000, 200000, 400000, 800000,
        1000000, 2000000, 4000000, 8000000,
        10000000, 20000000, 40000000, 80000000,
        // 100000000, 200000000, 400000000, 800000000,
        // 1000000000, 2000000000, 4000000000, 8000000000
    };
    vector<unsigned long long> test_seq = test_seq_default;
    int test_times = 3;
    bool enable_check = false;
    bool distinct = false;
    ofstream fout;
    string output_filename = "sort_test_result.csv";
    typedef unsigned int ValueType;
    typedef vector<ValueType> ArrayType;
    typedef function<void(ArrayType::iterator, ArrayType::iterator)> SortFunction;
    typedef pair<string, SortFunction> SortFunctionPair;

    vector<SortFunctionPair> sort_functions_default = {
        make_pair("TimSort", [](auto begin, auto end)
                  { algo::timSort(begin, end); }),
        make_pair("RadixSort", [](auto begin, auto end)
                  { algo::radixSort(begin, end); }),
        make_pair("MergeSort", [](auto begin, auto end)
                  { algo::mergeSort(begin, end); }),
        make_pair("InsertionSort", [](auto begin, auto end)
                  { algo::insertionSort(begin, end); }),
        make_pair("QuickSort", [](auto begin, auto end)
                  { algo::quickSort(begin, end); }),
        make_pair("ShellSort", [](auto begin, auto end)
                  { algo::shellSort(begin, end); })};

    vector<SortFunctionPair> sort_functions = sort_functions_default;
    // Parse arguments
    vector<string> args(argv + 1, argv + argc);
    for (size_t i = 0; i < args.size(); ++i)
    {
        if (args[i] == "-h" || args[i] == "--help")
        {
            printUsage();
            return 0;
        }
        else if (args[i] == "-t" || args[i] == "--times")
        {
            if (i + 1 >= args.size())
            {
                cerr << "Error: Missing argument for -t/--times" << endl;
                return 1;
            }
            test_times = stoi(args[++i]);
        }
        else if (args[i] == "-c" || args[i] == "--check")
        {
            enable_check = true;
        }
        else if (args[i] == "-d" || args[i] == "--distinct")
        {
            distinct = true;
        }
        else if (args[i] == "-o" || args[i] == "--output")
        {
            if (i + 1 >= args.size())
            {
                cerr << "Error: Missing argument for -o/--output" << endl;
                return 1;
            }
            output_filename = args[++i];
        }
        else if (args[i] == "-n")
        {
            if (i + 1 >= args.size())
            {
                cerr << "Error: Missing argument for -n" << endl;
                return 1;
            }
            test_seq.clear();
            while (i + 1 < args.size() && args[i + 1][0] != '-')
            {
                test_seq.push_back(stoull(args[++i]));
            }
        }
        else if (args[i] == "--enable-all")
        {
            sort_functions = sort_functions_default;
        }
        else if (args[i] == "--disable-all")
        {
            sort_functions.clear();
        }
        else if (args[i] == "--enable-sort")
        {
            if (i + 1 >= args.size())
            {
                cerr << "Error: Missing argument for --enable-sort" << endl;
                return 1;
            }
            sort_functions.clear();
            while (i + 1 < args.size() && args[i + 1][0] != '-')
            {
                string sort_name = args[++i];
                auto identify = [sort_name](const SortFunctionPair &p)
                { return p.first == sort_name; };
                auto it = find_if(sort_functions_default.begin(), sort_functions_default.end(), identify);
                if (it == sort_functions_default.end())
                {
                    cerr << "Error: Unknown sort function " << sort_name << endl;
                    return 1;
                }
                it = find_if(sort_functions.begin(), sort_functions.end(), identify);
                if (it == sort_functions.end())
                {
                    sort_functions.push_back(*it);
                }
            }
        }
        else if (args[i] == "--disable-sort")
        {
            if (i + 1 >= args.size())
            {
                cerr << "Error: Missing argument for --disable-sort" << endl;
                return 1;
            }
            while (i + 1 < args.size() && args[i + 1][0] != '-')
            {
                string sort_name = args[++i];
                auto identify = [sort_name](const SortFunctionPair &p)
                { return p.first == sort_name; };
                auto it = find_if(sort_functions.begin(), sort_functions.end(), identify);
                if (it != sort_functions.end())
                {
                    sort_functions.erase(it);
                }
            }
        }
        else if (args[i] == "--sorts")
        {
            for (const auto &[sort_name, _] : sort_functions_default)
            {
                cout << sort_name << endl;
            }
            return 0;
        }
        else
        {
            cerr << "Error: Unknown argument " << args[i] << endl;
            return 1;
        }
    }
    fout = ofstream(output_filename);
    if (!fout)
    {
        cerr << "Error: Cannot open file " << output_filename << endl;
        return 1;
    }
    // Test
    for (auto n : test_seq)
    {
        cout << "--------------------------------" << endl;
        cout << "Testing for n = " << n << endl;
        cout << "Generating random array..." << endl;
        auto v = generateRandomArray<ValueType>(n, 0, std::numeric_limits<ValueType>::max(), distinct);
        cout << "Random array generated" << endl;
        // for (auto d : v)
        // {
        //     cout << d << " ";
        // }
        cout << "Testing sort functions..." << endl;
        for (auto &[sort_name, sortFunction] : sort_functions)
        {
            if (sort_name == "InsertionSort" && n > 1000000)
                continue;
            cout << "Testing " << sort_name << "..." << endl;
            testSortFunction(v, sortFunction, sort_name, enable_check, test_times, fout);
            cout << sort_name << " tested" << endl;
        }
        cout << "Sort functions tested" << endl;
        cout << "--------------------------------" << endl;
    }
    return 0;
}