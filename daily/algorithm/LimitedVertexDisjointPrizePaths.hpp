#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/LimitedVertexDisjointPrizePaths.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/LimitedVertexDisjointPrizePaths.hpp.html
#include "detail/TransportTree.hpp"
#include <array>

namespace eez::daily {
struct LimitedVertexDisjointPrizePaths {
    static std::int64_t solve(std::span<const int> p,std::span<const std::int32_t> value,int k){
        using namespace transport_detail;Tree t(p);check(p.size()==value.size()&&k>=0);k=std::min(k,t.n);if(!k)return 0;
        using S=std::int64_t;using Row=std::array<S,4>;using Tab=std::vector<Row>;
        constexpr S no=std::numeric_limits<S>::min();const Row empty{no,no,no,no};std::vector<Tab> dp(t.n);
        for(auto i=t.order.rbegin();i!=t.order.rend();++i){int u=*i;Tab a(2,empty);a[0][0]=0;a[1][1]=value[u];
            for(int v:t.child[u]){auto b=std::move(dp[v]);Tab f(std::min(std::size_t(k)+1,a.size()+b.size()-1),empty);
                for(std::size_t x=0;x<a.size();++x)for(int h=0;h<4;++h)if(a[x][h]!=no)
                    for(std::size_t y=0;y<b.size();++y)for(int j=0;j<4;++j)if(b[y][j]!=no){
                        auto count=x+y;S z=a[x][h]+b[y][j];
                        if(count<f.size())f[count][h]=std::max(f[count][h],z);
                        if(h>0&&h<3&&j>0&&j<3&&count-1<f.size())f[count-1][h+1]=std::max(f[count-1][h+1],z);}
                a=std::move(f);}dp[u]=std::move(a);}
        S best=0;for(const auto &r:dp[t.root])best=std::max(best,*std::max_element(r.begin(),r.end()));return best;
    }
};
} // namespace eez::daily
