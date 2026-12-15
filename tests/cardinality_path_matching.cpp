#include "../daily/graph/CardinalityPathMatching.hpp"

#include <bit>
#include <cassert>
#include <climits>
#include <random>

using namespace eez::daily;
static void check(const std::vector<long long>& w) {
    for (auto topo : {MatchingTopology::path, MatchingTopology::cycle}) {
        std::vector<long long> lo(1, 0), hi(1, 0);
        for (unsigned m = 1; m < (1u << w.size()); ++m) {
            if (m & (m >> 1)) continue;
            if (topo == MatchingTopology::cycle && w.size() >= 2 &&
                (m & 1u) && (m & (1u << (w.size()-1)))) continue;
            long long sum = 0;
            for (unsigned i = 0; i < w.size(); ++i)
                if (m & (1u << i)) sum += w[i];
            auto k = std::popcount(m);
            if (k >= int(lo.size())) {
                lo.resize(k+1, LLONG_MAX);
                hi.resize(k+1, LLONG_MIN);
            }
            lo[k] = std::min(lo[k], sum);
            hi[k] = std::max(hi[k], sum);
        }
        assert(cardinality_path_matching(w, topo) == hi);
        assert(cardinality_path_matching(w, topo, MatchingObjective::minimum) == lo);
    }
}
int main() {
    check({}); check({-2}); check({0, 0});
    check({LLONG_MAX-3, -1, 2});
    check({-LLONG_MAX, 0, 0});
    for (auto w : {std::vector<long long>{LLONG_MIN}, {LLONG_MAX,1}}) {
        bool overflow = false;
        try { cardinality_path_matching(w); }
        catch (const std::overflow_error&) { overflow = true; }
        assert(overflow);
    }
    for (int n = 0, lim = 1; n <= 7; ++n, lim *= 3)
        for (int mask = 0; mask < lim; ++mask) {
            std::vector<long long> a(n);
            int x = mask;
            for (auto& y : a) { y = x % 3 - 1; x /= 3; }
            check(a);
        }
    std::mt19937 rng(338314);
    for (int i = 0; i < 500; ++i) {
        std::vector<long long> w(rng()%17);
        for (auto& v : w) v = int(rng()%201)-100;
        check(w);
    }
    std::vector<long long> large(100001, 7);
    auto p = cardinality_path_matching(large);
    auto c = cardinality_path_matching(large, MatchingTopology::cycle);
    assert(p.size() == 50002 && p.back() == 350007);
    assert(c.size() == 50001 && c.back() == 350000);
}
