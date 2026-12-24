#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/PathIndependentTokenSlide.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/PathIndependentTokenSlide.hpp.html
#include "detail/TransportTree.hpp"
#include <optional>
#include <utility>

namespace eez::daily {
struct IndependentSlidePlan {std::uint64_t moves=0; std::vector<std::pair<int,int>> runs;};
// Slide one occupied vertex by one edge at a time; no two occupied vertices may touch.
inline std::optional<IndependentSlidePlan> path_independent_token_slide(
        std::span<const int> occupied,std::span<const int> target) {
    using namespace transport_detail;
    const int n=size(occupied.size()); check(target.size()==occupied.size());
    auto positions=[n](auto a){
        bits(a);
        std::vector<int> x;
        for(int i=0;i<n;++i) {
            if(a[i]) {
                check(!i || !a[i-1]);
                x.push_back(i);
            }
        }
        return x;
    };
    auto p=positions(occupied),q=positions(target);
    if(p.size()!=q.size())return std::nullopt;
    IndependentSlidePlan out;
    auto move=[&](std::size_t i){out.moves+=static_cast<U>(std::max(p[i],q[i])-std::min(p[i],q[i]));
        out.runs.emplace_back(p[i],q[i]);};
    for(std::size_t i=0;i<p.size();++i) if(q[i]<p[i]) move(i);
    for(std::size_t i=p.size();i--;) if(q[i]>p[i]) move(i);
    return out;
}
}
