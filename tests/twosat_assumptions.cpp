#include "../daily/logic/twosat_assumptions.hpp"
#include <cassert>
#include <random>

using eez::daily::TwoSatAssumptions;
using Clauses = std::vector<std::pair<int, int>>;
using Queries = std::vector<std::vector<int>>;

void compare(int n, const Clauses& clauses, const Queries& queries) {
    auto truth = [](int lit, int mask) { return ((mask >> (lit / 2)) & 1) == (lit & 1); };
    std::vector<int> models;
    for (int mask = 0; mask < (1 << n); ++mask) {
        bool valid = true;
        for (auto [a, b] : clauses) valid &= truth(a, mask) || truth(b, mask);
        if (valid) models.push_back(mask);
    }
    const TwoSatAssumptions s(n, clauses);
    assert(s.consistent() == !models.empty());
    auto got = s.satisfiable(queries);
    assert(got.size() == queries.size());
    for (std::size_t i = 0; i < queries.size(); ++i) {
        bool possible = false;
        for (int m : models) {
            bool sat = true;
            for (int lit : queries[i]) sat &= truth(lit, m);
            possible |= sat;
        }
        assert(got[i] == possible);
    }
}

int main() {
    compare(0, {}, {});
    compare(0, {}, Queries(129));
    assert(TwoSatAssumptions::literal(2, false) == 4);
    assert(TwoSatAssumptions::literal(2, true) == 5);

    // a and b do not contradict individually, but together force c and !c.
    const Clauses mixed{{0, 5}, {2, 4}};
    const TwoSatAssumptions s(3, mixed);
    assert(s.satisfiable({{1}, {3}, {1, 3}, {1, 1}, {5, 4}, {}}) ==
           std::vector<bool>({true, true, false, true, false, true}));
    assert(s.satisfiable({{1, 3}}) == std::vector<bool>({false}));
    assert(s.satisfiable({{1}}) == std::vector<bool>({true}));

    // A unit implication can make a single literal impossible even with no
    // base inconsistency. Exercise the top bit and a remainder block.
    for (int q : {0, 1, 63, 64, 65, 127, 128, 129}) {
        Queries batch(q);
        for (int i = 0; i < q; ++i) batch[i] = i % 2 ? std::vector<int>{0} : std::vector<int>{1, 1};
        compare(1, {{1, 1}}, batch);
        compare(1, {{1, 1}, {0, 0}}, batch);
    }

    std::mt19937 rng(20261215);
    for (int t = 0; t < 2600; ++t) {
        const int n = 1 + rng() % 8;
        Clauses clauses;
        for (int i = rng() % (4 * n); i > 0; --i)
            clauses.emplace_back(rng() % (2 * n), rng() % (2 * n));
        Queries queries(rng() % 133);
        for (auto& q : queries) for (int i = rng() % (2 * n); i > 0; --i)
            q.push_back(rng() % (2 * n));
        compare(n, clauses, queries);
    }

    const int n = 200000;
    Clauses chain;
    for (int i = 0; i < n - 1; ++i) chain.emplace_back(2*i, 2*i+3);
    const TwoSatAssumptions large(n, chain);
    assert(large.satisfiable({{1, 2*n-2}, {0, 2*n-1}, {1}, {2*n-2}}) ==
           std::vector<bool>({false, true, true, true}));

    auto rejects = [](auto f) {
        try { f(); } catch (const std::out_of_range&) { return; }
        assert(false);
    };
    rejects([] { TwoSatAssumptions bad(0, {{0, 0}}); });
    rejects([&] { s.satisfiable({{-1}}); });
    rejects([&] { s.satisfiable({{6}}); });
    const TwoSatAssumptions inconsistent(1, {{0, 0}, {1, 1}});
    rejects([&] { inconsistent.satisfiable({{2}}); });
    try { TwoSatAssumptions bad(-1, {}); assert(false); }
    catch (const std::invalid_argument&) {}
}
