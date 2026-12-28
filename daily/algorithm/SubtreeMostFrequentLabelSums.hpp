#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/SubtreeMostFrequentLabelSums.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/SubtreeMostFrequentLabelSums.hpp.html
#include "detail/TransportTree.hpp"
#include <map>
#include <utility>

namespace eez::daily {
struct SubtreeMostFrequentLabelSums {
    static std::vector<std::int64_t> sums(const std::vector<int>&p,const std::vector<std::int32_t>&a){
        transport_detail::Tree t(p);transport_detail::check(a.size()==p.size());
        struct Bag{std::map<std::int32_t,int>h;int mass=0,peak=0;std::int64_t sum=0;
            void add(std::int32_t k,int v){int f=(h[k]+=v);mass+=v;if(f>peak){peak=f;sum=k;}else if(f==peak)sum+=k;}};
        std::vector<Bag>b(t.n);std::vector<std::int64_t>out(t.n);
        for(auto it=t.order.rbegin();it!=t.order.rend();++it){int v=*it;b[v].add(a[v],1);
            for(int w:t.child[v]){if(b[v].mass<b[w].mass)std::swap(b[v],b[w]);for(auto[k,c]:b[w].h)b[v].add(k,c);b[w]=Bag{};}
            out[v]=b[v].sum;
        }
        return out;
    }
};
} // namespace eez::daily
