#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/FirstVisitWeightedTreeService.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/FirstVisitWeightedTreeService.hpp.html
#include "detail/TransportTree.hpp"

namespace eez::daily {
struct FirstVisitWeightedTreeService {
    using U=std::uint64_t;struct Result{U time,cost;};
    static Result minimum(std::span<const int> p,std::span<const std::uint32_t> rate,bool return_to_root){
        using namespace transport_detail;Tree t(p);check(p.size()==rate.size()&&t.n<=200000);for(auto x:rate)check(x<=100000000);
        std::vector<U> weight(rate.begin(),rate.end()),size(t.n,1),closed(t.n),open(t.n);std::vector<int> height(t.n);
        for(auto it=t.order.rbegin();it!=t.order.rend();++it){int v=*it;auto& children=t.child[v];
            std::sort(children.begin(),children.end(),[&](int a,int b){U left=size[a]*weight[b],right=size[b]*weight[a];return left!=right?left<right:a<b;});
            U time=0;for(int c:children){closed[v]+=closed[c]+(time+1)*weight[c];time+=2*size[c];size[v]+=size[c];weight[v]+=weight[c];height[v]=std::max(height[v],height[c]+1);}
            if(children.empty())continue;
            U tail_time=0,tail_weight=0;open[v]=std::numeric_limits<U>::max();
            for(auto jt=children.rbegin();jt!=children.rend();++jt){int c=*jt;if(height[c]+1==height[v]){
                    U cost=closed[v]-closed[c]-(2*size[c])*tail_weight+tail_time*weight[c]+open[c];open[v]=std::min(open[v],cost);}
                tail_time+=2*size[c];tail_weight+=weight[c];}}
        int r=t.root;return {2*(size[r]-1)-(return_to_root?0:height[r]),return_to_root?closed[r]:open[r]};
    }
};
} // namespace eez::daily
