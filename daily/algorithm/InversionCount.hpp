#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/InversionCount.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/InversionCount.hpp.html
#include <cstddef>
#include <cstdint>
#include <functional>
#include <numeric>
#include <vector>

namespace eez::daily {

struct InversionProfile {
    std::uint64_t total = 0;
    std::vector<std::size_t> greater_before, smaller_after;
};
namespace inversion_detail {
template<bool profile, class Seq, class Less>
InversionProfile solve(const Seq& a, Less less) {
    const std::size_t n = a.size();
    std::vector<std::size_t> id(n), tmp(n);
    std::iota(id.begin(), id.end(), std::size_t{0});
    InversionProfile out;
    if constexpr (profile) { out.greater_before.resize(n); out.smaller_after.resize(n); }
    auto sort = [&](auto&& self, std::size_t l, std::size_t r) -> void {
        if (r-l < 2) return;
        auto m = l+(r-l)/2;
        self(self,l,m); self(self,m,r);
        auto i=l, j=m;
        for (auto k=l; k<r; ++k) {
            if (j<r && (i==m || less(a[id[j]],a[id[i]]))) {
                out.total += m-i;
                if constexpr (profile) out.greater_before[id[j]] += m-i;
                tmp[k] = id[j++];
            } else {
                if constexpr (profile) out.smaller_after[id[i]] += j-m;
                tmp[k] = id[i++];
            }
        }
        for (auto k=l; k<r; ++k) id[k]=tmp[k];
    };
    sort(sort,0,n);
    return out;
}
} // namespace inversion_detail

template<class Seq, class Less = std::less<>>
std::uint64_t inversion_count(const Seq& a, Less less = {}) {
    return inversion_detail::solve<false>(a,less).total;
}
template<class Seq, class Less = std::less<>>
InversionProfile inversion_profile(const Seq& a, Less less = {}) {
    return inversion_detail::solve<true>(a,less);
}

} // namespace eez::daily
