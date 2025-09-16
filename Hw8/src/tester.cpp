#include "matcher.hpp"
#include <iostream>
#include <string>
#include <vector>
#include <sstream>
#include <fstream>
#include <filesystem>
#include <random>
#include <algorithm>
#include <chrono>

using namespace algo;
namespace fs = std::filesystem;

const std::string alpha = "abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ";
const std::string digit = "0123456789";
const std::string special = "!@#$%^&*()_+-=[]{}|;':\",.<>?/`~";
const std::string alnum = alpha + digit;
const std::string all_ch = alpha + digit + special;

static std::string CSV_FILE = "result.csv";

std::vector<int> random_string_generator(const std::string &alphabet,
                                         std::string &text,
                                         std::size_t length,
                                         const std::string &pattern,
                                         const std::vector<int> &positions = {})
{
    std::random_device rd;
    std::mt19937 gen(rd());

    const std::size_t pat_len = pattern.length();
    std::vector<int> pos = positions;

    if (pos.empty())
    {
        std::uniform_int_distribution<> dis(0, static_cast<int>(length - pat_len));
        std::size_t num = std::max<std::size_t>(1, length / pat_len / 10);
        for (std::size_t i = 0; i < num; ++i)
            pos.push_back(dis(gen));
        std::sort(pos.begin(), pos.end());
        pos.erase(std::unique(pos.begin(), pos.end()), pos.end());
        // erase those that are too close to each other
        for (std::size_t i = 1; i < pos.size(); ++i)
            if (pos[i] < static_cast<int>(pat_len) + pos[i - 1])
                pos.erase(pos.begin() + i--);
    }

    std::uniform_int_distribution<> dis(0, static_cast<int>(alphabet.length() - 1));
    text.resize(length);
    for (std::size_t i = 0; i < length; ++i)
        text[i] = alphabet[dis(gen)];

    for (int p : pos)
        if (p + pat_len <= length)
            text.replace(p, pat_len, pattern);

    std::cout << "Random text generated (" << length << " chars, "
              << pos.size() << " pattern occurrences).\n";
    return pos;
}

void save_to_csv(const std::string &tag,
                 const std::string &text, const std::string &pattern,
                 std::pair<double, double> kmp_time,
                 std::pair<double, double> bm_time,
                 std::pair<double, double> bf_time)
{
    std::ofstream file(CSV_FILE, std::ios::app);
    if (!file.is_open())
    {
        std::cerr << "Failed to open CSV file!\n";
        return;
    }

    if (file.tellp() == 0)
        file << "tag,"
             << "text_length,pattern_length,"
             << "kmp_search_time(ms),kmp_whole_time(ms),"
             << "bm_search_time(ms),bm_whole_time(ms),"
             << "bf_search_time(ms),bf_whole_time(ms)\n";

    file << tag << ','
         << text.length() << ',' << pattern.length() << ','
         << kmp_time.first << ',' << kmp_time.second << ','
         << bm_time.first << ',' << bm_time.second << ','
         << bf_time.first << ',' << bf_time.second << '\n';
}

std::tuple<std::vector<int>, std::pair<double, double>>
run_algorithm_test(const std::string &text,
                   const std::string &pattern,
                   MatcherType type)
{
    std::vector<int> positions;
    try
    {
        std::unique_ptr<Matcher> matcher(Matcher::create_matcher(pattern, text, type));
        auto t0 = std::chrono::steady_clock::now();
        matcher->compile();
        auto t1 = std::chrono::steady_clock::now();

        int pos;
        while ((pos = matcher->next_match()) != -1)
            positions.push_back(pos);
        auto t2 = std::chrono::steady_clock::now();

        double search_ms = std::chrono::duration<double, std::milli>(t2 - t1).count();
        double total_ms = std::chrono::duration<double, std::milli>(t2 - t0).count();
        return {positions, {search_ms, total_ms}};
    }
    catch (const std::exception &e)
    {
        std::cerr << "Error in algo " << static_cast<int>(type) << ": "
                  << e.what() << '\n';
        return {positions, {-1, -1}};
    }
}

void correctness_test(const std::string &text,
                      const std::string &pattern,
                      const std::vector<int> &expected,
                      bool check_needed = true,
                      const std::string &tag = "")
{
    auto [k_pos, k_t] = run_algorithm_test(text, pattern, MatcherType::KMP);
    auto [b_pos, b_t] = run_algorithm_test(text, pattern, MatcherType::BM);
    auto [f_pos, f_t] = run_algorithm_test(text, pattern, MatcherType::BRUTE_FORCE);

    auto checker = [&](const std::vector<int> &res, const std::string &name)
    {
        std::vector<int> a = expected, b = res;
        std::sort(a.begin(), a.end());
        std::sort(b.begin(), b.end());
        if (a == b)
            std::cout << name << " : OK\n";
        else
        {
            std::cout << name << " : FAILED\n";
            if(b.empty())
            {
                std::cout << "Expected: ";
                for (int i : a)
                    std::cout << i << ' ';
                std::cout << '\n';
                return;
            }
            size_t i = 0, j = 0;
            while (i < a.size() && j < b.size())
            {
                if (a[i] == b[j])
                {
                    ++i;
                    ++j;
                }
                else if (a[i] != b[j])
                {
                    // Find Missing
                    while (a[i] > b[j])
                    {
                        std::cout << "\tMissing: " << a[i] << '\n';
                        ++j;
                    }
                    // Find Extra
                    while (a[i] < b[j])
                    {
                        std::cout << "\tExtra: " << b[j] << '\n';
                        ++i;
                    }
                }
            }
        }
    };

    std::cout << "\n=== " << (tag.empty() ? "Test" : tag) << " ===\n";
    std::cout << "KMP  : " << k_pos.size() << " matches, "
              << k_t.first << " / " << k_t.second << " ms\n";
    std::cout << "BM   : " << b_pos.size() << " matches, "
              << b_t.first << " / " << b_t.second << " ms\n";
    std::cout << "Brute: " << f_pos.size() << " matches, "
              << f_t.first << " / " << f_t.second << " ms\n";

    if (check_needed)
    {
        checker(k_pos, "KMP");
        checker(b_pos, "BM");
        checker(f_pos, "BF");
    }
    save_to_csv(tag.empty() ? "#" : tag, text, pattern, k_t, b_t, f_t);
}

