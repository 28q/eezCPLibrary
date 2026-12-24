#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/PairSumGapInsertion.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/PairSumGapInsertion.hpp.html
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <optional>
#include <iterator>
#include <span>
#include <vector>

namespace eez::daily {
struct PairSumGapPlan{std::int64_t largest_gap;std::optional<std::int64_t> inserted;};
// Insert at most one d+f in the closed span of a sorted integer array.
inline std::optional<PairSumGapPlan> pair_sum_gap_insertion(
        std::span<const int> p,std::span<const int> d,std::span<const int> f){
    if(!std::is_sorted(p.begin(),p.end()))return std::nullopt;
    std::int64_t g=0,second=0,a=0,b=0;
    for(std::size_t i=1;i<p.size();++i){const auto h=std::int64_t(p[i])-p[i-1];
        if(h>g){second=g;g=h;a=p[i-1];b=p[i];}else second=std::max(second,h);}
    PairSumGapPlan out{g,std::nullopt};if(g==second)return out;
    std::vector<int> bank(f.begin(),f.end());std::sort(bank.begin(),bank.end());
    for(int x:d){
        const auto goal=a+(b-a)/2-x;auto it=std::lower_bound(bank.begin(),bank.end(),goal);
        auto try_it=[&](int y){const auto t=x+std::int64_t(y);if(t<=a || t>=b)return;
            const auto z=std::max({second,t-a,b-t});if(z<out.largest_gap){out={z,t};}};
        if(it!=bank.end()){try_it(*it);if(it+1!=bank.end())try_it(it[1]);}
        if(it!=bank.begin())try_it(*std::prev(it));
    }return out;
}
}  // namespace eez::daily
