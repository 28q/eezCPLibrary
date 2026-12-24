#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/MexPointPermutationRepair.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/MexPointPermutationRepair.hpp.html
#include <cstddef>
#include <limits>
#include <optional>
#include <set>
#include <span>
#include <stdexcept>
#include <vector>

namespace eez::daily {
struct MexPointWrite{std::size_t index;int value;};
// Replace one entry by the current least missing nonnegative integer.
// P values lie in [0,N]; Q is an arbitrary requested permutation of [0,N).
inline std::optional<std::vector<MexPointWrite>> mex_point_permutation_repair(
        std::span<const int> p,std::span<const int> q){
    const auto n=p.size();if(q.size()!=n)return std::nullopt;
    if(n>=std::size_t(std::numeric_limits<int>::max()))throw std::length_error("sequence too long");
    std::vector<int>a(p.begin(),p.end()),count(n+1),target(n,-1);
    std::set<int> missing;std::set<std::size_t> wrong;
    for(std::size_t i=0;i<n;++i){
        if(p[i]<0 || std::size_t(p[i])>n || q[i]<0 || std::size_t(q[i])>=n || target[q[i]]!=-1)return std::nullopt;
        target[q[i]]=int(i);++count[p[i]];if(p[i]!=q[i])wrong.insert(i);
    }
    for(std::size_t i=0;i<=n;++i)if(!count[i])missing.insert(int(i));
    std::vector<MexPointWrite> ans;
    while(!wrong.empty()){
        const int x=*missing.begin();
        const auto i=std::size_t(x)==n?*wrong.begin():std::size_t(target[x]);
        if(--count[a[i]]==0)missing.insert(a[i]);
        a[i]=x;++count[x];missing.erase(x);ans.push_back({i,x});
        if(x==q[i])wrong.erase(i);
    }
    return ans;
}
}  // namespace eez::daily
