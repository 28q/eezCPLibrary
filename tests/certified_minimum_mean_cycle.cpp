#include "../daily/graph/CertifiedMinimumMeanCycle.hpp"
#include <cassert>
#include <functional>
#include <iostream>
#include <random>

using namespace eez::daily;
using W = __int128;

int main() {
    std::mt19937 rng(913762);
    std::size_t brute_cycles = 0, inequalities = 0, acyclic = 0;
    for (int t = 0; t < 7000; ++t) {
        int n = rng() % 8, m = rng() % 20;
        std::vector<MeanCycleEdge> es;
        const std::int64_t big[] = {INT64_MIN, INT64_MAX, 0, INT64_MIN+1, INT64_MAX-1};
        for (int i = 0; n && i < m; ++i) {
            int u = rng() % n, v = rng() % n;
            if (t % 11 == 0 && u >= v) continue;
            es.push_back({u, v, t % 5 == 0 ? big[rng()%5] : int(rng()%17)-8});
        }
        std::optional<std::pair<W,int>> brute;
        for (int s = 0; s < n; ++s) {
            const auto dfs = [&](auto&& self, int u, unsigned mask, W sum, int k) -> void {
                for (auto e : es) if (e.from == u) {
                    if (e.to == s) {
                        ++brute_cycles;
                        W candidate = sum + e.weight;
                        if (!brute || candidate * brute->second < brute->first * (k+1))
                            brute = {candidate,k+1};
                    } else if (e.to > s && !(mask >> e.to & 1))
                        self(self, e.to, mask | (1u << e.to), sum + e.weight, k+1);
                }
            };
            dfs(dfs, s, 1u << s, 0, 0);
        }
        auto got = certified_minimum_mean_cycle(n, es);
        assert(bool(got) == bool(brute));
        if (!got) { ++acyclic; continue; }
        auto [p,q,cycle,h] = *got;
        assert(q > 0 && p*brute->second == brute->first*q);
        assert(std::gcd(static_cast<int>(p % q),q)==1);
        assert(!cycle.empty() && h.size() == static_cast<std::size_t>(n));
        W weight = 0;
        std::vector<bool> used(n);
        for (std::size_t i = 0; i < cycle.size(); ++i) {
            const auto e = es.at(cycle[i]);
            assert(e.to == es.at(cycle[(i+1)%cycle.size()]).from && !used[e.from]);
            used[e.from] = true;
            weight += e.weight;
        }
        assert(weight*q == p*static_cast<W>(cycle.size()));
        for (auto e : es) {
            assert(h[e.to] <= h[e.from] + W(q)*e.weight-p);
            ++inequalities;
        }
    }

    bool caught = false;
    try { (void)certified_minimum_mean_cycle(2, std::vector<MeanCycleEdge>{ {0,1,0},{1,0,1} }, 0); }
    catch (const std::length_error&) { caught = true; }
    assert(caught);
    caught = false;
    try { (void)certified_minimum_mean_cycle(1, std::vector<MeanCycleEdge>{ {1,0,0} }); }
    catch (const std::out_of_range&) { caught = true; }
    assert(caught);
    const int n = 240000;
    std::vector<MeanCycleEdge> chain;
    for (int i = 1; i < n; ++i) chain.push_back({i-1,i,INT64_MIN});
    chain.push_back({n-1,n-1,INT64_MAX});
    auto z = certified_minimum_mean_cycle(n, chain, 0);
    assert(z && z->numerator == INT64_MAX && z->denominator == 1 && z->cycle == std::vector<int>{n-1});
    assert(z->potential.back() == W(n-1)*(W(INT64_MIN)-INT64_MAX));
    for (int i = 0; i < n; ++i) chain[i] = {i,(i+1)%n,INT64_MIN};
    z = certified_minimum_mean_cycle(n, chain, 0);
    assert(z && z->numerator == INT64_MIN && z->cycle.size() == chain.size());
    std::cout << brute_cycles << " brute cycles, " << inequalities
              << " dual inequalities, " << acyclic << " acyclic\n";
}
