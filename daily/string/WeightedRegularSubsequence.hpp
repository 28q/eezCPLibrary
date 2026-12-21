#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/string/WeightedRegularSubsequence.hpp
// https://28q.github.io/eezCPLibrary/daily/string/WeightedRegularSubsequence.hpp.html
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <optional>
#include <span>
#include <stdexcept>
#include <vector>

namespace eez::daily {

struct WeightedRegularSubsequence {
    std::int64_t weight;
    std::size_t final_state;
    std::vector<std::size_t> positions;
};

// next(q,i) returns the state after keeping i, or nullopt to forbid keeping it.
template<class Next>
std::optional<WeightedRegularSubsequence> maximum_weight_regular_subsequence(
    std::span<const std::int64_t> weights,std::size_t states,std::size_t start,
    std::span<const std::size_t> accepting,Next&& next,bool reconstruct=true) {
    using I=std::int64_t;
    using Z=std::size_t;
    if (start>=states) throw std::invalid_argument("regular subsequence start state");
    std::vector<unsigned char> final(states,0);
    for (auto q:accepting) {
        if (q>=states) throw std::invalid_argument("regular subsequence accepting state");
        final[q]=1;
    }
    constexpr auto none=std::numeric_limits<Z>::max();
    std::vector<Z> prev;
    if (reconstruct) {
        if (weights.size()>prev.max_size()/states)
            throw std::length_error("regular subsequence traceback table too large");
        prev.assign(weights.size()*states,none);
    }
    std::vector<std::optional<I>> cur(states),after(states);
    cur[start]=0;
    for (Z i=0;i<weights.size();++i) {
        after=cur;
        const I w=weights[i];
        for (Z q=0;q<states;++q) if (cur[q]) {
            const std::optional<Z> target=next(q,i);
            if (!target) continue;
            const auto r=*target;
            if (r>=states) throw std::out_of_range("regular subsequence transition state");
            const I a=*cur[q];
            if ((w>0 && a>std::numeric_limits<I>::max()-w)
                || (w<0 && a<std::numeric_limits<I>::min()-w))
                throw std::overflow_error("regular subsequence weight overflows int64");
            const I score=a+w;
            if (!after[r] || *after[r]<score) {
                after[r]=score;
                if (reconstruct) prev[i*states+r]=q;
            }
        }
        cur.swap(after);
    }
    Z best=none;
    for (Z q=0;q<states;++q)
        if (final[q] && cur[q] && (best==none || *cur[q]>*cur[best])) best=q;
    if (best==none) return std::nullopt;
    WeightedRegularSubsequence result{*cur[best],best,{}};
    if (reconstruct)
        for (Z i=weights.size(),q=best;i;) {
            --i;
            if (auto p=prev[i*states+q];p!=none) {
                result.positions.push_back(i);
                q=p;
            }
        }
    std::reverse(result.positions.begin(),result.positions.end());
    return result;
}

} // namespace eez::daily
