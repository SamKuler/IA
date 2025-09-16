#include "matcher.hpp"

namespace algo
{
    // -------------------------------------------------
    // Matcher
    // -------------------------------------------------
    Matcher::Matcher(const std::string &pattern, const std::string &text, MatcherType type)
        : pattern_(pattern), text_(text), matched_position_(-1), current_pos_(0), compiled_(false),
          start_position_(0), end_position_(text.length()), type_(type)
    {
        pattern_length_ = pattern_.length();
        text_length_ = text_.length();
        if (pattern_length_ == 0)
            throw std::invalid_argument("Pattern cannot be empty");
        if (text_length_ == 0)
            throw std::invalid_argument("Text cannot be empty");
        if (pattern_length_ > text_length_)
            throw std::invalid_argument("Pattern length cannot be greater than text length");
    }
    Matcher::Matcher(const std::string &pattern, const std::string &text,
                     int start, int end, MatcherType type)
        : pattern_(pattern), text_(text), matched_position_(-1), current_pos_(0), compiled_(false),
          start_position_(start), end_position_(end), type_(type)
    {
        pattern_length_ = pattern_.length();
        text_length_ = text_.length();
        if (pattern_length_ == 0)
            throw std::invalid_argument("Pattern cannot be empty");
        if (text_length_ == 0)
            throw std::invalid_argument("Text cannot be empty");
        if (start < 0 || end > text_length_ || start >= end)
            throw std::invalid_argument("Invalid start or end position");
        if (pattern_length_ > text_length_)
            throw std::invalid_argument("Pattern length cannot be greater than text length");
    }
    Matcher *Matcher::create_matcher(const std::string &pattern, const std::string &text, MatcherType type)
    {
        switch (type)
        {
        case MatcherType::KMP:
            return new KMPMatcher(pattern, text);
        case MatcherType::BM:
            return new BMMatcher(pattern, text);
        case MatcherType::BRUTE_FORCE:
            return new BruteForceMatcher(pattern, text);
        default:
            return nullptr;
        }
    }
    Matcher *Matcher::create_matcher(const std::string &pattern, const std::string &text, int start, int end, MatcherType type)
    {
        switch (type)
        {
        case MatcherType::KMP:
            return new KMPMatcher(pattern, text, start, end);
        case MatcherType::BM:
            return new BMMatcher(pattern, text, start, end);
        case MatcherType::BRUTE_FORCE:
            return new BruteForceMatcher(pattern, text, start, end);
        default:
            return nullptr;
        }
    }
    void Matcher::set_pattern(const std::string &pattern)
    {
        pattern_ = pattern;
        pattern_length_ = pattern_.length();
        if (pattern_length_ == 0)
            throw std::invalid_argument("Pattern cannot be empty");
        reset();
        compiled_ = false; // Reset compiled flag when pattern changes
    }

