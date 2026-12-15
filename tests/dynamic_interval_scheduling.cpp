#include "../daily/data-structure/DynamicIntervalScheduling.hpp"

#include <cassert>
#include <climits>
#include <map>
#include <random>

using eez::daily::DynamicIntervalScheduling;
using Jobs = std::vector<std::pair<long long, long long>>;

// Independent DAG DP: at each endpoint either wait or take a job ending here.
static void check(const DynamicIntervalScheduling& ds, const Jobs& jobs,
                  const std::vector<bool>& active, long long l, long long r) {
    std::map<long long, int> dp;
    for (auto [s, e] : jobs) dp[s] = dp[e] = 0;
    int best = 0;
    for (auto& [t, value] : dp) {
        value = best;
        for (int i = 0; i < int(jobs.size()); ++i) {
            auto [s, e] = jobs[i];
            if (active[i] && l <= s && e == t && t <= r)
                value = std::max(value, dp.at(s) + 1);
        }
        best = value;
    }
    assert(ds.count(l, r) == best);
    auto ids = ds.select(l, r);
    assert(int(ids.size()) == best);
    for (int i : ids) {
        assert(0 <= i && i < int(jobs.size()) && active[i]);
        auto [s, e] = jobs[i];
        assert(l <= s && e <= r);
        l = e;
    }
}

int main() {
    Jobs edge{{0, 2}, {LLONG_MIN, 0}, {2, LLONG_MAX}, {0, 2}, {-1, 2}};
    DynamicIntervalScheduling ds(edge);
    check(ds, edge, std::vector<bool>(5, true), LLONG_MIN, LLONG_MAX);
    assert((ds.select(LLONG_MIN, LLONG_MAX) == std::vector<int>{1, 0, 2}));
    ds.set(0, false);
    assert((ds.select(0, 2) == std::vector<int>{3}));
    ds.set(3, false);
    assert(ds.count(0, 2) == 0 && ds.count(-1, 2) == 1);

    std::mt19937 rng(712367);
    for (int n : {0, 1, 2, 7, 16, 35, 100}) {
        for (bool initial : {false, true}) {
            Jobs jobs;
            for (int i = 0; i < n; ++i) {
                int s = int(rng() % 40) - 20;
                jobs.emplace_back(s, s + 1 + int(rng() % 10));
            }
            DynamicIntervalScheduling schedule(jobs, initial);
            std::vector<bool> active(n, initial);
            for (int q = 0; q < 500; ++q) {
                if (n) {
                    int i = int(rng() % n);
                    active[i] = rng() % 2;
                    schedule.set(i, active[i]);
                }
                int l = int(rng() % 51) - 20, r = int(rng() % 51) - 20;
                if (q % 5 && l > r) std::swap(l, r);
                check(schedule, jobs, active, l, r);
            }
        }
    }

    Jobs chain;
    for (int i = 0; i < 100000; ++i) chain.emplace_back(i, i + 1);
    DynamicIntervalScheduling large(std::move(chain));
    assert(large.count(0, 100000) == 100000);
    large.set(50000, false);
    assert(large.count(121, 99001) == 99001 - 121 - 1);
}
