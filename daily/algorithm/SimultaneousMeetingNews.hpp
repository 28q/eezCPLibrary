#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/SimultaneousMeetingNews.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/SimultaneousMeetingNews.hpp.html
#include "detail/TransportTree.hpp"
#include <optional>
#include <queue>

namespace eez::daily {
struct NewsMeeting{int a,b;std::uint64_t time;};
inline std::vector<std::optional<std::uint64_t>> meeting_news(int n,std::span<const NewsMeeting>events,std::span<const int>initial){
    using namespace transport_detail;check(n>=0);std::vector<NewsMeeting> e(events.begin(),events.end());size(e.size());
    for(auto w:e)check(w.a>=0&&w.a<n&&w.b>=0&&w.b<n);
    std::sort(e.begin(),e.end(),[](auto a,auto b){return a.time<b.time;});
    std::vector<std::optional<U>>d(n);for(int u:initial){check(u>=0&&u<n);d[u]=0;}
    std::vector<std::vector<int>>g(n);std::vector<int>stamp(n,-1);
    for(int l=0,r=0;l<int(e.size());l=r){while(r<int(e.size())&&e[r].time==e[l].time)++r;
        std::vector<int>touched;for(int i=l;i<r;++i){auto [u,v,time]=e[i];(void)time;
            for(int x:{u,v})if(stamp[x]!=l){stamp[x]=l;touched.push_back(x);}
            g[u].push_back(v);g[v].push_back(u);}
        std::queue<int>q;for(int u:touched)if(d[u])q.push(u);
        while(!q.empty()){int u=q.front();q.pop();for(int v:g[u])if(!d[v]){d[v]=e[l].time;q.push(v);}}
        for(int u:touched)g[u].clear();}
    return d;
}
} // namespace eez::daily
