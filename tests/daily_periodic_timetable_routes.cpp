#include "../daily/graph/PeriodicTimetableRoutes.hpp"
#include <cassert>
#include <random>
#include <sstream>

using namespace eez::daily;
using W=std::uint64_t;
static void sample(const char* text,int want) {
    std::istringstream in(text); int n,m,s,t;in>>n>>m>>s>>t;
    std::vector<PeriodicTripArc> arcs;
    while(m--) {
        int u,v;W trip,period;in>>u>>v>>trip>>period;
        arcs.push_back({u-1,v-1,0,period,trip});arcs.push_back({v-1,u-1,0,period,trip});
    }
    const auto a=PeriodicTimetableRoutes(n,arcs).earliest(s-1,t-1,0);
    assert((a?static_cast<int>(a->arrival):-1)==want);
}
int main() {
    std::mt19937 rng(197647);
    constexpr W H=160;
    for(int trial=0;trial<4300;++trial) {
        const int n=1+rng()%8,s=rng()%n,t=rng()%n;
        const W ready=rng()%18, deadline=rng()%90;
        std::vector<PeriodicTripArc> arcs;
        for(int m=rng()%30;m;--m) {
            PeriodicTripArc a{static_cast<int>(rng()%n),static_cast<int>(rng()%n),
                rng()%13,rng()%10,rng()%9};
            if(rng()%3==0)a.last=a.first+rng()%25;
            arcs.push_back(a);
        }
        std::vector<std::vector<int>> graph((H+1)*n),reverse(graph.size());
        auto link=[&](int u,int v){graph[u].push_back(v);reverse[v].push_back(u);};
        for(W x=0;x<H;++x)for(int v=0;v<n;++v)link(static_cast<int>(x*n+v),static_cast<int>((x+1)*n+v));
        for(const auto& a:arcs)for(W dep=a.first;dep<=H && (!a.last||dep<=*a.last);) {
            if(dep+a.duration<=H)link(static_cast<int>(dep*n+a.from),static_cast<int>((dep+a.duration)*n+a.to));
            if(!a.period)break;
            dep+=a.period;
        }
        auto reach=[&](const auto& g,int start) {
            std::vector<bool> seen(g.size());
            std::vector<int> q{start};seen[start]=true;
            for(std::size_t i=0;i<q.size();++i)for(int v:g[q[i]])if(!seen[v]){seen[v]=true;q.push_back(v);}
            return seen;
        };
        const auto f=reach(graph,static_cast<int>(ready*n+s));
        const auto b=reach(reverse,static_cast<int>(deadline*n+t));
        std::optional<W> min,max;
        for(W x=0;x<=H;++x) {
            if(!min&&f[x*n+t])min=x;
            if(b[x*n+s])max=x;
        }
        const PeriodicTimetableRoutes x(n,arcs);
        const auto ea=x.earliest(s,t,ready),ld=x.latest(s,t,deadline);
        assert(bool(ea)==bool(min)&&bool(ld)==bool(max));
        if(ea)assert(ea->arrival==*min);
        if(ld)assert(ld->departure==*max);
        for(auto a:{ea,ld})if(a) {
            int v=s;W now=a->departure;
            if(s!=t)assert(!a->rides.empty()&&a->departure==a->rides.front().departure);
            for(auto e:a->rides) {
                const auto p=arcs[e.arc_id];
                assert(p.from==v && e.departure>=now && e.departure>=p.first && (!p.last || e.departure<=*p.last));
                assert((p.period?(e.departure-p.first)%p.period==0:e.departure==p.first));
                assert(e.arrival==e.departure+p.duration);
                now=e.arrival;v=p.to;
            }
            assert(v==t&&a->arrival==now);
        }
        if(ea)assert(ea->departure>=ready);
        if(ld)assert(ld->arrival<=deadline);
    }
    sample("3 2 1 3 1 2 2 3 2 3 3 4",7);
    sample("3 2 3 1 1 2 2 3 2 3 3 4",5);
    sample("3 0 3 1",-1);
    sample("9 14 6 7 3 1 4 1 5 9 2 6 5 3 5 8 9 7 9 3 2 3 8 4 6 2 6 4 3 8 3 2 7 9 5 2 8 4 1 9 7 1 6 9 3 9 9 3 7 5 1 5 8 2 9 7 4 9 4 4",26);
    constexpr auto max=std::numeric_limits<W>::max();
    const std::vector<PeriodicTripArc> wide{ {0,1,max-2,2,0}, {1,2,max,0,0}, {0,2,max,1,1} };
    const PeriodicTimetableRoutes x(3,wide);
    assert(x.earliest(0,2,max-1)->arrival==max);
    assert(x.latest(0,2,max)->departure==max);
    assert(!x.latest(0,2,max-1));
    constexpr int n=120000;std::vector<PeriodicTripArc> line;
    for(int v=1;v<n;++v)line.push_back({v-1,v,0,1,1});
    const PeriodicTimetableRoutes big(n,line);
    assert(big.earliest(0,n-1,11)->arrival==n+10);
    assert(big.latest(0,n-1,n+8)->departure==9);
}
