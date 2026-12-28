#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/RootPathOneOmissionGcd.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/RootPathOneOmissionGcd.hpp.html
#include "detail/TransportTree.hpp"
#include <numeric>

namespace eez::daily {
struct RootPathOneOmissionGcd {
    using U=std::uint32_t;
    static std::vector<U> maximum(const std::vector<int>&p,const std::vector<U>&a){
        transport_detail::Tree t(p);transport_detail::check(a.size()==p.size());for(U x:a)transport_detail::check(x>0);
        U root=a[t.root];std::vector<U>d,ans(t.n);
        for(U k=1;k<=root/k;++k)if(root%k==0){d.push_back(k);if(k!=root/k)d.push_back(root/k);}
        for(int v:t.order)if(v!=t.root)ans[v]=std::gcd(ans[p[v]],a[v]);
        std::vector<unsigned char> bad(t.n);
        for(U k:d)for(int v:t.order){int x=(v==t.root?0:bad[p[v]])+(a[v]%k!=0);bad[v]=static_cast<unsigned char>(std::min(x,2));if(x<=1)ans[v]=std::max(ans[v],k);}
        return ans;
    }
};
} // namespace eez::daily
