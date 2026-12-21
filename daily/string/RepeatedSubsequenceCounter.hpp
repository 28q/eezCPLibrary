#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/string/RepeatedSubsequenceCounter.hpp
// https://28q.github.io/eezCPLibrary/daily/string/RepeatedSubsequenceCounter.hpp.html
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <optional>
#include <stdexcept>
#include <string_view>
#include <vector>

namespace eez::daily {

class RepeatedSubsequenceCounter {
public:
    using U=std::uint64_t;
    struct Count { U value; bool overflow; };
private:
    std::vector<U> prefix_{0};
    std::size_t entry_=0;
    static constexpr U max_=std::numeric_limits<U>::max();

    U cycle_length() const { return prefix_.size()-1-entry_; }
    U cycle_gain() const { return prefix_.back()-prefix_[entry_]; }

public:
    RepeatedSubsequenceCounter(std::string_view base,std::string_view pattern) {
        static_assert(std::numeric_limits<std::size_t>::digits<=64);
        if (pattern.empty()) throw std::invalid_argument("empty repeated subsequence pattern");
        constexpr auto unvisited=std::numeric_limits<std::size_t>::max();
        std::vector<std::size_t> seen(pattern.size(),unvisited);
        std::size_t phase=0;
        while (seen[phase]==unvisited) {
            seen[phase]=prefix_.size()-1;
            U made=0;
            for (char c:base) if (c==pattern[phase]) {
                if (++phase==pattern.size()) { phase=0; ++made; }
            }
            // At most |pattern| blocks have been scanned, and each full
            // copy consumes |pattern| bytes, so this sum is at most |base|.
            prefix_.push_back(prefix_.back()+made);
        }
        entry_=seen[phase];
    }

    Count count(U base_copies) const {
        if (base_copies<prefix_.size()) return {prefix_[std::size_t(base_copies)],false};
        const U length=cycle_length(),gain=cycle_gain(),m=base_copies-U(entry_);
        const auto rounds=m/length;
        const auto initial=prefix_[entry_+std::size_t(m%length)];
        if (gain && rounds>(max_-initial)/gain) return {max_,true};
        return {initial+rounds*gain,false};
    }
    std::optional<U> minimum_base_copies(U target_copies) const {
        const auto gain=cycle_gain();
        const U initial=prefix_[entry_];
        if (target_copies<=initial)
            return U(std::lower_bound(prefix_.begin(),prefix_.begin()+entry_+1,target_copies)-prefix_.begin());
        if (!gain) return std::nullopt;
        const auto extra=target_copies-initial,rounds=(extra-1)/gain;
        const auto inside=initial+(extra-rounds*gain);
        const U last=std::lower_bound(prefix_.begin()+entry_+1,prefix_.end(),inside)-prefix_.begin();
        const auto length=cycle_length();
        if (rounds>(max_-last)/length) return std::nullopt;
        return rounds*length+last;
    }
};

} // namespace eez::daily