void worst_case_tests()
{
    std::cout << ">> Worst-case tests\n";
    std::string text(10000000, 'a');
    std::vector<int> dummy;

    std::string p1(1000, 'a');
    p1.back() = 'b';
    correctness_test(text, p1, dummy, false, "worst1");

    std::string p2(1000, 'a');
    p2.front() = 'b';
    correctness_test(text, p2, dummy, false, "worst2");

    std::string p3(1000, 'a');
    correctness_test(text, p3, dummy, false, "worst3");
}

void print_usage()
{
    std::cout << "Usage:\n"
                 "  --random  --text-len N --pat-len M [--alphabet alpha|digit|special|alnum|all|custom:<str>]\n"
                 "  --worst\n"
                 "  --file <file> --pattern <pattern>\n"
                 "  [--csv <csvfile>]\n";
}

int main(int argc, char *argv[])
{
    if (argc == 1)
    {
        print_usage();
        return 0;
    }

    // CSV FILE
    for (int i = 1; i < argc; ++i)
        if (std::string_view(argv[i]) == "--csv" && i + 1 < argc)
            CSV_FILE = argv[++i];

    if (std::find_if(argv + 1, argv + argc,
                     [](const char *s)
                     { return std::string_view(s) == "-h" || std::string_view(s) == "--help"; }) != argv + argc)
    {
        print_usage();
        return 0;
    }

    // Random test
    if (std::find_if(argv + 1, argv + argc,
                     [](const char *s)
                     { return std::string_view(s) == "--random"; }) != argv + argc)
    {
        long long text_len = 0, pat_len = 0;
        std::string alphabet_choice = "all";
        for (int i = 1; i < argc; ++i)
        {
            std::string_view a = argv[i];
            if (a == "--text-len" && i + 1 < argc)
                text_len = std::stoll(argv[++i]);
            else if (a == "--pat-len" && i + 1 < argc)
                pat_len = std::stoll(argv[++i]);
            else if (a == "--alphabet" && i + 1 < argc)
                alphabet_choice = argv[++i];
        }
        if (!text_len || !pat_len)
        {
            print_usage();
            return 1;
        }

        std::string alphabet_set;
        if (alphabet_choice == "alpha")
            alphabet_set = alpha;
        else if (alphabet_choice == "digit")
            alphabet_set = digit;
        else if (alphabet_choice == "special")
            alphabet_set = special;
        else if (alphabet_choice == "alnum")
            alphabet_set = alnum;
        else if (alphabet_choice == "all")
            alphabet_set = all_ch;
        else if (alphabet_choice.rfind("custom:", 0) == 0)
            alphabet_set = alphabet_choice.substr(7);
        else
        {
            std::cerr << "Unknown alphabet.\n";
            return 1;
        }

        // Generate random text
        std::mt19937 gen(std::random_device{}());
        std::uniform_int_distribution<> dis(0, static_cast<int>(alphabet_set.size() - 1));
        std::string pattern(pat_len, 'a');
        for (auto &c : pattern)
            c = alphabet_set[dis(gen)];

        std::string text;
        auto pos = random_string_generator(alphabet_set, text, text_len, pattern);
        if(pattern.length() > 100)
            std::cout << "Pattern: " << pattern.substr(0, 100) << "...\n";
        else
            std::cout << "Pattern: " << pattern << '\n';
        if(text.length() > 100)
            std::cout << "Text: " << text.substr(0, 100) << "...\n";
        else
            std::cout << "Text: " << text << '\n';
        correctness_test(text, pattern, pos, true, "random");
        return 0;
    }

    // Worst-case test
    if (std::find_if(argv + 1, argv + argc,
                     [](const char *s)
                     { return std::string_view(s) == "--worst"; }) != argv + argc)
    {
        worst_case_tests();
        return 0;
    }

    // File test
    if (std::find_if(argv + 1, argv + argc,
                     [](const char *s)
                     { return std::string_view(s) == "--file"; }) != argv + argc)
    {
        std::string filename, pattern;
        for (int i = 1; i < argc; ++i)
        {
            std::string_view a = argv[i];
            if (a == "--file" && i + 1 < argc)
                filename = argv[++i];
            else if (a == "--pattern" && i + 1 < argc)
                pattern = argv[++i];
        }
        if (filename.empty() || pattern.empty())
        {
            print_usage();
            return 1;
        }
        std::ifstream fin(filename);
        if (!fin)
        {
            std::cerr << "Cannot open " << filename << '\n';
            return 1;
        }
        std::string text((std::istreambuf_iterator<char>(fin)),
                         std::istreambuf_iterator<char>());
        correctness_test(text, pattern, {}, false, filename);
        return 0;
    }

    print_usage();
    return 0;
}