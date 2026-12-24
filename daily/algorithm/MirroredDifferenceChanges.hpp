#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/MirroredDifferenceChanges.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/MirroredDifferenceChanges.hpp.html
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
struct MirroredDifferencePlan{int moves,difference;std::vector<int> result;};
// Point edits in [0,k]. All mirror pairs must finish with one common absolute difference.
inline std::optional<MirroredDifferencePlan> mirrored_difference_changes(std::span<const int> p,int k){
    if(k<0)return std::nullopt;
    if(p.size()>std::size_t(std::numeric_limits<int>::max()))throw std::length_error("sequence too long");
    for(int x:p)if(x<0 || x>k)return std::nullopt;
    const int pairs=int(p.size()/2);std::vector<int> upper;std::map<int,int> same; same[0]=0;
    for(int i=0;i<pairs;++i){
        const auto [x,y]=std::minmax(p[i],p[p.size()-1-i]);
        upper.push_back(std::max(y,k-x));++same[y-x];
    }
    std::sort(upper.begin(),upper.end());int answer=2*pairs,d=0;
    for(auto [t,count]:same){
        const int need=pairs+int(std::lower_bound(upper.begin(),upper.end(),t)-upper.begin())-count;
        if(need<answer){answer=need;d=t;}
    }
    MirroredDifferencePlan out{answer,d,std::vector<int>(p.begin(),p.end())};
    for(int i=0;i<pairs;++i){
        int& x=out.result[i];int& y=out.result[p.size()-1-i];
        if(std::max(x,y)-std::min(x,y)==d)continue;
        if(y>=d)x=y-d;else if(y<=k-d)x=y+d;
        else if(x>=d)y=x-d;else if(x<=k-d)y=x+d;
        else{x=0;y=d;}
    }
    return out;
}
}  // namespace eez::daily
