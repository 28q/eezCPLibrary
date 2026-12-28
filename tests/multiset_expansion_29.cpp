#include "daily/algorithm/RoamingOccupancyCount.hpp"
#include "daily/algorithm/DisjointChangePaymentChoices.hpp"
#include "daily/algorithm/WithoutReplacementColorProfile.hpp"
#include "daily/algorithm/DistinctColorGroupSpectrum.hpp"
#include "daily/algorithm/FiveClassBaggagePacking.hpp"
#include "daily/algorithm/RandomBoxProductGrowth.hpp"
#include "daily/algorithm/CustomerOffsetStoreRevenue.hpp"
#include "daily/algorithm/RepeatedCookieTopTotals.hpp"
#include "daily/algorithm/TeamSizeConsentSplits.hpp"
#include "daily/algorithm/LargestPileOrLayerGame.hpp"
#include "daily/algorithm/BoundedMultiplicityMeanSpectrum.hpp"
#include "daily/algorithm/DyadicUnitMultisetCount.hpp"
#include <cassert>
#include <bit>
#include <iostream>
#include <map>
#include <random>
#include <set>
using namespace std;
using namespace eez::daily;
using U = uint64_t;
constexpr unsigned P = 998244353;
static U checks;
static void ck(bool x) {
    ++checks;
    assert(x);
}
static mt19937 gen(125609708);
static unsigned rnd(unsigned n) { return gen() % n; }
static U pw(U b, U e) {
    U ans = 1;
    for (; e; e /= 2, b = b * b % P)
        if (e % 2)
            ans = ans * b % P;
    return ans;
}
int main() {
    for (unsigned n = 1; n <= 5; ++n) {
        set<vector<unsigned>> states{vector<unsigned>(n, 1)};
        for (unsigned k = 0; k <= 7; ++k) {
            ck(roaming_occupancy_count(n, k) == states.size());
            set<vector<unsigned>> next;
            for (auto v : states)
                for (unsigned i = 0; i < n; ++i)
                    if (v[i])
                        for (unsigned j = 0; j < n; ++j)
                            if (i != j) {
                                --v[i];
                                ++v[j];
                                next.insert(v);
                                --v[j];
                                ++v[i];
                            }
            states.swap(next);
        }
    }
    for (unsigned it = 0; it < 120; ++it) {
        unsigned n = 1 + rnd(5);
        vector<U> a(n, 1);
        for (unsigned j = 1; j < n; ++j)
            a[j] = a[j - 1] * (2 + rnd(3));
        auto mask = [&](U y) {
            unsigned v = 0;
            for (unsigned i = n; i--;) {
                if (y / a[i])
                    v |= 1u << i;
                y %= a[i];
            }
            return v;
        };
        for (unsigned price = 0; price < 36; ++price) {
            unsigned ans = 0;
            for (U y = price; y < price + a.back(); ++y)
                ans += !(mask(y) & mask(y - price));
            ck(disjoint_change_payment_choices(a, price) == ans);
        }
    }
    for (unsigned it = 0; it < 220; ++it) {
        unsigned n = rnd(10), c = 1 + rnd(6);
        vector<uint32_t> a(n), f(c);
        for (auto &x : a) {
            x = rnd(c);
            ++f[x];
        }
        vector<U> total(n + 1), ways(n + 1);
        for (unsigned m = 0; m < (1u << n); ++m) {
            set<unsigned> s;
            for (unsigned j = 0; j < n; ++j)
                if (m >> j & 1)
                    s.insert(a[j]);
            total[popcount(m)] += s.size();
            ++ways[popcount(m)];
        }
        auto z = without_replacement_color_profile(f);
        for (unsigned k = 0; k <= n; ++k)
            ck(z[k] * ways[k] % P == total[k] % P);
    }
    for (unsigned it = 0; it < 240; ++it) {
        unsigned n = rnd(9), c = 1 + rnd(5), mod = 1 + rnd(71);
        vector<uint32_t> a(n), f(c);
        for (auto &x : a) {
            x = rnd(c);
            ++f[x];
        }
        vector<unsigned> z(n + 1), labels(n);
        auto dfs = [&](auto &&self, unsigned i, unsigned used) -> void {
            if (i == n) {
                ++z[used];
                return;
            }
            for (unsigned j = 0; j <= used; ++j) {
                bool ok = true;
                for (unsigned h = 0; h < i; ++h)
                    if (labels[h] == j && a[h] == a[i])
                        ok = false;
                if (ok) {
                    labels[i] = j;
                    self(self, i + 1, max(used, j + 1));
                }
            }
        };
        dfs(dfs, 0, 0);
        auto s = distinct_color_group_spectrum(f, mod);
        for (unsigned i = 0; i <= n; ++i)
            ck(z[i] % mod == s[i]);
    }
    for (unsigned it = 0; it < 1700; ++it) {
        unsigned n = rnd(10), m = rnd(7);
        array<U, 5> a{}, b{};
        vector<unsigned> v(n), p(m);
        for (auto &x : v) {
            x = 1 + rnd(5);
            ++a[x - 1];
        }
        for (auto &x : p) {
            x = 1 + rnd(5);
            ++b[x - 1];
        }
        auto fits = [&](auto &&self, unsigned j) -> bool {
            if (j == n)
                return true;
            set<unsigned> used;
            for (auto &cap : p)
                if (cap >= v[j] && used.insert(cap).second) {
                    cap -= v[j];
                    bool ans = self(self, j + 1);
                    cap += v[j];
                    if (ans)
                        return true;
                }
            return false;
        };
        ck(five_class_baggage_packing(a, b) == fits(fits, 0));
    }
    for (unsigned it = 0; it < 170; ++it) {
        unsigned n = 1 + rnd(5), k = rnd(6);
        vector<uint32_t> a(n), w(n);
        U den = 0;
        for (unsigned i = 0; i < n; ++i) {
            a[i] = rnd(6);
            w[i] = rnd(4);
            den += w[i];
        }
        if (!den) {
            w[0] = 1;
            den = 1;
        }
        U num = 0;
        auto rec = [&](auto &&self, unsigned j, U wt) -> void {
            if (j == k) {
                for (auto x : a)
                    wt = wt * x % P;
                num = (num + wt) % P;
                return;
            }
            for (unsigned i = 0; i < n; ++i)
                if (w[i]) {
                    ++a[i];
                    self(self, j + 1, wt * w[i] % P);
                    --a[i];
                }
        };
        rec(rec, 0, 1);
        ck(U(random_box_product_growth(a, w, k)) * pw(den, k) % P == num);
    }
    for (unsigned it = 0; it < 360; ++it) {
        unsigned n = rnd(12), m = rnd(12);
        vector<uint32_t> a(n), b(m);
        for (auto &x : a)
            x = rnd(30);
        for (auto &x : b)
            x = rnd(30);
        auto z = customer_offset_store_revenue(a, b);
        for (unsigned j = 0; j < m; ++j) {
            U best = 0;
            for (unsigned p = 0; p <= 60; ++p) {
                U count = 0;
                for (auto v : a)
                    count += p <= v + b[j];
                best = max(best, count * p);
            }
            auto [v, p, c] = z[j];
            U actual = 0;
            for (auto x : a)
                actual += p <= x + b[j];
            ck(v == best && v == p * c && c == actual);
        }
    }
    for (unsigned it = 0; it < 260; ++it) {
        unsigned n = rnd(6), k = rnd(7), limit = rnd(50);
        vector<int32_t> a(n);
        for (auto &x : a)
            x = int(rnd(12)) - 6;
        vector<int64_t> scores;
        auto rec = [&](auto &&self, unsigned left, unsigned low, int64_t val) -> void {
            if (!left) {
                scores.push_back(val);
                return;
            }
            for (unsigned i = low; i < n; ++i)
                self(self, left - 1, i, val + a[i]);
        };
        rec(rec, k, 0, 0);
        sort(scores.begin(), scores.end(), greater<>());
        if (scores.size() > limit)
            scores.resize(limit);
        ck(scores == repeated_cookie_top_totals(a, k, limit));
    }
    for (unsigned it = 0; it < 280; ++it) {
        unsigned n = rnd(9);
        vector<pair<unsigned, unsigned>> a(n);
        for (auto &[l, r] : a) {
            l = rnd(n + 1);
            r = rnd(n + 1);
            if (l > r)
                swap(l, r);
        }
        vector<unsigned> count(n + 1);
        for (unsigned mask = 1; mask + 1 < (1u << n); ++mask) {
            unsigned s = popcount(mask);
            bool ok = true;
            for (unsigned i = 0; i < n; ++i) {
                auto t = (mask >> i & 1) ? s : n - s;
                ok = ok && (a[i].first <= t && t <= a[i].second);
            }
            if (ok)
                ++count[s];
        }
        ck(team_size_consent_splits(a) == count);
    }
    map<vector<unsigned>, bool> memo;
    auto game = [&](auto &&self, vector<unsigned> a) -> bool {
        sort(a.begin(), a.end());
        a.erase(remove(a.begin(), a.end(), 0), a.end());
        if (a.empty())
            return true;
        if (auto it = memo.find(a); it != memo.end())
            return it->second;
        auto b = a, c = a;
        b.pop_back();
        for (auto &x : c)
            --x;
        return memo[a] = !self(self, b) || !self(self, c);
    };
    for (unsigned it = 0; it < 700; ++it) {
        vector<unsigned> a(rnd(10));
        for (auto &x : a)
            x = rnd(13);
        ck(largest_pile_or_layer_game(a) == game(game, a));
    }
    for (unsigned n = 0; n <= 6; ++n)
        for (unsigned k = 0; k <= 3; ++k) {
            vector<U> p(n);
            auto dfs = [&](auto &&self, unsigned i, unsigned used, unsigned sum) -> void {
                if (i == n) {
                    if (used && sum % used == 0)
                        ++p[sum / used - 1];
                    return;
                }
                for (unsigned j = 0; j <= k; ++j)
                    self(self, i + 1, used + j, sum + (i + 1) * j);
            };
            dfs(dfs, 0, 0, 0);
            for (unsigned mod : {1u, 12u, P, UINT32_MAX}) {
                auto z = bounded_multiplicity_mean_spectrum(n, k, mod);
                for (unsigned i = 0; i < n; ++i)
                    ck(z[i] == p[i] % mod);
            }
        }
    for (unsigned n = 0; n <= 9; ++n) {
        vector<unsigned> p(n + 1);
        unsigned base = 1u << n;
        auto rec = [&](auto &&self, unsigned used, unsigned minpow, unsigned sum) -> void {
            if (used == n) {
                if (sum % base == 0)
                    ++p[sum / base];
                return;
            }
            for (unsigned i = minpow; i <= n; ++i)
                self(self, used + 1, i, sum + (base >> i));
        };
        rec(rec, 0, 0, 0);
        for (unsigned k = 0; k <= n; ++k)
            ck(dyadic_unit_multiset_count(n, k, 17) == p[k] % 17);
    }
    cout << checks << " independent checks passed\n";
}
