#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/EqualServingPieceCuts.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/EqualServingPieceCuts.hpp.html
#include <algorithm>
#include <cstdint>
#include <map>
#include <numeric>
#include <optional>
#include <span>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::daily {
struct EqualServingPlan{unsigned cuts;std::uint64_t numerator;std::uint32_t denominator;};
inline std::optional<EqualServingPlan> equal_serving_piece_cuts(std::span<const std::uint64_t> sizes,unsigned d){
    if(!d||d>100)throw std::invalid_argument("servings 1..100");
    if(sizes.empty())return std::nullopt;
    using U=std::uint64_t;std::map<std::pair<U,unsigned>,std::vector<unsigned>> exact;
    std::vector<U> top(sizes.begin(),sizes.end());std::sort(top.rbegin(),top.rend());if(top.size()>d)top.resize(d);
    for(auto v:sizes){if(!v||v>1000000000000000ull)throw std::invalid_argument("piece bounds");
        for(unsigned n=1;n<=d;++n){auto g=std::gcd(v,n);exact[{v/g,n/g}].push_back(n);}}
    std::optional<EqualServingPlan> best;
    for(auto& [fraction,counts]:exact){auto [p,q]=fraction;std::sort(counts.begin(),counts.end());unsigned left=d,saved=0;
        for(auto n:counts){if(n>left)break;left-=n;++saved;}if(best&&d-saved>=best->cuts)continue;
        unsigned cap=0;for(auto v:top){cap+=unsigned(std::min<U>(d-cap,v*q/p));if(cap==d)break;}
        if(cap==d)best=EqualServingPlan{d-saved,p,q};}
    return best;
}
} // namespace eez::daily
