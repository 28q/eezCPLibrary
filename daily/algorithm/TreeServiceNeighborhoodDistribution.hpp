#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/TreeServiceNeighborhoodDistribution.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/TreeServiceNeighborhoodDistribution.hpp.html
#include "detail/TransportTree.hpp"
#include <array>

namespace eez::daily {
struct TreeServiceNeighborhoodDistribution {
    static std::vector<std::uint32_t> solve(std::span<const int> p,std::uint32_t mod=1000000007){
        using namespace transport_detail;Tree t(p);check(mod>0);using Row=std::array<std::uint32_t,3>;using Tab=std::vector<Row>;
        std::vector<Tab> dp(t.n);for(auto i=t.order.rbegin();i!=t.order.rend();++i){int u=*i;Tab a(2);a[0][0]=a[1][2]=1%mod;
            for(int v:t.child[u]){auto b=std::move(dp[v]);Tab f(a.size()+b.size()-1);
                for(std::size_t x=0;x<a.size();++x)for(int h=0;h<3;++h)if(a[x][h])
                    for(std::size_t y=0;y<b.size();++y)for(int j=0;j<3;++j)if(b[y][j]){
                        int plus=(h==2&&j==0)||(j==2&&h==0),next=h==0&&j==2?1:h;
                        auto &target=f[x+y+plus][next];target=static_cast<std::uint32_t>((target+U(a[x][h])*b[y][j])%mod);}
                a=std::move(f);}
            dp[u]=std::move(a);}
        std::vector<std::uint32_t> out;for(auto r:dp[t.root])out.push_back(static_cast<std::uint32_t>((U(r[0])+r[1]+r[2])%mod));return out;
    }
};
} // namespace eez::daily