    void Matcher::set_text(const std::string &text)
    {
        text_ = text;
        text_length_ = text_.length();
        if (text_length_ == 0)
            throw std::invalid_argument("Text cannot be empty");
        reset_all();
    }
    std::string Matcher::get_pattern() const
    {
        return pattern_;
    }
    std::string Matcher::get_text() const
    {
        return text_;
    }
    MatcherType Matcher::get_type() const
    {
        return type_;
    }
    int Matcher::get_matched_position()
    {
        return matched_position_;
    }
    void Matcher::set_start_position(int start)
    {
        if (start < 0 || start >= text_length_)
            throw std::invalid_argument("Invalid start position");
        start_position_ = start;
    }
    void Matcher::set_end_position(int end)
    {
        if (end < 0 || end > text_length_)
            throw std::invalid_argument("Invalid end position");
        end_position_ = end;
    }
    void Matcher::set_range(int start, int end)
    {
        if (start >= end)
            throw std::invalid_argument("Invalid range");
        set_start_position(start);
        set_end_position(end);
    }
    int Matcher::get_start_position() const
    {
        return start_position_;
    }
    int Matcher::get_end_position() const
    {
        return end_position_;
    }
    void Matcher::reset()
    {
        matched_position_ = -1;
        current_pos_ = start_position_;
    }
    void Matcher::reset_all()
    {
        matched_position_ = -1;
        start_position_ = 0;
        end_position_ = text_length_;
        current_pos_ = start_position_;
    }
    // -------------------------------------------------
    // KMPMatcher
    // -------------------------------------------------
    KMPMatcher::KMPMatcher(const std::string &pattern, const std::string &text)
        : Matcher(pattern, text, MatcherType::KMP), lps_(pattern_length_, 0) {}
    KMPMatcher::KMPMatcher(const std::string &pattern, const std::string &text,
                           int start, int end)
        : Matcher(pattern, text, start, end, MatcherType::KMP), lps_(pattern_length_, 0) {}
    void KMPMatcher::compile()
    {
        preprocess_pattern();
        compiled_ = true;
    }
    void KMPMatcher::preprocess_pattern()
    {
        // Compute the next array for KMP algorithm
        int k = 0;
        lps_[0] = 0; // The first character has no proper prefix
        for (int j = 1; j < pattern_length_; ++j)
        {
            while (k > 0 && pattern_[k] != pattern_[j])
            {
                k = lps_[k - 1];
            }
            if (pattern_[k] == pattern_[j])
            {
                ++k;
            }
            lps_[j] = k;
        }
    }
    int KMPMatcher::next_match()
    {
        if (!compiled_)
        {
            compile();
        }
        if (current_pos_ >= end_position_)
        {
            matched_position_ = -1;
            return -1;
        }

        for (; current_pos_ < end_position_; ++current_pos_)
        {
            while (current_q_ > 0 && pattern_[current_q_] != text_[current_pos_])
            {
                current_q_ = lps_[current_q_ - 1];
            }
            if (pattern_[current_q_] == text_[current_pos_])
            {
                ++current_q_;
            }
            if (current_q_ == pattern_length_) // Match found
            {
                matched_position_ = current_pos_ - pattern_length_ + 1;
                current_q_ = lps_[current_q_ - 1]; // Reset pattern state
                ++current_pos_;                    // Move to the next character in text
                return matched_position_;
            }
        }
        matched_position_ = -1; // No match found
        return -1;
    }
    // -------------------------------------------------
    // BMMatcher
    // -------------------------------------------------
    BMMatcher::BMMatcher(const std::string &pattern, const std::string &text)
        : Matcher(pattern, text, MatcherType::BM),
          bad_character_(256, -1), good_suffix_(pattern_length_, 0) {}
    BMMatcher::BMMatcher(const std::string &pattern, const std::string &text,
                         int start, int end)
        : Matcher(pattern, text, start, end, MatcherType::BM),
          bad_character_(256, -1), good_suffix_(pattern_length_, 0) {}
    void BMMatcher::compile()
    {
        preprocess_bad_character();
        preprocess_good_suffix();
        compiled_ = true;
    }
    void BMMatcher::preprocess_bad_character()
    {
        bad_character_.assign(256, -1);
        for (int i = 0; i < pattern_length_; ++i)
        {
            bad_character_[static_cast<unsigned char>(pattern_[i])] = i;
        }
    }
    void BMMatcher::compute_suffixes(const std::string &pat, std::vector<int> &suff)
    {
        int m = static_cast<int>(pat.length());
        suff.assign(m, 0);
        suff[m - 1] = m;

        int g = m - 1; // rightmost position of current window
        int f = m - 1; // leftmost position of current window

        for (int i = m - 2; i >= 0; --i)
        {
            if (i > g && suff[i + m - 1 - f] < i - g)
            {
                // case 1: value can be reused
                suff[i] = suff[i + m - 1 - f];
            }
            else
            {
                // case 2: explicit comparison is required
                g = std::min(g, i);
                f = i;
                while (g >= 0 && pat[g] == pat[g + m - 1 - f])
                    --g;
                suff[i] = f - g;
            }
        }
    }
    void BMMatcher::preprocess_good_suffix()
    {
        const int m = pattern_length_;
        std::vector<int> suff;
        compute_suffixes(pattern_, suff);

        good_suffix_.assign(m, m);

        int j = 0;
        for (int i = m - 1; i >= 0; --i)
        {
            if (suff[i] == i + 1)
            {
                for (; j < m - 1 - i; ++j)
                {
                    if (good_suffix_[j] == m)
                    {
                        good_suffix_[j] = m - 1 - i;
                    }
                }
            }
        }

        for (int i = 0; i <= m - 2; ++i)
        {
            int k = m - 1 - suff[i];
            good_suffix_[k] = std::min(good_suffix_[k], m - 1 - i);
        }
    }
    int BMMatcher::next_match()
    {
        if (!compiled_)
        {
            compile();
        }
        if (current_pos_ > end_position_ - pattern_length_)
        {
            matched_position_ = -1;
            return -1;
        }
        // Search for the next match
        for (; current_pos_ <= end_position_ - pattern_length_;)
        {
            int j = pattern_length_ - 1;
            while (j >= 0 && pattern_[j] == text_[current_pos_ + j])
                --j;
            if (j < 0) // Match found
            {
                matched_position_ = current_pos_;
                current_pos_ += good_suffix_[0]; // Move to the next character in text
                return matched_position_;
            }
            int bad_char_shift = j - bad_character_[static_cast<unsigned char>(text_[current_pos_ + j])];
            int good_suffix_shift = good_suffix_[j];
            current_pos_ += std::max(bad_char_shift, good_suffix_shift);
        }
        return -1;
    }

    // -------------------------------------------------
    // BruteForceMatcher
    // -------------------------------------------------
    BruteForceMatcher::BruteForceMatcher(const std::string &pattern, const std::string &text)
        : Matcher(pattern, text, MatcherType::BRUTE_FORCE) {}
    BruteForceMatcher::BruteForceMatcher(const std::string &pattern, const std::string &text,
                                         int start, int end)
        : Matcher(pattern, text, start, end, MatcherType::BRUTE_FORCE) {}
    void BruteForceMatcher::compile()
    {
        // No compilation needed for brute force
        compiled_ = true;
    }
    int BruteForceMatcher::next_match()
    {
        if (!compiled_)
        {
            compile();
        }
        if (current_pos_ > end_position_ - pattern_length_)
        {
            matched_position_ = -1;
            return -1;
        }
        // Search for the next match
        for (; current_pos_ <= end_position_ - pattern_length_; ++current_pos_)
        {
            int j = 0;
            while (j < pattern_length_ && pattern_[j] == text_[current_pos_ + j])
                ++j;
            if (j == pattern_length_) // Match found
            {
                matched_position_ = current_pos_;
                ++current_pos_; // Move to the next character in text
                return matched_position_;
            }
        }
        matched_position_ = -1; // No match found
        return -1;
    }
}