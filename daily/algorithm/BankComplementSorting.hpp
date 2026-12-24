#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/BankComplementSorting.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/BankComplementSorting.hpp.html
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <optional>
#include <span>
#include <vector>

namespace eez::daily {
struct BankComplementSort{std::vector<std::int64_t> values;};
// Either keep p[i], or replace it ONCE with b-p[i] using a reusable bank value b.
inline std::optional<BankComplementSort> bank_complement_sorting(
        std::span<const int> p,std::span<const int> bank){
    std::vector<int> b(bank.begin(),bank.end());std::sort(b.begin(),b.end());
    BankComplementSort out;out.values.reserve(p.size());
    std::int64_t previous=std::numeric_limits<std::int64_t>::lowest();
    for(int x:p){
        auto v=std::numeric_limits<std::int64_t>::max();
        if(x>=previous)v=x;
        // The first lower bound is unbounded and must not add to INT64_MIN.
        const auto it=out.values.empty()?b.begin():std::lower_bound(b.begin(),b.end(),previous+x);
        if(it!=b.end())v=std::min(v,std::int64_t(*it)-x);
        if(v==std::numeric_limits<std::int64_t>::max())return std::nullopt;
        out.values.push_back(v);previous=v;
    }
    return out;
}
}  // namespace eez::daily
