#include "../daily/dp/staircase_monge_envelope.hpp"
#include <cassert>
#include <limits>
#include <random>

using eez::daily::StaircaseMongeEnvelope;
using LL = long long;

template<class Cost>
void compare(int n, const std::vector<int>& start, Cost cost) {
    StaircaseMongeEnvelope envelope(n, cost);
    for (int j = 0; j < n; ++j) assert(!envelope.query(j));
    for (std::size_t i = 0; i < start.size(); ++i) {
        assert(envelope.add(start[i]) == i);
        for (int j = n; j-- > 0;) {
            std::optional<std::pair<LL, std::size_t>> expected;
            for (std::size_t k = 0; k <= i; ++k) if (start[k] <= j) {
                const LL x = cost(k, j);
                if (!expected || x <= expected->first) expected = {x, k};
            }
            assert(envelope.query(j) == expected);
        }
    }
}

int main() {
    std::mt19937 rng(9123);
    for (int t = 0; t < 1000; ++t) {
        const int n = 1 + rng() % 30, m = 1 + rng() % 30;
        std::vector<int> starts(m);
        for (int& x : starts) x = rng() % (n + 1);
        std::sort(starts.begin(), starts.end());

        std::vector<int> shift(m), off(m);
        for (int i = 0; i < m; ++i) {
            shift[i] = (i ? shift[i-1] : -40) + rng() % 4;
            off[i] = int(rng() % 100) - 50;
        }
        compare(n, starts, [&](std::size_t i, int j) -> LL {
            assert(starts[i] <= j);
            const LL x = j - shift[i];
            return off[i] + x*x + 17 * std::max(0LL, x - 5);
        });

        // Sample general Monge matrices by subtracting arbitrary nonnegative
        // adjacent-row, adjacent-column cross differences.
        std::vector<std::vector<LL>> a(m, std::vector<LL>(n));
        for (int j = 0; j < n; ++j) a[0][j] = int(rng() % 20) - 10;
        for (int i = 1; i < m; ++i) {
            int delta = int(rng() % 160) - 10;
            for (int j = 0; j < n; ++j) {
                delta -= rng() % 6;
                a[i][j] = a[i-1][j] + delta;
            }
        }
        compare(n, starts, [&](std::size_t i, int j) -> LL {
            assert(starts[i] <= j);
            return a[i][j];
        });
    }
    compare(8, {1, 1, 3, 3, 4, 6, 8, 8}, [](std::size_t, int) { return 0LL; });
    compare(4, {0, 0, 0, 0, 0}, [](std::size_t i, int) { return -LL(i); });
    compare(8, {0, 0, 1, 8}, [](std::size_t i, int) { return LL(i); });
    compare(0, {0, 0}, [](std::size_t, int) -> LL { assert(false); return 0; });

    for (int t = 0; t < 600; ++t) {
        const int n = 1 + rng() % 70;
        const LL c = rng() % 100;
        std::vector<LL> h(n), dp(n), slow(n);
        for (int i = 0; i < n; ++i) h[i] = (i ? h[i-1] : 0) + rng() % 6;
        auto edge = [&](int i, int j) {
            assert(i < j);
            const LL gap = h[j] - h[i];
            return gap * gap + c;
        };
        auto cost = [&](std::size_t i, int j) { return dp[i] + edge(i, j); };
        StaircaseMongeEnvelope env(n, cost);
        env.add(1);
        for (int j = 1; j < n; ++j) {
            auto best = env.query(j);
            assert(best);
            dp[j] = best->first;
            slow[j] = std::numeric_limits<LL>::max();
            for (int i = 0; i < j; ++i) slow[j] = std::min(slow[j], slow[i] + edge(i, j));
            assert(dp[j] == slow[j]);
            env.add(j + 1);
            for (int x = 1; x <= j; ++x) assert(env.query(x)->first == slow[x]);
        }
    }

    // Official AtCoder Frog 3 samples (local specialization of the envelope).
    auto frog = [](const std::vector<LL>& h, LL c) {
        const int n = static_cast<int>(h.size());
        std::vector<LL> dp(n);
        StaircaseMongeEnvelope env(n, [&](std::size_t i, int j) {
            const LL d = h[j] - h[i];
            return dp[i] + d*d + c;
        });
        env.add(1);
        for (int j = 1; j < n; ++j) {
            dp[j] = env.query(j)->first;
            env.add(j + 1);
        }
        return dp.back();
    };
    assert(frog({1, 2, 3, 4, 5}, 6) == 20);
    assert(frog({500000, 1000000}, 1000000000000LL) == 1250000000000LL);
    assert(frog({1, 3, 4, 5, 10, 11, 12, 13}, 5) == 62);

    auto rejects = [](auto fn) {
        try { fn(); } catch (const std::out_of_range&) { return; }
        assert(false);
    };
    StaircaseMongeEnvelope env(3, [](std::size_t, int) { return 0; });
    env.add(2);
    rejects([&] { env.add(1); });
    rejects([&] { env.add(4); });
    rejects([&] { env.query(-1); });
    rejects([&] { env.query(3); });
}
