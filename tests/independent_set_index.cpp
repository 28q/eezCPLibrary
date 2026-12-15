#include "../daily/graph/IndependentSetIndex.hpp"
#include <cassert>
#include <cstddef>
#include <cstdint>
#include <iostream>
#include <limits>
#include <optional>
#include <random>
#include <stdexcept>
#include <utility>
#include <vector>

using eez::daily::IndependentSetIndex;
using Mask = IndependentSetIndex::Mask;
using Score = IndependentSetIndex::Score;
using Result = IndependentSetIndex::Result;
using Edge = std::pair<int,int>;

static std::vector<Result> independent(const std::vector<std::int64_t>& w, const std::vector<Edge>& e) {
    const Mask n = Mask(1) << w.size();
    std::vector<Result> out;
    for (Mask mask = 0; mask < n; ++mask) {
        bool okay = true;
        for (const auto& [u, v] : e)
            if (((mask >> u) & 1) && ((mask >> v) & 1)) { okay = false; break; }
        if (!okay) continue;
        Score score = 0;
        for (std::size_t j = 0; j < w.size(); ++j) if ((mask >> j) & 1) score += w[j];
        out.push_back({score, mask});
    }
    return out;
}

static std::size_t cases, impossible;
static void check(const IndependentSetIndex& index, const std::vector<Result>& oracle, Mask a, Mask r) {
    std::optional<Result> expected;
    for (const auto& x : oracle) if (!(x.vertices & ~a) && (r & x.vertices) == r) {
        if (!expected || x.score > expected->score) expected = x;
    }
    const auto actual = index.best(a, r);
    assert(actual.has_value() == expected.has_value());
    if (actual) assert(actual->score == expected->score && actual->vertices == expected->vertices);
    else ++impossible;
    ++cases;
}

int main() {
    std::mt19937_64 rng(99648);
    for (int n = 0; n <= 4; ++n) {
        std::vector<Edge> all;
        for (int i = 0; i < n; ++i) for (int j = i + 1; j < n; ++j) all.emplace_back(i,j);
        for (Mask graph = 0; graph < (Mask(1) << all.size()); ++graph) {
            std::vector<Edge> e;
            std::vector<std::int64_t> w(n);
            for (std::size_t i = 0; i < all.size(); ++i) if ((graph >> i) & 1) e.push_back(all[i]);
            for (int i = 0; i < n; ++i) w[i] = static_cast<int>((graph + i) % 5) - 2;
            const IndependentSetIndex index(w,e);
            const auto oracle = independent(w,e);
            for (Mask a = 0; a <= index.full_mask(); ++a)
                for (Mask r = 0; r <= index.full_mask(); ++r) check(index, oracle, a, r);
        }
    }
    constexpr auto H = std::numeric_limits<std::int64_t>::max();
    constexpr auto L = std::numeric_limits<std::int64_t>::min();
    const std::int64_t presets[]{L,H,1,-1,0,2,0,1};
    for (int t = 0; t < 2000; ++t) {
        const int n = 1 + rng() % 11, m = rng() % 31;
        std::vector<std::int64_t> w(n);
        for (auto& x : w) x = presets[rng() % 8];
        std::vector<Edge> e;
        for (int i = 0; i < m; ++i) e.emplace_back(rng() % n,rng() % n);
        const IndependentSetIndex idx(w,e);
        const auto oracle = independent(w,e);
        check(idx, oracle, idx.full_mask(), 0);
        for (int i = 0; i < 30; ++i) {
            const Mask a = rng() & idx.full_mask();
            Mask r = rng() & idx.full_mask();
            if (i % 2) r &= a;
            check(idx, oracle, a, r);
        }
    }
    constexpr Mask full = (Mask(1) << 46) - 1;
    {
        const IndependentSetIndex empty(std::vector<std::int64_t>(46,H), {});
        const auto val = empty.best(full);
        assert(val && val->vertices == full && val->score == Score(46)*H);
    }
    {
        std::vector<Edge> all;
        for (int i = 0; i < 46; ++i) for (int j = i+1; j < 46; ++j) all.emplace_back(i,j);
        const IndependentSetIndex clique(std::vector<std::int64_t>(46,H), all);
        assert(clique.best(full)->vertices == 1 && !clique.best(full,3));
        assert(clique.best(full, Mask(1) << 45)->vertices == (Mask(1) << 45));
    }
    const IndependentSetIndex loop(std::vector<std::int64_t>{H,L}, std::vector<Edge>{{0,0}});
    assert(!loop.best(3,1) && loop.best(3,2)->score == L && loop.best(3)->vertices == 0);
    bool bad = false;
    try { (void)loop.best(4); } catch (const std::out_of_range&) { bad = true; }
    assert(bad);
    bad = false;
    try { (void)IndependentSetIndex(std::vector<std::int64_t>(46,1), {}, 255); }
    catch (const std::length_error&) { bad = true; }
    assert(bad);
    bad = false;
    try { (void)IndependentSetIndex(std::vector<std::int64_t>(1,1), std::vector<Edge>{{0,1}}); }
    catch (const std::out_of_range&) { bad = true; }
    assert(bad);
    std::cout << cases << " induced/required subset oracles, including " << impossible << " infeasible\n";
}
