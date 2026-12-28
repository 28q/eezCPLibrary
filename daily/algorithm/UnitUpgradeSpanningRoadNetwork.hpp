#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/UnitUpgradeSpanningRoadNetwork.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/UnitUpgradeSpanningRoadNetwork.hpp.html
#include "detail/TransportTree.hpp"
#include "../data-structure/UnionFind.hpp"
#include <bit>
#include <numeric>
#include <optional>
#include <utility>

namespace eez::daily {
struct UnitUpgradeSpanningRoadNetwork {
    struct Road{int u,v;std::int32_t price;std::uint32_t unit;};struct Plan{std::int64_t total;std::vector<int> edges;int discounted;std::uint32_t amount;};
    static std::optional<Plan> minimum(int n,std::span<const Road> e,std::uint32_t budget){
        using namespace transport_detail;check(n>=1);int m=size(e.size());std::vector<int> ids(m);std::iota(ids.begin(),ids.end(),0);
        for(auto x:e)check(0<=x.u&&x.u<n&&0<=x.v&&x.v<n&&x.u!=x.v&&x.unit!=0);
        std::sort(ids.begin(),ids.end(),[&](int a,int b){return e[a].price!=e[b].price?e[a].price<e[b].price:a<b;});
        UnionFind uf(n);std::vector<bool>used(m);std::vector<std::vector<std::pair<int,int>>>g(n);std::int64_t base=0;
        for(int i:ids)if(uf.merge(e[i].u,e[i].v)){base+=e[i].price;used[i]=true;g[e[i].u].emplace_back(e[i].v,i);g[e[i].v].emplace_back(e[i].u,i);}
        if(uf.component_count()!=1)return {};
        if(n==1)return Plan{0,{},-1,0};
        int h=int(std::bit_width(unsigned(n)));std::vector<std::vector<int>> up(h,std::vector<int>(n)),mx(h,std::vector<int>(n,-1));
        std::vector<int>depth(n),q{0};for(std::size_t j=0;j<q.size();++j){int u=q[j];for(auto[v,k]:g[u])if(v!=up[0][u]){up[0][v]=u;mx[0][v]=k;depth[v]=depth[u]+1;q.push_back(v);}}
        auto maxe=[&](int a,int b){return b<0||(a>=0&&e[a].price>=e[b].price)?a:b;};
        for(int j=1;j<h;++j)for(int v=0;v<n;++v){int u=up[j-1][v];up[j][v]=up[j-1][u];mx[j][v]=maxe(mx[j-1][v],mx[j-1][u]);}
        auto maxpath=[&](int a,int b){int out=-1;if(depth[a]<depth[b])std::swap(a,b);int diff=depth[a]-depth[b];
            for(int j=0;diff;++j,diff>>=1)if(diff&1){out=maxe(out,mx[j][a]);a=up[j][a];}
            if(a==b)return out;
            for(int j=h;j-->0;)if(up[j][a]!=up[j][b]){out=maxe(out,maxe(mx[j][a],mx[j][b]));a=up[j][a];b=up[j][b];}
            return maxe(out,maxe(mx[0][a],mx[0][b]));};
        Plan ans{std::numeric_limits<std::int64_t>::max(),{},-1,0};int remove=-1;
        for(int i=0;i<m;++i){int x=used[i]?i:maxpath(e[i].u,e[i].v);auto save=budget/e[i].unit;
            auto cost=base+e[i].price-e[x].price-save;if(cost<ans.total){ans.total=cost;ans.discounted=i;ans.amount=save;remove=x;}}
        used[remove]=false;used[ans.discounted]=true;for(int i=0;i<m;++i)if(used[i])ans.edges.push_back(i);
        return ans;
    }
};
} // namespace eez::daily
