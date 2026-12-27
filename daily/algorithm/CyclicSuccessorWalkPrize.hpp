#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/CyclicSuccessorWalkPrize.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/CyclicSuccessorWalkPrize.hpp.html
#include "detail/TransportTree.hpp"
#include <deque>

namespace eez::daily {
struct CyclicSuccessorWalkPrize {
    using I=std::int64_t;
    static I solve(std::span<const int> p,std::span<const std::int32_t> value,std::uint32_t k){
        using namespace transport_detail;int n=size(p.size());check(n>0&&p.size()==value.size()&&k>0);
        std::vector<int> cnt(n);for(int v:p){check(v>=0&&v<n&&cnt[v]==0);cnt[v]=1;}
        std::vector<bool> seen(n);I ans=std::numeric_limits<I>::min();
        for(int s=0;s<n;++s)if(!seen[s]){std::vector<I> a;I sum=0;for(int v=s;!seen[v];v=p[v]){seen[v]=true;a.push_back(value[v]);sum+=value[v];}
            const auto l=a.size();std::vector<I> pre(l*2+1);for(std::size_t i=0;i<l*2;++i)pre[i+1]=pre[i]+a[i%l];
            auto best=[&](std::size_t cap){I res=std::numeric_limits<I>::min();std::deque<std::size_t> q;
                for(std::size_t j=1;j<l+cap;++j){auto i=j-1;if(i<l){while(!q.empty()&&pre[q.back()]>=pre[i])q.pop_back();q.push_back(i);}
                    while(!q.empty()&&q.front()+cap<j)q.pop_front();
                    if(!q.empty())res=std::max(res,pre[j]-pre[q.front()]);}
        return res;};
            auto q=I(k/l);auto r=k%l;if(q==0||sum<=0){ans=std::max(ans,best(std::min<std::size_t>(k,l)));continue;}
            auto tail=r?std::max<I>(0,best(r)):0;ans=std::max({ans,q*sum+tail,(q-1)*sum+best(l)});
        }
        return ans;
    }
};
} // namespace eez::daily
