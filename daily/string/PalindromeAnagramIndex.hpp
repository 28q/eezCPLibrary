#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/string/PalindromeAnagramIndex.hpp
// https://28q.github.io/eezCPLibrary/daily/string/PalindromeAnagramIndex.hpp.html
#include <bit>
#include <cstddef>
#include <cstdint>
#include <functional>
#include <limits>
#include <map>
#include <optional>
#include <ranges>
#include <stdexcept>
#include <unordered_map>
#include <utility>
#include <vector>

namespace eez::daily {

class PalindromeAnagramIndex {
public:
    using U=std::uint64_t;
    using Window=std::pair<std::size_t,std::size_t>;
    struct Summary { U count=0; std::optional<Window> longest; };
private:
    std::vector<U> prefix_;
    unsigned alphabet_=0;

    template<bool OneOdd>
    Summary summarize() const {
        struct Seen { U count; std::size_t first; };
        std::unordered_map<U,Seen> freq;
        freq.reserve(prefix_.size());
        freq.emplace(0,Seen{1,0});
        Summary out;
        for (std::size_t r=1;r<prefix_.size();++r) {
            const auto value=prefix_[r];
            auto test=[&](U mask) {
                const auto it=freq.find(mask);
                if (it==freq.end()) return;
                out.count+=it->second.count;
                const auto l=it->second.first;
                if (!out.longest || r-l>out.longest->second-out.longest->first ||
                    (r-l==out.longest->second-out.longest->first && l<out.longest->first))
                    out.longest=Window{l,r};
            };
            test(value);
            if constexpr (OneOdd)
                for (unsigned i=0;i<alphabet_;++i) test(value^(U{1}<<i));
            ++freq.try_emplace(value,Seen{0,r}).first->second.count;
        }
        return out;
    }
public:
    template<class Seq,class Less=std::less<>>
    explicit PalindromeAnagramIndex(const Seq& s,Less less={}) {
        static_assert(std::numeric_limits<std::size_t>::digits<=64);
        using T=std::ranges::range_value_t<const Seq>;
        const U n=s.size();
        if (n==std::numeric_limits<std::size_t>::max())
            throw std::length_error("palindrome anagram text too large");
        if (n) {
            const U a=n%2?n:n/2,b=n%2?n/2+1:n+1;
            if (a>std::numeric_limits<U>::max()/b)
                throw std::length_error("palindrome anagram interval count exceeds uint64");
        }
        std::map<T,unsigned,Less> ids(std::move(less));
        prefix_.reserve(s.size()+1);
        prefix_.push_back(0);
        for (const auto& x:s) {
            auto [it,inserted]=ids.try_emplace(x,alphabet_);
            if (inserted && ++alphabet_>64)
                throw std::invalid_argument("palindrome anagram alphabet has over 64 classes");
            prefix_.push_back(prefix_.back()^(U{1}<<it->second));
        }
    }
    unsigned odd_count(std::size_t l,std::size_t r) const {
        if (l>r || r>=prefix_.size()) throw std::out_of_range("palindrome anagram interval");
        return std::popcount(prefix_[l]^prefix_[r]);
    }
    unsigned minimum_changes(std::size_t l,std::size_t r) const { return odd_count(l,r)/2; }
    Summary all_even() const { return summarize<false>(); }
    Summary rearrangeable() const { return summarize<true>(); }
};

} // namespace eez::daily
