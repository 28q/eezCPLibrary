#include "../fast/graph/IntervalMSF.hpp"
#include <bit>
#include <cassert>
#include <climits>
#include <numeric>
#include <random>
#include <tuple>

using namespace eez::fast::interval_msf;
static void exhaustive(int n,int times,const std::vector<Edge>& e) {
    const auto a = solve(n,times,e);
    assert(int(a.at.size()) == times && a.active.size() == e.size());
    std::vector<int> ids(e.size());
    std::iota(ids.begin(),ids.end(),0);
    std::sort(ids.begin(),ids.end(),[&](int i,int j){
        return std::tie(e[i].weight,i) < std::tie(e[j].weight,j);
    });
    std::vector<std::vector<std::pair<int,int>>> runs(e.size());
    for (int t = 0; t < times; ++t) {
        unsigned live = 0, best = 0;
        std::tuple<int,__int128_t,unsigned> key{0,0,~0u};
        for (unsigned i = 0; i < ids.size(); ++i)
            if (e[ids[i]].l <= t && t < e[ids[i]].r) live |= 1u<<i;
        for (unsigned set = live;;set = (set-1)&live) {
            std::vector<int> label(n);
            std::iota(label.begin(),label.end(),0);
            bool forest = true;
            __int128_t sum = 0;
            unsigned ordinal = 0;
            for (unsigned i = 0; i < ids.size(); ++i) if (set>>i&1u) {
                const auto edge = e[ids[i]];
                int x = label[edge.u], y = label[edge.v];
                if (x == y) { forest = false; break; }
                for (int& z : label) if (z == x) z = y;
                sum += edge.weight;
                ordinal |= 1u<<(ids.size()-i-1);
            }
            if (forest) {
                const auto k = std::tuple{-std::popcount(set),sum,~ordinal};
                if (k < key) {key = k; best = set;}
            }
            if (!set) break;
        }
        assert(a.at[t].components == n+std::get<0>(key) && a.at[t].weight == std::get<1>(key));
        for (unsigned i = 0; i < ids.size(); ++i) if (best>>i&1u) {
            auto& run = runs[ids[i]];
            if (!run.empty() && run.back().second == t) ++run.back().second;
            else run.emplace_back(t,t+1);
        }
    }
    assert(runs == a.active);
}

template<class Error,class F> static void rejects(F f) {
    try { f(); } catch (const Error&) { return; }
    assert(false);
}

int main() {
    exhaustive(0,0,{});
    exhaustive(0,6,{});
    exhaustive(2,0,{{0,1,LLONG_MIN,0,0}});
    exhaustive(4,3,{{0,1,LLONG_MIN,0,3},{1,2,LLONG_MIN,0,3},{2,3,LLONG_MAX,0,3}});
    exhaustive(3,3,{{0,1,3,0,3},{0,2,1,1,2},{2,1,1,1,2}});
    std::mt19937 rng(9919);
    for (int it = 0; it < 2200; ++it) {
        int n = int(rng()%6)+1, m = int(rng()%10), t = int(rng()%8);
        std::vector<Edge> e;
        for (int i = 0; i < m; ++i) {
            int a = int(rng()%(t+1)), b = int(rng()%(t+1));
            if (a > b) std::swap(a,b);
            e.push_back({int(rng()%n),int(rng()%n),int(rng()%9)-4,a,b});
        }
        exhaustive(n,t,e);
    }
    std::vector<Edge> skew;
    for (int i = 1; i < 50000; ++i) skew.push_back({i-1,i,i,i%3,100000-i%3});
    auto a = solve(50000,100000,skew);
    assert(a.at.front().components > 1 && a.at.back().components > 1);
    assert(a.at[50000].components == 1 && a.at[50000].weight == 49999LL*50000/2);
    for (std::size_t i = 0; i < skew.size(); ++i) {
        assert(a.active[i].size() == 1);
        assert(a.active[i][0] == std::make_pair(skew[i].l,skew[i].r));
    }
    rejects<std::invalid_argument>([]{solve(-1,0,{});});
    rejects<std::invalid_argument>([]{solve(0,-1,{});});
    rejects<std::out_of_range>([]{solve(2,1,{{0,2,1,0,1}});});
    rejects<std::out_of_range>([]{solve(2,1,{{0,1,1,-1,1}});});
    rejects<std::out_of_range>([]{solve(2,1,{{0,1,1,1,0}});});
    rejects<std::out_of_range>([]{solve(2,1,{{0,1,1,0,2}});});
}
