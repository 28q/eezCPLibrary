#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/DistanceSeparatedPrizeStations.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/DistanceSeparatedPrizeStations.hpp.html
#include "detail/TransportTree.hpp"

namespace eez::daily {
inline std::uint64_t distance_separated_prize_stations(const std::vector<int>& p,const std::vector<std::uint32_t>& prize,std::uint32_t k){
    using namespace transport_detail;Tree t(p);check(p.size()==prize.size());if(k>=static_cast<std::uint32_t>(t.n-1))return *std::max_element(prize.begin(),prize.end());
    int d=static_cast<int>(k)+1;using I=std::int64_t;using A=std::vector<I>;std::vector<A> f(t.n);
    for(auto it=t.order.rbegin();it!=t.order.rend();++it){int v=*it;A a(static_cast<std::size_t>(d)+1,-1);a[0]=prize[v];a[d]=0;
        for(int u:t.child[v]){A b(a.size(),-1);for(int i=0;i<=d;++i){int j=i==d?d:i+1;b[j]=std::max(b[j],f[u][i]);}
            A sa=a,sb=b,nx(a.size(),-1);for(int i=d-1;i>=0;--i){sa[i]=std::max(sa[i],sa[i+1]);sb[i]=std::max(sb[i],sb[i+1]);}
            for(int i=0;i<=d;++i){int l=std::max(i,d-i);if(a[i]>=0 && sb[l]>=0)nx[i]=a[i]+sb[l];if(b[i]>=0 && sa[l]>=0)nx[i]=std::max(nx[i],b[i]+sa[l]);}
            a.swap(nx);A().swap(f[u]);}f[v]=std::move(a);}
    return static_cast<U>(*std::max_element(f[t.root].begin(),f[t.root].end()));
}
} // namespace eez::daily
