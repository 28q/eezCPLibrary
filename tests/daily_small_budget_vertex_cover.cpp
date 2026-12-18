#include "../daily/graph/SmallBudgetVertexCover.hpp"
#include <cassert>
#include <bit>
#include <random>

using namespace eez::daily;
int main() {
    std::mt19937 rng(552860);
    for (int trial=0;trial<6100;++trial) {
        int n=rng()%13;
        std::vector<std::pair<int,int>> edges;
        for (int i=0,m=n?rng()%33:0;i<m;++i) {
            const int u=rng()%n,v=rng()%n;
            if (u!=v || trial%3==0) edges.emplace_back(u,v);
        }
        auto covers=[&](unsigned mask) {
            for (auto [u,v]:edges) if (!((mask>>u&1)||(mask>>v&1))) return false;
            return true;
        };
        int best=n;
        for (unsigned mask=0;mask<(1u<<n);++mask)
            if (std::popcount(mask)<best && covers(mask)) best=std::popcount(mask);
        for (int budget=0; budget<=n; ++budget) {
            const auto a=minimum_vertex_cover_with_budget(n,edges,budget);
            assert(bool(a)==(best<=budget));
            if (!a) continue;
            assert(static_cast<int>(a->size())==best);
            unsigned cover=0;
            for (int v:*a) { assert(v>=0 && v<n && !(cover>>v&1)); cover|=1u<<v; }
            assert(covers(cover));
        }
    }
    constexpr int n=155000;
    std::vector<std::pair<int,int>> edges;
    for (int v=3;v<n;++v) {
        edges.emplace_back(v,v%3); edges.emplace_back(v%3,v);
    }
    const auto a=minimum_vertex_cover_with_budget(n,edges,64);
    assert(a && (*a==std::vector{0,1,2}));
    assert(!minimum_vertex_cover_with_budget(n,edges,2));
    const std::vector<std::pair<int,int>> loop{ {0,0}, {0,0} };
    assert(minimum_vertex_cover_with_budget(1,loop,1)->size()==1);
}
