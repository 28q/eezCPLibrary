#include "../daily/graph/DirectedWalkPeriod.hpp"
#include <cassert>
#include <random>

using namespace eez::daily;
using W=std::uint64_t;
int main() {
    std::mt19937 rng(340116);
    for(int trial=0;trial<5300;++trial) {
        const int n=1+rng()%8;
        std::vector<WalkPeriodArc> arcs;
        std::vector<std::vector<std::pair<int,int>>> graph(n);
        for(int m=rng()%24;m;--m) {
            int u=rng()%n,v=rng()%n,w=rng()%9;
            arcs.push_back({u,v,static_cast<W>(w)});graph[u].emplace_back(v,w);
        }
        DirectedWalkPeriod a(n,arcs);
        std::vector<std::vector<bool>> reach(n,std::vector<bool>(n));
        for(int s=0;s<n;++s) {
            std::vector<int> q{s};reach[s][s]=true;
            for(std::size_t i=0;i<q.size();++i) for(auto [v,w]:graph[q[i]])if(!reach[s][v]) {
                reach[s][v]=true;q.push_back(v);
            }
        }
        std::vector<W> cycle_gcd(n);
        for(int s=0;s<n;++s) {
            auto dfs=[&](auto&& self,int v,unsigned seen,W length)->void {
                for(auto [u,w]:graph[v]) {
                    if(u==s)cycle_gcd[s]=std::gcd(cycle_gcd[s],length+w);
                    else if(!(seen>>u&1))self(self,u,seen|(1u<<u),length+w);
                }
            };
            dfs(dfs,s,1u<<s,0);
        }
        for(int s=0;s<n;++s) {
            W gcd=0;
            for(int v=0;v<n;++v)if(reach[s][v]&&reach[v][s])gcd=std::gcd(gcd,cycle_gcd[v]);
            assert(a.period(s)==gcd);
            constexpr int bound=72;
            std::vector<std::vector<bool>> seen(n,std::vector<bool>(bound+1));
            seen[s][0]=true;
            std::vector<std::pair<int,int>> q{ {s,0} };
            for(std::size_t i=0;i<q.size();++i) {
                const auto [u,d]=q[i];
                for(auto [v,w]:graph[u])if(d+w<=bound&&!seen[v][d+w]) {
                    seen[v][d+w]=true;q.emplace_back(v,d+w);
                }
            }
            for(int v=0;v<n;++v) {
                const auto c=a.congruence(s,v);
                assert(bool(c)==(reach[s][v]&&reach[v][s]));
                if(!c)continue;
                assert(c->period==gcd);
                bool some=false;
                for(int i=0;i<=bound;++i)if(seen[v][i]){some=true;assert(c->allows(i));}
                assert(some);
            }
        }
    }
    const std::vector<WalkPeriodArc> example{ {0,1,3},{1,0,3},{0,0,10} };
    const auto z=DirectedWalkPeriod(2,example).congruence(0,1);
    assert(z->period==2&&z->residue==1&&z->allows(1)&&!z->allows(2));
    constexpr int n=170000;
    std::vector<WalkPeriodArc> ring;
    for(int v=0;v<n;++v)ring.push_back({v,(v+1)%n,3});
    const DirectedWalkPeriod big(n,ring);
    assert(big.period(0)==3*n && big.congruence(n-1,1)->residue==6);
    const W max=std::numeric_limits<W>::max();
    const std::vector<WalkPeriodArc> wide{ {0,1,max},{1,0,0},{2,2,max} };
    const DirectedWalkPeriod b(3,wide);
    assert(b.period(0)==max&&b.period(2)==max&&b.congruence(0,1)->residue==0);
    assert(!b.congruence(0,2));
}
