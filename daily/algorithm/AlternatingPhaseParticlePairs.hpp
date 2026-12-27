#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/AlternatingPhaseParticlePairs.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/AlternatingPhaseParticlePairs.hpp.html
#include "detail/TransportTree.hpp"
#include <queue>
#include <tuple>
#include <functional>

namespace eez::daily {
struct AlternatingPhaseParticlePairs {
    using U=std::uint64_t;
    static std::vector<U> rounds(std::span<const U> p,std::span<const std::uint32_t> speed){
        using namespace transport_detail;int n=size(p.size());check(n%2==0&&p.size()==speed.size());std::vector<int>prev(n),next(n);std::vector<U>ans(n);
        for(int i=0;i<n;++i){check(speed[i]>0&&p[i]<=1000000000000000000ULL&&(!i||p[i]>p[i-1]));prev[i]=i-1;next[i]=i+1;}
        using Item=std::tuple<U,int,int>;std::priority_queue<Item,std::vector<Item>,std::greater<Item>>q;
        auto push=[&](int a,int b){if(a<0||b>=n)return;U gap=p[b]-p[a],v=U(speed[a])+speed[b];U d=gap/v+(gap%v!=0);q.emplace(2*d-(a%2==0),a,b);};
        for(int i=1;i<n;++i)push(i-1,i);
        while(!q.empty()){auto [t,a,b]=q.top();q.pop();if(ans[a]||ans[b]||next[a]!=b)continue;
            ans[a]=ans[b]=t;int l=prev[a],r=next[b];if(l>=0)next[l]=r;if(r<n)prev[r]=l;push(l,r);}
        return ans;
    }
};
} // namespace eez::daily
