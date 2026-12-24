#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/PrefixMexAppendConstruction.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/PrefixMexAppendConstruction.hpp.html
#include <algorithm>
#include <cstddef>
#include <limits>
#include <optional>
#include <span>
#include <stdexcept>
#include <vector>

namespace eez::daily {
// Append nonnegative integers so that the MEX after every append equals the requested entry.
inline std::optional<std::vector<int>> prefix_mex_append_construction(std::span<const int> q){
    if(q.size()>=std::size_t(std::numeric_limits<int>::max()-1))throw std::length_error("mex append length");
    const int n=int(q.size());std::vector<char> reserved(n+2),seen(n+2);reserved[0]=1;
    int prev=0;
    for(int i=0;i<n;++i){if(q[i]<prev || q[i]>i+1)return std::nullopt;reserved[q[i]]=1;prev=q[i];}
    std::vector<int> ans;ans.reserve(n);int mex=0,fresh=0;
    for(int z:q){int x=mex;
        if(z==mex){while(fresh<=n && reserved[fresh])++fresh;x=fresh;if(fresh<=n)++fresh;}
        seen[x]=1;while(seen[mex])++mex;if(z!=mex)return std::nullopt;ans.push_back(x);
    }return ans;
}
}  // namespace eez::daily
