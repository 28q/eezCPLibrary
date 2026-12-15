#include "../fast/dp/LaminarDAG.hpp"
#include <cassert>
#include <random>

using eez::fast::LaminarDAG;
using I = LaminarDAG<>::Weight;
using Span = std::pair<int, int>;

template<bool Longest>
void verify() {
    std::mt19937 rng(89163);
    auto test=[&](int n, const std::vector<Span>& j) {
        LaminarDAG<Longest> p(n,j);
        std::vector<std::optional<I>> units(n-1,0),jump(j.size());
        for(int t=0;t<45;++t) {
            std::optional<I> w;
            if(rng()%4)w=I(rng()%31)-15;
            if(n>1 && (j.empty() || rng()%2)) {
                int v=rng()%(n-1); units[v]=w;p.set_unit(v,w);
            } else if(!j.empty()) {
                int i=rng()%j.size();jump[i]=w;p.set_shortcut(i,w);
            }
            for(int u=0;u<n;++u) {
                std::vector<std::optional<I>> dp(n);
                dp[u]=0;
                auto relax=[&](int a,int b,std::optional<I> value) {
                    if(!value || !dp[a])return;
                    const I z=*dp[a]+*value;
                    if(!dp[b] || (Longest?z>*dp[b]:z<*dp[b])) dp[b]=z;
                };
                for(int v=u;v<n;++v) {
                    if(v+1<n)relax(v,v+1,units[v]);
                    for(std::size_t i=0;i<j.size();++i)if(j[i].first==v)relax(v,j[i].second,jump[i]);
                }
                for(int v=0;v<n;++v) assert(p.path(u,v)==dp[v]);
            }
        }
    };
    test(1,{});
    test(6,{{0,2},{2,4},{3,4},{3,4},{1,2},{2,3},{0,4},{4,5}});
    test(7,{{0,6},{1,6},{2,6},{3,6},{4,6},{5,6}});
    test(7,{{0,1},{0,2},{0,3},{0,4},{0,5},{0,6}});
    for(int a=0;a<550;++a) {
        const int n=1+rng()%19;
        std::vector<Span> claims;
        for(int i=0;i<80;++i) {
            int l=rng()%n,r=rng()%n;
            if(l>r)std::swap(l,r);
            if(l==r)continue;
            bool ok=true;
            for(auto [x,y]:claims)
                if((l<x && x<r && r<y)||(x<l && l<y && y<r))ok=false;
            if(ok)claims.emplace_back(l,r);
        }
        test(n,claims);
    }
}


int main() {
    verify<false>();
    verify<true>();

    auto rejects = [](auto f) {
        try { f(); } catch (const std::logic_error&) { return; }
        assert(false);
    };
    rejects([] { LaminarDAG<> p(0, {}); });
    rejects([] { LaminarDAG<> p(5, {{0, 3}, {2, 4}}); });
    rejects([] { LaminarDAG<> p(5, {{0, 5}}); });
    rejects([] { LaminarDAG<> p(5, {{2, 2}}); });
    rejects([] { LaminarDAG<> p(std::numeric_limits<int>::max(), {}); });

    LaminarDAG<> p(2, {{0, 1}, {0, 1}});
    rejects([&] { p.set_unit(-1, 0); });
    rejects([&] { p.set_shortcut(2, 0); });
    rejects([&] { p.path(0, 2); });
    rejects([&] { p.set_shortcut(0, std::numeric_limits<I>::min()); });
    rejects([&] { p.set_unit(0, std::numeric_limits<I>::max()); });
    const auto w = p.weight_limit();
    p.set_unit(0, w);
    p.set_shortcut(0, -w);
    p.set_shortcut(1, -w);
    assert(p.path(0, 1) == -w);
    p.set_shortcut(0, std::nullopt);
    assert(p.path(0, 1) == -w);
    p.set_shortcut(1, std::nullopt);
    assert(p.path(0, 1) == w);
    p.set_unit(0, std::nullopt);
    assert(!p.path(0, 1));
    assert(p.path(0, 0) == 0);

    LaminarDAG<true> q(6, {{0, 5}, {0, 4}, {3, 4}});
    const auto bound = q.weight_limit();
    for (int u = 0; u < 5; ++u) q.set_unit(u, bound);
    q.set_shortcut(0, bound);
    q.set_shortcut(1, -bound);
    q.set_shortcut(2, -bound);
    assert(q.path(0, 5) == 5 * bound);
    assert(q.path(1, 4) == 3 * bound);
    for (int u = 0; u < 5; ++u) q.set_unit(u, -bound);
    assert(q.path(0, 5) == bound && q.path(1, 4) == -3 * bound);

    constexpr int n = 110000;
    std::vector<Span> comb;
    for (int i = 2; i < n; ++i) comb.emplace_back(0, i);
    LaminarDAG<> deep(n, comb);
    deep.set_shortcut(n - 3, -49);
    deep.set_unit(1, std::nullopt);
    assert(deep.path(0, n - 1) == -49);
    assert(!deep.path(1, n - 1));
    assert(deep.path(2, n - 1) == 0);
}
