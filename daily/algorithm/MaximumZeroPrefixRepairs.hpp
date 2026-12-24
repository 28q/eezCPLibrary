#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/MaximumZeroPrefixRepairs.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/MaximumZeroPrefixRepairs.hpp.html
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <map>
#include <optional>
#include <span>
#include <stdexcept>
#include <vector>

namespace eez::daily {
struct ZeroPrefixRepair{std::size_t count;std::vector<std::int64_t> values;};
// At prescribed mutable positions, assign arbitrary signed integers.
inline std::optional<ZeroPrefixRepair> maximum_zero_prefix_repairs(std::span<const int> p,std::span<const int> can){
    if(p.size()!=can.size())return std::nullopt;
    if(p.size()>std::size_t(std::numeric_limits<int>::max()))throw std::length_error("prefix length");
    for(int b:can)if(b!=0 && b!=1)return std::nullopt;
    ZeroPrefixRepair out{0,std::vector<std::int64_t>(p.begin(),p.end())};
    std::int64_t running=0;std::size_t i=0;
    while(i<p.size() && !can[i]){running+=p[i++];out.count+=running==0;}
    while(i<p.size()){
        const auto l=i++;std::map<std::int64_t,std::size_t> freq;freq[0]=1;
        std::int64_t suffix=0,mode=0;std::size_t best=1;
        while(i<p.size() && !can[i]){suffix+=p[i++];const auto f=++freq[suffix];if(f>best){best=f;mode=suffix;}}
        out.values[l]=-mode-running;running=suffix-mode;out.count+=best;
    }return out;
}
}  // namespace eez::daily
