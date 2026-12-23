#include "../daily/algorithm/UnitRangeAdditionTransform.hpp"

#include <array>
#include <cassert>
#include <cstdint>
#include <iostream>
#include <limits>
#include <map>
#include <queue>
#include <random>
#include <vector>

using namespace eez::daily;
using Mode = UnitRangeAdditionMode;

// Replay every compressed batch without expanding its multiplicity. Encoding the
// signed axis in ascending order lets the oracle check all intermediate bounds.
template<class P, class Q>
void replay(const P& p, const Q& q, const UnitRangeAdditionPlan& plan, Mode mode) {
    const auto key = [](std::int64_t v) { return std::uint64_t(v) ^ (std::uint64_t{1} << 63); };
    std::vector<std::uint64_t> actual;
    for (auto v : p) actual.push_back(key(v));
    assert(plan.batches.size() <= p.size());
    UnitRangeAdditionCount counted;
    for (auto [l, r, delta, times] : plan.batches) {
        assert(l < r && r <= actual.size() && times);
        assert(delta == 1 || (delta == -1 && mode == Mode::signed_unit));
        for (auto j = l; j < r; ++j) {
            const auto end = key(q[j]);
            if (delta == 1) {
                assert(actual[j] <= end && times <= end - actual[j]);
                actual[j] += times;
            } else {
                assert(end <= actual[j] && times <= actual[j] - end);
                actual[j] -= times;
            }
        }
        if (times > std::numeric_limits<std::uint64_t>::max() - counted.lo) ++counted.hi;
        counted.lo += times;
    }
    for (std::size_t i = 0; i < q.size(); ++i) assert(actual[i] == key(q[i]));
    assert(counted == plan.count);
}

using Row = std::vector<int>;
// Unbounded integer state graph: enumerate all walks out to a finite depth,
// clipping only path length, never a coordinate or the intervals available.
std::map<Row, int> bfs(int n, int depth, Mode mode) {
    Row zero(n);
    std::map<Row, int> distance{{zero, 0}};
    std::queue<Row> pending;
    pending.push(zero);
    while (!pending.empty()) {
        Row cur = pending.front();
        pending.pop();
        const int d = distance.at(cur);
        if (d == depth) continue;
        for (int left = 0; left < n; ++left) for (int delta : {-1, 1}) {
            if (delta == -1 && mode == Mode::increment_only) continue;
            Row next = cur;
            for (int right = left; right < n; ++right) {
                next[right] += delta;
                if (distance.emplace(next, d + 1).second) pending.push(next);
            }
        }
    }
    return distance;
}

int main() {
    std::mt19937 rng(20261224);
    std::size_t oracle_cases = 0;
    for (int n = 0; n <= 4; ++n) for (auto mode : {Mode::signed_unit, Mode::increment_only}) {
        auto dist = bfs(n, 6, mode);
        for (auto& [delta, expected] : dist) {
            Row p(n), q(n);
            for (int i = 0; i < n; ++i) {
                p[i] = int(rng() % 31) - 15;
                q[i] = p[i] + delta[i];
            }
            const auto count = unit_range_addition_count(p, q, mode);
            const auto plan = unit_range_addition_plan(p, q, mode);
            assert(count && plan && count->hi == 0 && count->lo == std::uint64_t(expected));
            assert(plan->count == *count);
            replay(p, q, *plan, mode);
            ++oracle_cases;
        }
    }
    Row z(4);
    for (int a = -2; a <= 2; ++a) for (int b = -2; b <= 2; ++b)
        for (int c = -2; c <= 2; ++c) for (int d = -2; d <= 2; ++d) {
            Row q{a, b, c, d};
            const bool possible = a >= 0 && b >= 0 && c >= 0 && d >= 0;
            assert(bool(unit_range_addition_count(z, q, Mode::increment_only)) == possible);
            assert(bool(unit_range_addition_plan(z, q, Mode::increment_only)) == possible);
        }

    const auto min = std::numeric_limits<std::int64_t>::min();
    const auto max = std::numeric_limits<std::int64_t>::max();
    const auto umax = std::numeric_limits<std::uint64_t>::max();
    std::vector<std::int64_t> p{min, max, min, max}, q{max, min, max, min};
    auto plan = unit_range_addition_plan(p, q);
    assert(plan && plan->count.hi == 3 && plan->count.lo == umax - 3);
    assert(plan->count.decimal() == "73786976294838206460");
    assert(plan->batches.size() == 4);
    for (const auto& batch : plan->batches) assert(batch.repeat == umax);
    replay(p, q, *plan, Mode::signed_unit);

    assert(!unit_range_addition_plan(p, q, Mode::increment_only));
    assert(!unit_range_addition_count(p, Row{0}));
    assert(!unit_range_addition_plan(Row{}, Row{3}));
    std::array<short, 5> mixed{0, 1, 0, 2, 0};
    auto add = unit_range_addition_plan(mixed, Row{4, 3, 3, 2, 5}, Mode::increment_only);
    assert(add && add->count.decimal() == "10");
    replay(mixed, Row{4, 3, 3, 2, 5}, *add, Mode::increment_only);

    // Dense, nested plan. Expanding repetitions or replaying each interval
    // element by element here would be enormous; test endpoints via a diff scan.
    constexpr int n = 200000;
    p.assign(n, 0);
    q.resize(n);
    for (int i = 0; i < n; ++i) q[i] = std::int64_t(std::min(i + 1, n - i)) * 1000000000;
    plan = unit_range_addition_plan(p, q);
    assert(plan && plan->count.decimal() == "100000000000000");
    assert(plan->batches.size() == n / 2);
    std::vector<std::int64_t> diff(n + 1);
    for (auto [l, r, delta, times] : plan->batches) {
        assert(l < r && r <= q.size() && delta == 1 && times == 1000000000);
        diff[l] += std::int64_t(times);
        diff[r] -= std::int64_t(times);
    }
    std::int64_t offset = 0;
    for (int i = 0; i < n; ++i) assert((offset += diff[i]) == q[i]);

    std::cout << "unbounded BFS: " << oracle_cases
              << " optimum counts + witness replays; 625 increment-only feasibility cases\n";
}
