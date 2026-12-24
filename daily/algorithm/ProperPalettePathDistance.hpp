#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ProperPalettePathDistance.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/ProperPalettePathDistance.hpp.html
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <optional>
#include <span>
#include <stdexcept>
#include <vector>

namespace eez::daily {
// Point +/-1 modulo palette, while forbidding equal adjacent colors at all times.
// Exact within the original contest bounds, keeping every sum within int64.
inline std::optional<std::int64_t> proper_palette_path_distance(
        std::span<const int> p,std::span<const int> q,int palette){
    if(p.size()!=q.size() || palette<2)return std::nullopt;
    const auto n=p.size();if(n>200000 || palette>1000000)throw std::length_error("proper path bounds");
    auto legal=[&](auto a){for(std::size_t i=0;i<a.size();++i){
        if(a[i]<0 || a[i]>=palette || (i && a[i]==a[i-1]))return false;}
        return true;};
    if(!legal(p)||!legal(q))return std::nullopt;
    if(!n)return 0;
    if(palette==2 && n>1)return std::equal(p.begin(),p.end(),q.begin())?std::optional<std::int64_t>{0}:std::nullopt;
    std::int64_t a=p[0],b=q[0];std::vector<std::int64_t> diff{a-b};diff.reserve(n);
    for(std::size_t i=1;i<n;++i){
        a+=(p[i]-p[i-1]+palette)%palette;b+=(q[i]-q[i-1]+palette)%palette;diff.push_back(a-b);
    }
    std::nth_element(diff.begin(),diff.begin()+n/2,diff.end());const auto med=diff[n/2];
    const auto t=med/palette-(med%palette<0);
    auto score=[&](std::int64_t shift){std::int64_t count=0;for(auto x:diff){x-=shift;count+=x<0?-x:x;}return count;};
    return std::min(score(t*palette),score((t+1)*palette));
}
}  // namespace eez::daily
