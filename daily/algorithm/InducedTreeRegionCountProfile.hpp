#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/InducedTreeRegionCountProfile.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/InducedTreeRegionCountProfile.hpp.html
#include "detail/TransportTree.hpp"
#include <array>

namespace eez::daily {
inline std::vector<std::uint32_t> induced_tree_region_count_profile(const std::vector<int>& p,std::uint32_t mod){
    using namespace transport_detail;Tree t(p);check(mod>0);using Pair=std::array<U,2>;
    std::vector<std::vector<Pair>> dp(t.n);
    for(auto it=t.order.rbegin();it!=t.order.rend();++it){int v=*it;dp[v]={{1%mod,0},{0,1%mod}};
        for(int u:t.child[v]){auto& a=dp[v];auto& b=dp[u];std::vector<Pair> nx(a.size()+b.size()-1);
            for(std::size_t i=0;i<a.size();++i)for(std::size_t j=0;j<b.size();++j)for(int left=0;left<2;++left)for(int right=0;right<2;++right){
                if(!a[i][left] || !b[j][right])continue;
                auto& z=nx[i+j-(left&&right)][left];z=(z+a[i][left]*b[j][right])%mod;}
            a.swap(nx);std::vector<Pair>().swap(b);
        }
    }
    std::vector<std::uint32_t> ans;
    for(const auto& a:dp[t.root])ans.push_back(static_cast<std::uint32_t>((a[0]+a[1])%mod));
    return ans;
}
} // namespace eez::daily
