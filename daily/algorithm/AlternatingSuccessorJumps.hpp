#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/AlternatingSuccessorJumps.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/AlternatingSuccessorJumps.hpp.html
#include "detail/TransportTree.hpp"
#include <map>

namespace eez::daily {
struct AlternatingJumpEnds{std::vector<int> up,down;};
inline AlternatingJumpEnds alternating_successor_jumps(std::span<const int>a){
    using namespace transport_detail;int n=size(a.size());AlternatingJumpEnds r{std::vector<int>(n),std::vector<int>(n)};if(!n)return r;
    std::map<int,int>next;r.up.back()=r.down.back()=1;next[a.back()]=n-1;for(int i=n-2;i>=0;--i){
        auto hi=next.lower_bound(a[i]);if(hi!=next.end())r.up[i]=r.down[hi->second];auto lo=next.upper_bound(a[i]);
        if(lo!=next.begin()){--lo;r.down[i]=r.up[lo->second];}next[a[i]]=i;}
    return r;
}
} // namespace eez::daily
