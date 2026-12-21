#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/string/PalindromeAdjacentSwaps.hpp
// https://28q.github.io/eezCPLibrary/daily/string/PalindromeAdjacentSwaps.hpp.html
#include "../algorithm/InversionCount.hpp"
#include <algorithm>
#include <concepts>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <numeric>
#include <optional>
#include <span>
#include <stdexcept>
#include <string_view>
#include <utility>
#include <vector>

namespace eez::daily {

struct PalindromeAdjacentSwaps {
    std::uint64_t swaps;
    std::vector<std::size_t> source_indices;
};

namespace palindrome_swaps_detail {
template<class Get>
std::optional<PalindromeAdjacentSwaps> solve(std::size_t n,Get get) {
    using U=std::uint64_t;
    static_assert(std::numeric_limits<std::size_t>::digits<=64);
    if (n>1) {
        const U a=n%2?n:n/2,b=n%2?(n-1)/2:n-1;
        if (a>std::numeric_limits<U>::max()/b)
            throw std::length_error("possible adjacent swap count exceeds uint64");
    }
    std::vector<std::size_t> mate(n),ids(n);
    std::iota(ids.begin(),ids.end(),std::size_t{0});
    std::sort(ids.begin(),ids.end(),[&](auto a,auto b) {
        const auto x=get(a),y=get(b);
        return x==y?a<b:x<y;
    });
    bool has_center=false;
    for (std::size_t l=0;l<n;) {
        auto r=l+1;
        while (r<n && get(ids[l])==get(ids[r])) ++r;
        if ((r-l)%2) {
            if (has_center) return std::nullopt;
            has_center=true;
        }
        for (auto k=l;k<r;++k) mate[ids[k]]=ids[r-1-(k-l)];
        l=r;
    }
    std::size_t left=0;
    for (std::size_t i=0;i<n;++i) {
        if (i<mate[i]) {
            ids[left]=i;
            ids[n-1-left]=mate[i];
            ++left;
        } else if (i==mate[i]) ids[n/2]=i;
    }
    return PalindromeAdjacentSwaps{inversion_count(ids),std::move(ids)};
}
} // namespace palindrome_swaps_detail

inline std::optional<PalindromeAdjacentSwaps> palindrome_adjacent_swaps(std::string_view s) {
    return palindrome_swaps_detail::solve(s.size(),[&](std::size_t i) {
        return static_cast<unsigned char>(s[i]);
    });
}
template<std::integral T,std::size_t E>
std::optional<PalindromeAdjacentSwaps> palindrome_adjacent_swaps(std::span<T,E> s) {
    return palindrome_swaps_detail::solve(s.size(),[&](std::size_t i) { return s[i]; });
}

} // namespace eez::daily
