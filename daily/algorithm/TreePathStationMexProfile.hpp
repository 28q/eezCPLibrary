#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/TreePathStationMexProfile.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/TreePathStationMexProfile.hpp.html
#include "detail/TransportPreorder.hpp"
#include <utility>
#include <array>

namespace eez::daily {
struct TreePathStationMexProfile {
    static std::vector<std::uint64_t> solve(int n,std::span<const std::pair<int,int>> edges){
        using namespace transport_detail;check(n>0&&size(edges.size())==n-1);std::vector<std::vector<int>> g(n);
        for(auto [a,b]:edges){check(0<=a&&a<n&&0<=b&&b<n);g[a].push_back(b);g[b].push_back(a);}
        std::vector<int> p(n,-2),q{0};p[0]=-1;for(std::size_t i=0;i<q.size();++i)
            for(int v:g[q[i]])if(p[v]==-2){p[v]=q[i];q.push_back(v);}
        check(size(q.size())==n);Tree t(p);Preorder po(t);std::vector<int> branch(n);
        auto sz=[&](int v){return po.past[v]-po.first[v];};auto choose=[](int a)->U{return U(a)*(a-1)/2;};
        std::vector<U> all(std::size_t(n)+1);all[0]=all[1]=choose(n);
        for(int v:t.child[0])all[1]-=choose(sz(v));
        for(int v:t.order)if(v)branch[v]=p[v]==0?v:branch[p[v]];
        std::array<int,2> tip{-1,-1};
        for(int v=1;v<n;++v){int i=0;while(i<2&&tip[i]>=0&&branch[tip[i]]!=branch[v])++i;
            if(i==2)break;
            if(tip[i]<0||po.contains(tip[i],v))tip[i]=v;else if(!po.contains(v,tip[i]))break;
            all[v+1]=U(sz(tip[0]))*(tip[1]<0?n-sz(branch[tip[0]]):sz(tip[1]));
        }
        for(int k=0;k<n;++k)all[k]-=all[k+1];
        return all;
    }
};
} // namespace eez::daily
