#include "../daily/dp/DigitDP.hpp"
#include "../daily/dp/HeldKarp.hpp"
#include "../daily/dp/Knapsack.hpp"
#include "../daily/dp/MeetInMiddleSubsetSum.hpp"
#include "../daily/dp/SubsetZeta.hpp"
#include <algorithm>
#include <cassert>
#include <limits>
#include <numeric>
#include <random>

int main() {
    using namespace eez::daily;
    std::mt19937 rng(454);
    const auto rnd = [&](int n) { return int(rng() % n); };
    constexpr auto inf = std::numeric_limits<long long>::max();
    for (int z = 0; z < 300; ++z) {
        int n = 1 + rnd(7), s = rnd(n), t = rnd(n + 1) - 1;
        std::vector<std::vector<long long>> a(n, std::vector<long long>(n));
        for (auto& row : a) for (auto& x : row) x = rnd(5) ? rnd(70) : inf;
        bool cycle = rnd(2);
        if (cycle) t = -1;
        auto ans = held_karp(a, s, t, cycle);
        std::vector<int> p(n);
        std::iota(p.begin(), p.end(), 0);
        auto calc = [&](const std::vector<int>& q) {
            long long c = 0;
            for (std::size_t i = 1; i < q.size(); ++i) {
                auto v = a[q[i-1]][q[i]];
                if (v == inf) return inf;
                c += v;
            }
            return c;
        };
        long long best = inf;
        do {
            if (p.front() != s || (t != -1 && p.back() != t)) continue;
            auto q = p;
            if (cycle && n > 1) q.push_back(s);
            best = std::min(best, calc(q));
        } while (std::next_permutation(p.begin(), p.end()));
        assert(best == inf ? !ans : ans && ans->cost == best);
        if (ans) {
            auto q = ans->path;
            assert(q.front() == s && (t == -1 || q.back() == t));
            if (cycle) { assert(q.back() == s); if (n == 1) q.pop_back(); }
            assert(calc(q) == best);
            if (cycle && n > 1) q.pop_back();
            std::sort(q.begin(), q.end());
            assert(q == p);
        }
    }
    for (int z = 0; z < 600; ++z) {
        int n = rnd(8), w = rnd(19);
        std::vector<KnapsackItem> a(n);
        for (auto& x : a) x = {1 + rnd(10), rnd(37) - 11};
        for (bool unbounded : {false,true}) {
            auto brute = [&](auto&& self, int i, int left) -> long long {
                if (i == n) return 0;
                auto best = self(self, i + 1, left);
                for (int k = 1; k * a[i].weight <= left && (unbounded || k == 1); ++k)
                    best = std::max(best, k * a[i].value + self(self, i+1, left-k*a[i].weight));
                return best;
            };
            auto got = knapsack(a, w, unbounded);
            int mass = 0;
            long long value = 0;
            for (int i = 0; i < n; ++i) {
                auto k = got.multiplicities[i];
                assert(k >= 0 && (unbounded || k <= 1));
                mass += k * a[i].weight;
                value += k * a[i].value;
            }
            assert(mass <= w && value == got.value && value == brute(brute, 0, w));
        }
    }
    for (int z = 0; z < 700; ++z) {
        int n = rnd(13);
        std::vector<long long> a(n);
        for (auto& x : a) x = rnd(40) - 20;
        MeetInMiddleSubsetSum index(a);
        int l = rnd(70) - 45, h = l + rnd(70);
        unsigned ways = 0, exact = 0;
        for (unsigned m = 0; m < (1u << n); ++m) {
            long long sum = 0;
            for (int i = 0; i < n; ++i) if (m >> i & 1) sum += a[i];
            ways += l <= sum && sum <= h;
            exact += sum == l;
        }
        assert(ways == index.count(l,h) && exact == index.count(l));
        auto mask = index.find(l);
        assert(bool(mask) == (exact != 0));
        if (mask) {
            long long sum = 0;
            for (int i = 0; i < n; ++i) if (*mask >> i & 1) sum += a[i];
            assert(sum == l);
        }
    }
    MeetInMiddleSubsetSum wide({inf,inf});
    assert(wide.count(-inf-1,inf) == 3 && wide.count(inf) == 2);
    MeetInMiddleSubsetSum wide_neg({-inf-1,-inf-1});
    assert(wide_neg.count(-inf-1,inf) == 3 && wide_neg.count(-inf-1) == 2);
    for (int z = 0; z < 300; ++z) {
        const int n = 1 << rnd(9);
        std::vector<long long> a(n);
        for (auto& x : a) x = rnd(41)-20;
        for (bool sup : {false,true}) {
            auto b = a;
            subset_zeta(b, sup);
            for (int i = 0; i < n; ++i) {
                long long sum = 0;
                for (int j = 0; j < n; ++j)
                    if ((i & j) == (sup ? i : j)) sum += a[j];
                assert(b[i] == sum);
            }
            subset_mobius(b, sup);
            assert(a == b);
        }
    }
    for (int z = 0; z < 700; ++z) {
        int base = 2 + rnd(15), n = rnd(2200), mod = 1 + rnd(15), target = rnd(mod);
        bool incl0 = rnd(2);
        auto digits = [&](int x) {
            std::vector<int> d;
            for (; x; x /= base) d.push_back(x % base);
            std::reverse(d.begin(), d.end());
            return d;
        };
        auto next = [&](int s, int d) { return d == 1 ? -1 : (s+d) % mod; };
        auto accept = [&](int s, bool begun) { return begun ? s == target : incl0; };
        auto bound = digits(n);
        bound.insert(bound.begin(), rnd(4), 0);
        long long brute = incl0;
        for (int i = 1; i <= n; ++i) {
            auto d = digits(i);
            brute += std::find(d.begin(), d.end(), 1) == d.end() &&
                     std::accumulate(d.begin(), d.end(), 0) % mod == target;
        }
        assert(digit_dp<long long>(bound, base, mod, 0, next, accept) == brute);
    }
}
