#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/HomecomingFirstVisitPrizes.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/HomecomingFirstVisitPrizes.hpp.html
#include "detail/TransportTree.hpp"
#include <functional>
#include <queue>
#include <tuple>
#include <utility>

namespace eez::daily {
struct HomecomingRoad{int a,b;std::uint32_t time;};
struct HomecomingTour{std::uint64_t score;std::vector<int> walk;};
inline HomecomingTour homecoming_first_visit_prizes(const std::vector<std::uint32_t>& prize,const std::vector<HomecomingRoad>& roads,int depot,std::uint32_t budget){
    using namespace transport_detail;int n=size(prize.size());check(depot>=0 && depot<n);using P=std::pair<int,std::uint32_t>;
    std::vector<std::vector<P>> g(n);for(auto[a,b,t]:roads){check(a>=0 && a<n && b>=0 && b<n && t>0);g[a].emplace_back(b,t);g[b].emplace_back(a,t);}
    std::vector<U> back(n,std::numeric_limits<U>::max());using Q=std::pair<U,int>;std::priority_queue<Q,std::vector<Q>,std::greater<Q>> q;
    back[depot]=0;q.emplace(0,depot);while(!q.empty()){auto[d,v]=q.top();q.pop();if(d!=back[v])continue;
        for(auto[u,t]:g[v])if(d+t<back[u]){back[u]=d+t;q.emplace(d+t,u);}}
    struct Frame{int v;std::uint32_t rem;std::size_t next;};std::vector<Frame> st{{depot,budget,0}};
    std::vector<U> visits(n);visits[depot]=1;U score=prize[depot];HomecomingTour ans{score,{depot}};
    while(!st.empty()){auto& f=st.back();if(f.next==0 && f.v==depot && score>ans.score){ans.score=score;ans.walk.clear();for(const auto& z:st)ans.walk.push_back(z.v);}
        if(f.next==g[f.v].size()){int v=f.v;st.pop_back();if(--visits[v]==0)score-=prize[v];continue;}
        auto[u,w]=g[f.v][f.next++];if(w>f.rem || back[u]>f.rem-w)continue;
        auto rem=f.rem-w;if(visits[u]++==0)score+=prize[u];st.push_back({u,rem,0});
    }return ans;
}
} // namespace eez::daily
