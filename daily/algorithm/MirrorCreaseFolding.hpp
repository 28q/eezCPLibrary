#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/MirrorCreaseFolding.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/MirrorCreaseFolding.hpp.html
#include <algorithm>
#include <cstddef>
#include <optional>
#include <queue>
#include <span>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::daily {
struct MirrorFlapFold{int left,right;bool from_left;int width;};
// Fold away a left or right flap no longer than half. All superposed symbols must match.
inline std::optional<std::vector<MirrorFlapFold>> mirror_crease_folding(
        std::span<const int> p,std::span<const int> q,int limit=300){
    if(q.size()>p.size() || (q.empty() && !p.empty()))return std::nullopt;
    if(limit<0 || p.size()>std::size_t(std::min(limit,1000)))throw std::length_error("fold DP limit");
    const int n=int(p.size()),m=int(q.size()),w=n+1;std::vector<int> rad(w);
    for(int c=1;c<n;++c)while(c-rad[c]>0 && c+rad[c]<n && p[c-1-rad[c]]==p[c+rad[c]])++rad[c];
    std::vector<int> parent(w*w,-1);std::queue<int> queue;parent[n]=n;queue.push(n);
    while(!queue.empty()){
        const auto v=queue.front();queue.pop();const int l=v/w,r=v%w;
        if(r-l==m && std::equal(q.begin(),q.end(),p.begin()+l)){
            std::vector<MirrorFlapFold> out;int at=v;
            while(parent[at]!=at){const auto old=parent[at];const int a=old/w,b=old%w;
                if(at/w!=a)out.push_back({a,b,true,at/w-a});
                else out.push_back({a,b,false,b-at%w});
                at=old;}
            std::reverse(out.begin(),out.end());return out;
        }
        for(int k=1;2*k<=r-l && r-l-k>=m;++k){
            for(int dir=0;dir<2;++dir){
                const int c=dir?r-k:l+k;if(rad[c]<k)continue;
                const int to=dir?l*w+c:c*w+r;if(parent[to]<0){parent[to]=v;queue.push(to);}
            }
        }
    }return std::nullopt;
}
}  // namespace eez::daily
