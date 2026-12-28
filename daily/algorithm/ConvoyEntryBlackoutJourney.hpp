#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ConvoyEntryBlackoutJourney.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/ConvoyEntryBlackoutJourney.hpp.html
#include "detail/TransportTree.hpp"
#include <queue>
#include <optional>
#include <functional>
#include <utility>

namespace eez::daily {
struct ConvoyEntryBlackoutJourney {
    struct Road{int u,v;std::uint32_t minutes;};
    static std::optional<std::uint64_t> elapsed(int n,const std::vector<Road>& roads,const std::vector<int>& convoy,
                                                 int s,int t,std::uint32_t start){
        using transport_detail::check;using U=std::uint64_t;auto legal=[n](int u){return 0<=u&&u<n;};check(legal(s)&&legal(t));
        int m=transport_detail::size(roads.size());std::vector<std::vector<std::pair<int,int>>> g(n);
        for(int i=0;i<m;++i){auto [u,v,w]=roads[i];check(legal(u)&&legal(v)&&u!=v&&w);g[u].emplace_back(v,i);g[v].emplace_back(u,i);}
        const U inf=std::numeric_limits<U>::max();std::vector<U> began(m,inf),d(n,inf);U clock=0;
        int a=-1,b=-1;
        for(int id:convoy){check(id>=0&&id<m&&began[id]==inf);auto [u,v,w]=roads[id];
            if(a<0){a=u;b=v;}else{int nexta=-1,nextb=-1;
                if(a==u||b==u)nexta=v;
                if(a==v||b==v)nextb=u;
                check(nexta>=0||nextb>=0);a=nexta>=0?nexta:nextb;b=nextb>=0?nextb:a;}
            began[id]=clock;clock+=w;
        }
        using Item=std::pair<U,int>;std::priority_queue<Item,std::vector<Item>,std::greater<Item>> q;
        d[s]=start;q.emplace(start,s);
        while(!q.empty()){auto [time,u]=q.top();q.pop();if(time!=d[u])continue;if(u==t)return time-start;
            for(auto [v,id]:g[u]){U w=roads[id].minutes,x=time;
                if(began[id]<=x && x-began[id]<w)x=began[id]+w;
                if(w<=inf-x&&x+w<d[v]){d[v]=x+w;q.emplace(d[v],v);}
            }}
        return std::nullopt;
    }
};
} // namespace eez::daily
