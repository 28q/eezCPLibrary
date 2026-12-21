#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/string/CartesianTreeMatching.hpp
// https://28q.github.io/eezCPLibrary/daily/string/CartesianTreeMatching.hpp.html
#include <cstddef>
#include <deque>
#include <functional>
#include <limits>
#include <stdexcept>
#include <type_traits>
#include <utility>
#include <vector>

namespace eez::daily {

// Stable Cartesian trees use the leftmost minimum on ties.
template<class Token,class Compare=std::less<>>
class CartesianTreeMatcher {
public:
    template<class Pattern>
    explicit CartesianTreeMatcher(const Pattern& pattern,Compare compare={})
        : cmp_(std::move(compare)),distance_(pattern.size()),failure_(pattern.size()) {
        std::vector<Id> stack;
        for (Id i=0;i<distance_.size();++i) {
            while (!stack.empty() && cmp_(pattern[i],pattern[stack.back()])) stack.pop_back();
            if (!stack.empty()) distance_[i]=i-stack.back();
            stack.push_back(i);
        }
        for (Id i=1;i<distance_.size();++i) {
            Id k=failure_[i-1];
            while (k && !same(distance_[i],k)) k=failure_[k-1];
            failure_[i]=k+same(distance_[i],k);
        }
    }

    std::size_t pattern_size() const {return distance_.size();}
    std::size_t processed() const {return processed_;}

    void reset() {
        processed_=matched_=0;
        active_.clear();
    }

    // True if a complete match ends just after the newly appended token.
    bool push(const Token& token) {
        if (processed_==std::numeric_limits<Id>::max())
            throw std::length_error("Cartesian tree matching stream too long");
        const auto i=processed_++;
        const auto m=distance_.size();
        if (!m) return true;
        while (!active_.empty() && i-active_.front().first>=m) active_.pop_front();
        while (!active_.empty() && cmp_(token,active_.back().second)) active_.pop_back();
        const Id d=active_.empty() ? 0 : i-active_.back().first;
        active_.emplace_back(i,token);
        while (matched_ && !same(d,matched_)) matched_=failure_[matched_-1];
        matched_+=same(d,matched_);
        if (matched_!=m) return false;
        matched_=failure_[matched_-1];
        return true;
    }

private:
    using Id=std::size_t;
    Compare cmp_;
    std::vector<Id> distance_,failure_;
    std::deque<std::pair<Id,Token>> active_;
    Id processed_=0,matched_=0;

    bool same(Id d,Id k) const {return distance_[k]==(d>k ? 0 : d);}
};

template<class Text,class Pattern,class Compare=std::less<>>
std::vector<std::size_t>
cartesian_tree_occurrences(const Text& text,const Pattern& pattern,Compare cmp={}) {
    using Token=std::remove_cvref_t<decltype(text[std::size_t(0)])>;
    CartesianTreeMatcher<Token,Compare> matcher(pattern,std::move(cmp));
    std::vector<std::size_t> out;
    if (!matcher.pattern_size()) out.push_back(0);
    const std::size_t n=text.size();
    for (std::size_t i=0;i<n;++i)
        if (matcher.push(text[i])) out.push_back(i+1-matcher.pattern_size());
    return out;
}

} // namespace eez::daily
