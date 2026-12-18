#include "../daily/graph/OfflineDynamicReachability.hpp"
#include <cassert>
#include <random>

using namespace eez::daily;
using Kind=ReachabilityQueryKind;
static std::uint64_t oracle(int n,const std::vector<DirectedArcLifetime>& arcs,TimedReachabilityQuery q) {
    std::vector<std::vector<int>> g(n);
    for(auto [u,v,l,r]:arcs) if(l<=q.time && q.time<r) g[u].push_back(v);
    auto bfs=[&](int s) {
        std::vector<bool> seen(n);
        std::vector<int> todo{s}; seen[s]=true;
        for(std::size_t i=0;i<todo.size();++i)
            for(int v:g[todo[i]]) if(!seen[v]) {seen[v]=true;todo.push_back(v);}
        return seen;
    };
    if(q.kind==Kind::pair) return bfs(q.from)[q.to];
    if(q.kind==Kind::from_count) {
        const auto s=bfs(q.from);
        return std::count(s.begin(),s.end(),true);
    }
    std::uint64_t answer=0;
    for(int s=0;s<n;++s) {
        const auto v=bfs(s);
        answer+=std::count(v.begin(),v.end(),true);
    }
    return answer;
}
int main() {
    std::mt19937 rng(125407);
    for(int trial=0;trial<3600;++trial) {
        const int n=trial%61==0?130:1+rng()%18;
        std::vector<DirectedArcLifetime> e;
        std::vector<TimedReachabilityQuery> query;
        for(int m=rng()%70;m;--m) {
            int u=rng()%n,v=rng()%n,l=static_cast<int>(rng()%24)-12,r=l+rng()%23;
            e.push_back({u,v,l,r});
            if(m%7==0)e.push_back({u,v,l,r});
        }
        for(int q=31;q;--q) {
            const long long t=static_cast<int>(rng()%42)-19;
            query.push_back({t,static_cast<Kind>(rng()%3),static_cast<int>(rng()%n),static_cast<int>(rng()%n)});
        }
        const auto got=offline_dynamic_reachability(n,e,query);
        for(std::size_t i=0;i<query.size();++i) assert(got[i]==oracle(n,e,query[i]));
    }
    constexpr int n=258;
    std::vector<DirectedArcLifetime> e;
    for (int v=1;v<n;++v) e.push_back({v-1,v,-999,999});
    e.push_back({n-1,0,12,15});
    const std::vector<TimedReachabilityQuery> q{ {12,Kind::total_pairs},{-1000,Kind::total_pairs},
        {1000,Kind::total_pairs},{15,Kind::total_pairs},{12,Kind::pair,256,17},{15,Kind::pair,256,17} };
    const auto got=offline_dynamic_reachability(n,e,q);
    assert((got==std::vector<std::uint64_t>{n*n,n,n,n*(n+1)/2,1,0}));
    const auto lo=std::numeric_limits<long long>::min(), hi=std::numeric_limits<long long>::max();
    const std::vector<DirectedArcLifetime> wide{ {0,1,lo,hi} };
    const std::vector<TimedReachabilityQuery> bounds{ {hi,Kind::from_count,0},{lo,Kind::pair,0,1} };
    assert((offline_dynamic_reachability(2,wide,bounds)==std::vector<std::uint64_t>{1,1}));
    assert((offline_dynamic_reachability(0,{},std::vector<TimedReachabilityQuery>{ {0,Kind::total_pairs} })
            ==std::vector<std::uint64_t>{0}));
}
