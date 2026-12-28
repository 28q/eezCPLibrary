#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/GrowingTreeSubtreeCredits.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/GrowingTreeSubtreeCredits.hpp.html
#include "detail/TransportPreorder.hpp"

namespace eez::daily {
struct GrowingTreeSubtreeCredits {
    struct Event{int vertex;bool birth;std::int32_t delta;
        static Event leaf(int v){return {v,true,0};}
        static Event add(int v,std::int32_t x){return {v,false,x};}};
    static std::vector<std::int64_t> balances(const std::vector<Event>& e){
        int q=transport_detail::size(e.size());std::vector<int> p{-1};
        for(auto x:e){transport_detail::check(x.vertex>=0&&std::size_t(x.vertex)<p.size());if(x.birth)p.push_back(x.vertex);}
        transport_detail::Tree t(p);transport_detail::Preorder po(t);
        std::vector<std::int64_t> bit(p.size()+1),ans(p.size());int v=t.n;
        auto add=[&](int a,std::int64_t x){for(std::size_t j=std::size_t(a)+1;j<bit.size();j+=j&-j)bit[j]+=x;};
        auto get=[&](int a){std::int64_t z=0;for(std::size_t j=std::size_t(po.first[a])+1;j;j-=j&-j)z+=bit[j];return z;};
        for(int j=q;j-->0;){auto x=e[j];if(x.birth){--v;ans[v]=get(v);}else{
            add(po.first[x.vertex],x.delta);add(po.past[x.vertex],-std::int64_t(x.delta));}}
        ans[0]=get(0);return ans;
    }
};
} // namespace eez::daily
