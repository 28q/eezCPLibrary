#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/TotalTreePathLabelRange.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/TotalTreePathLabelRange.hpp.html
#include "detail/TransportTree.hpp"
#include "../data-structure/UnionFind.hpp"
#include <numeric>

namespace eez::daily {
struct TotalTreePathLabelRange {
    static std::uint64_t sum(const std::vector<int>&p,const std::vector<std::int32_t>&a){
        using U=std::uint64_t;transport_detail::Tree t(p);transport_detail::check(a.size()==p.size());
        std::vector<int>ord(t.n);std::iota(ord.begin(),ord.end(),0);std::sort(ord.begin(),ord.end(),[&](int x,int y){return a[x]<a[y];});
        auto pairs=[&](bool down){UnionFind uf(t.n);std::vector<bool>live(t.n);std::vector<U> out(t.n);U s=0;
            for(int z=0;z<t.n;++z){int i=down?t.n-1-z:z,v=ord[i];live[v]=true;
                auto join=[&](int w){if(w>=0&&live[w]){s+=U(uf.size(v))*uf.size(w);uf.merge(v,w);}};
                join(p[v]);for(int w:t.child[v])join(w);out[i]=s;
            }
            return out;
        };
        auto lo=pairs(false),hi=pairs(true);U all=U(t.n)*(t.n-1)/2,ans=0;
        for(int i=1;i<t.n;++i){U width=std::int64_t(a[ord[i]])-a[ord[i-1]],cnt=all-lo[i-1]-hi[i];
            if(cnt&&width>(std::numeric_limits<U>::max()-ans)/cnt)throw std::overflow_error("tree path ranges");
            ans+=width*cnt;
        }
        return ans;
    }
};
} // namespace eez::daily
