#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/string/CappedDistinctSubsequenceLengths.hpp
// https://28q.github.io/eezCPLibrary/daily/string/CappedDistinctSubsequenceLengths.hpp.html
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <functional>
#include <limits>
#include <map>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::daily {

template<class Token, class Compare = std::less<>>
class CappedDistinctSubsequenceLengths {
public:
    explicit CappedDistinctSubsequenceLengths(
        std::size_t max_length,
        std::uint64_t cap=std::numeric_limits<std::uint64_t>::max(), Compare compare={})
        : max_(max_length),cap_(cap),by_last_(std::move(compare)) {
        if (max_>=sum_.max_size()) throw std::length_error("distinct subsequence length profile too large");
        sum_.resize(max_+1);
        sum_[0].low=std::min(cap_,U(1));
    }

    void append(const Token& token) {
        if (n_==std::numeric_limits<Id>::max())
            throw std::length_error("distinct subsequence length profile size limit");
        if (!max_ || !cap_) { ++n_; return; }
        auto& ends=by_last_.try_emplace(token,max_,U(0)).first->second;
        ++n_;
        for (Id k=std::min(n_,max_);k;--k) {
            const U next=capped(sum_[k-1]);
            // Replace all length-k words ending in this token. The previous
            // ones are already included in all shorter words extended today.
            sum_[k].subtract(ends[k-1]);
            sum_[k].add(next);
            ends[k-1]=next;
        }
    }

    std::size_t size() const { return n_; }
    std::size_t max_length() const { return max_; }
    std::uint64_t cap() const { return cap_; }

    std::uint64_t count(std::size_t length) const {
        return capped(sum_.at(length));
    }

private:
    using Id=std::size_t;
    using U=std::uint64_t;
    struct WideSum {
        U low=0, high=0;
        void add(U x) {
            low+=x;
            high+=(low<x);
        }
        void subtract(U x) {
            high-=(low<x);
            low-=x;
        }
    };
    Id n_=0,max_;
    U cap_;
    std::vector<WideSum> sum_;
    std::map<Token,std::vector<U>,Compare> by_last_;

    U capped(WideSum sum) const { return sum.high ? cap_ : std::min(cap_,sum.low); }
};

} // namespace eez::daily
