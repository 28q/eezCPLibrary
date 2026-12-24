#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/MinimumFrontQueueRemoval.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/MinimumFrontQueueRemoval.hpp.html
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <map>
#include <span>
#include <stdexcept>
#include <vector>

namespace eez::daily {
struct MinFrontQueueStep{int rotations,original_index;};
struct MinFrontQueuePlan{std::uint64_t moves;std::vector<MinFrontQueueStep> removals;};
// Pop if the front equals the live minimum, otherwise rotate it to the back.
inline MinFrontQueuePlan minimum_front_queue_removal(std::span<const int> p){
    if(p.size()>std::size_t(std::numeric_limits<int>::max()/2))throw std::length_error("queue length");
    const int n=int(p.size());std::map<int,std::vector<int>> groups;std::vector<int> bit(n+1);
    for(int i=0;i<n;++i){groups[p[i]].push_back(i);bit[i+1]=(i+1)&-(i+1);}
    auto sum=[&](int x){int s=0;for(;x;x-=x&-x)s+=bit[x];return s;};
    MinFrontQueuePlan out{0,{}};int start=0;
    for(auto& [value,ids]:groups){
        (void)value;const auto first=std::lower_bound(ids.begin(),ids.end(),start);
        auto erase=[&](int i){
            int c=sum(i+1)-sum(start);if(i<start)c+=sum(n);
            out.moves+=std::uint64_t(c);out.removals.push_back({c-1,i});
            for(int j=i+1;j<=n;j+=j&-j)--bit[j];
            start=i+1;if(start==n)start=0;
        };
        for(auto it=first;it!=ids.end();++it)erase(*it);
        for(auto it=ids.begin();it!=first;++it)erase(*it);
    }return out;
}
}  // namespace eez::daily
