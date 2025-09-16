#ifndef __MATCHER_HPP__
#define __MATCHER_HPP__

#include <iostream>
#include <string>
#include <vector>

namespace algo
{
    enum MatcherType
    {
        KMP,
        BM,
        BRUTE_FORCE
    };

    class Matcher
    {
    public:
        Matcher(const std::string &pattern, const std::string &text, MatcherType type);
        Matcher(const std::string &pattern, const std::string &text, int start, int end, MatcherType type);
        virtual ~Matcher() = default;

        static Matcher *create_matcher(const std::string &pattern, const std::string &text, MatcherType type);
        static Matcher *create_matcher(const std::string &pattern, const std::string &text, int start, int end, MatcherType type);

        virtual int next_match() = 0;
        virtual void compile() = 0;

        inline void set_pattern(const std::string &pattern);
        inline void set_text(const std::string &text);
        inline std::string get_pattern() const;
        inline std::string get_text() const;
        inline void set_start_position(int start);
        inline void set_end_position(int end);
        inline void set_range(int start, int end);
        inline int get_start_position() const;
        inline int get_end_position() const;
        inline int get_matched_position();
        inline MatcherType get_type() const;

        inline void reset();
        inline void reset_all();

    protected:
        std::string pattern_;
        std::string text_;
        int pattern_length_;
        int text_length_;

        int matched_position_; // The position of the last match found in the text
        int current_pos_;     // The current position in the text
        bool compiled_; // Flag to check if the pattern is compiled

        int start_position_; // The starting position of the text to search
        int end_position_;   // The ending position of the text to search.
        MatcherType type_;
    };

    class KMPMatcher : public Matcher
    {
    public:
        KMPMatcher(const std::string &pattern, const std::string &text);
        KMPMatcher(const std::string &pattern, const std::string &text, int start, int end);

        int next_match() override;
        void compile() override;

    protected:
        void preprocess_pattern();
        std::vector<int> lps_; // Longest Prefix Suffix array (length)
        int current_q_ = 0;    // Current state in the pattern
    };

    class BMMatcher : public Matcher
    {
    public:
        BMMatcher(const std::string &pattern, const std::string &text);
        BMMatcher(const std::string &pattern, const std::string &text, int start, int end);

        int next_match() override;
        void compile() override;

    protected:
        void preprocess_bad_character();
        void preprocess_good_suffix();
        void compute_suffixes(const std::string &pat, std::vector<int> &suff);

        std::vector<int> bad_character_;
        std::vector<int> good_suffix_;
    };

    class BruteForceMatcher : public Matcher
    {
    public:
        BruteForceMatcher(const std::string &pattern, const std::string &text);
        BruteForceMatcher(const std::string &pattern, const std::string &text, int start, int end);

        int next_match() override;
        void compile() override;
    };
}

#endif // __MATCHER_HPP__