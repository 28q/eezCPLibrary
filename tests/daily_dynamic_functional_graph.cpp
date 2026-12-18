#include "../daily/graph/DynamicFunctionalGraph.hpp"
#include <cassert>
#include <random>

using namespace eez::daily;
using UInt=std::uint64_t;
static void check(DynamicFunctionalGraph& g,const std::vector<int>& next,int s,UInt k) {
    std::vector<int> first(next.size(),-1), walk;
    int v=s;
    while (first[v]<0) {
        first[v]=static_cast<int>(walk.size());
        walk.push_back(v); v=next[v];
    }
    const int tail=first[v],cycle=static_cast<int>(walk.size())-tail;
    assert(g.next(s)==next[s]);
    auto a=g.orbit(s);
    assert(a.entry==v && a.tail_length==tail && a.cycle_length==cycle);
    const UInt request=k;
    if (k>=walk.size()) k=tail+(k-tail)%cycle;
    assert(g.jump(s,request)==walk[k]);
}
int main() {
    const auto max=std::numeric_limits<UInt>::max();
    for (int n=1;n<=4;++n) {
        int ways=1;
        for (int i=0;i<n;++i) ways*=n;
        for(int state=0;state<ways;++state) {
            int j=state;
            std::vector<int> initial(n);
            for(int i=0;i<n;++i) {initial[i]=j%n;j/=n;}
            for(int u=0;u<n;++u)for(int v=0;v<n;++v) {
                DynamicFunctionalGraph g(initial);
                auto f=initial;f[u]=v;
                g.set_next(u,v);
                for(int s=0;s<n;++s) {
                    check(g,f,s,max);
                    check(g,f,s,0);
                    check(g,f,s,n);
                }
            }
        }
    }
    std::mt19937_64 rng(7552853);
    for(int trial=0;trial<3800;++trial) {
        int n=1+rng()%95;
        std::vector<int> f(n);
        for(auto& v:f)v=rng()%n;
        DynamicFunctionalGraph g(f);
        for(int q=0;q<70;++q) {
            int u=rng()%n,v=rng()%n;
            if(rng()%3) {g.set_next(u,v);f[u]=v;}
            const int s=q%4?static_cast<int>(rng()%n):u;
            auto k=q%2?rng():rng()%(n+1);
            const auto d=g.orbit(s);
            if(k&1) {
                // Check the actual huge jump before the oracle's modular reduction.
                const auto remainder=k<static_cast<UInt>(d.tail_length)?k:
                    d.tail_length+(k-d.tail_length)%d.cycle_length;
                assert(g.jump(s,k)==g.jump(s,remainder));
            }
            check(g,f,s,k);
        }
    }
    constexpr int n=190000;
    std::vector<int> f(n);
    for(int i=0;i<n;++i)f[i]=(i+1)%n;
    DynamicFunctionalGraph ring(f);
    assert(ring.orbit(0).cycle_length==n && ring.jump(0,max)==static_cast<int>(max%n));
    for(int i=0;i<1700;++i) {
        ring.set_next(i,i);
        assert(ring.jump(n-1,max)==i);
        assert(ring.orbit(i+1).tail_length==n-1);
        ring.set_next(i,i+1);
    }
    assert(ring.orbit(0).tail_length==0 && ring.orbit(0).cycle_length==n);
}
