#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ProportionalTeamMergeWinCounts.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/ProportionalTeamMergeWinCounts.hpp.html
#include "detail/TransportTree.hpp"
#include "../data-structure/UnionFind.hpp"
#include <numeric>
#include <utility>

namespace eez::daily {
inline std::vector<std::uint32_t> proportional_team_merge_win_counts(int n,const std::vector<std::pair<int,int>>& matches){
    using namespace transport_detail;constexpr U mod=998244353;check(n>=0 && U(n)<mod);UnionFind uf(n);std::vector<U> inv(static_cast<std::size_t>(n)+1);if(n)inv[1]=1;for(int j=2;j<=n;++j)inv[j]=(mod-mod/U(j))*inv[mod%j]%mod;
    std::vector<int> node(n),weight(n,1),parent(n,-1);std::iota(node.begin(),node.end(),0);std::vector<U> value(n);
    for(auto[a,b]:matches){check(a>=0 && a<n && b>=0 && b<n);int x=uf.leader(a),y=uf.leader(b);check(x!=y);int left=node[x],right=node[y],size_new=weight[left]+weight[right],z=size(weight.size());
        parent[left]=parent[right]=z;value[left]=U(weight[left])*inv[size_new]%mod;value[right]=U(weight[right])*inv[size_new]%mod;
        uf.merge(x,y);node[uf.leader(x)]=z;parent.push_back(-1);weight.push_back(size_new);value.push_back(0);}
    for(std::size_t i=value.size();i-->0;)if(parent[i]>=0)value[i]=(value[i]+value[parent[i]])%mod;
    return std::vector<std::uint32_t>(value.begin(),value.begin()+n);
}
} // namespace eez::daily
