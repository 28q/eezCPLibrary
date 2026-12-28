#include "daily/algorithm/TwoThresholdColorSwapCount.hpp"
#include "daily/algorithm/ThreeQuotaRewardAssignment.hpp"
#include "daily/algorithm/ExhaustiveWishDistribution.hpp"
#include "daily/algorithm/ModularPairSumBottleneck.hpp"
#include "daily/algorithm/TricolorMinSpanAllocations.hpp"
#include "daily/algorithm/TwinDivisionAuthorKits.hpp"
#include <algorithm>
#include <array>
#include <bit>
#include <cassert>
#include <cmath>
#include <cstddef>
#include <cstdint>
#include <deque>
#include <functional>
#include <iomanip>
#include <iostream>
#include <limits>
#include <list>
#include <map>
#include <numeric>
#include <optional>
#include <queue>
#include <random>
#include <set>
#include <span>
#include <stdexcept>
#include <string>
#include <tuple>
#include <utility>
#include <vector>
using namespace std;
using namespace eez::daily;
using U = uint64_t;
using W = uint32_t;
static U checks;
static void ck(bool x) {
    ++checks;
    assert(x);
}
static mt19937 gen(412388);
static unsigned R(unsigned k) { return gen() % k; }
int main() {
    {

        for (int it = 0; it < 180; ++it) {
            int n = R(7);
            unsigned x = R(8), y = R(8);
            vector<pair<int, W>> a(n);
            for (auto &[c, w] : a)
                c = R(3), w = R(5);
            vector<int> id(n);
            iota(id.begin(), id.end(), 0);
            set<vector<int>> seen{id}, colors;
            vector<vector<int>> q{id};
            for (size_t i = 0; i < q.size(); ++i) {
                auto s = q[i];
                vector<int> c;
                for (int v : s)
                    c.push_back(a[v].first);
                colors.insert(c);
                for (int l = 0; l < n; ++l)
                    for (int r = 0; r < l; ++r) {
                        auto u = a[s[l]], v = a[s[r]];
                        if (u.second + v.second > (u.first == v.first ? x : y))
                            continue;
                        swap(s[l], s[r]);
                        if (seen.insert(s).second)
                            q.push_back(s);
                        swap(s[l], s[r]);
                    }
            }
            ck(two_threshold_color_swap_count(a, x, y) == colors.size());
        }
    }
    {

        for (int t = 0; t < 550; ++t) {
            unsigned n = R(8), x = R(n + 1), y = R(n - x + 1);
            vector<array<int32_t, 3>> a(n);
            for (auto &r : a)
                for (auto &v : r)
                    v = int(R(13)) - 6;
            int best = -1000;
            auto go = [&](auto &&self, unsigned i, unsigned u, unsigned v, int s) -> void {
                if (i == n) {
                    if (!u && !v)
                        best = max(best, s);
                    return;
                }
                if (u)
                    self(self, i + 1, u - 1, v, s + a[i][0]);
                if (v)
                    self(self, i + 1, u, v - 1, s + a[i][1]);
                self(self, i + 1, u, v, s + a[i][2]);
            };
            go(go, 0, x, y, 0);
            ck(three_quota_reward_assignment(a, x, y) == best);
        }
    }
    {

        for (int it = 0; it < 500; ++it) {
            unsigned n = R(6), s = R(11);
            vector<U> a(n);
            for (auto &v : a)
                v = R(7);
            int best = -1;
            auto go = [&](auto &&self, unsigned i, unsigned rem, int k) -> void {
                if (i == n) {
                    if (!rem)
                        best = max(best, k);
                    return;
                }
                for (unsigned v = 0; v <= rem; ++v)
                    self(self, i + 1, rem - v, k + (v == a[i]));
            };
            go(go, 0, s, 0);
            auto z = exhaustive_wish_distribution(a, s);
            ck(bool(z) == (best >= 0));
            if (z) {
                ck(z->first == unsigned(best) && accumulate(z->second.begin(), z->second.end(), U(0)) == s);
                int k = 0;
                for (unsigned i = 0; i < n; ++i)
                    k += z->second[i] == a[i];
                ck(k == best);
            }
        }
    }
    {

        for (int it = 0; it < 650; ++it) {
            unsigned m = 1 + R(18), n = 2 * R(6);
            vector<W> a(n);
            for (auto &x : a)
                x = R(m);
            unsigned best = m;
            auto go = [&](auto &&self, unsigned mask, unsigned s) -> void {
                if (mask == (1u << n) - 1) {
                    best = min(best, s);
                    return;
                }
                unsigned i = 0;
                while (mask >> i & 1u)
                    ++i;
                for (unsigned j = i + 1; j < n; ++j)
                    if (!(mask >> j & 1u))
                        self(self, mask | (1u << i) | (1u << j), max(s, (a[i] + a[j]) % m));
            };
            go(go, 0, 0);
            auto z = modular_pair_sum_bottleneck(a, m);
            ck(z.first == best);
            unsigned mask = 0, hi = 0;
            for (auto [i, j] : z.second) {
                ck(i < n && j < n && i != j && !(mask & (1u << i | 1u << j)));
                mask |= 1u << i | 1u << j;
                hi = max(hi, (a[i] + a[j]) % m);
            }
            ck(mask + 1 == (1u << n) && hi == best);
        }
    }
    {

        for (int it = 0; it < 430; ++it) {
            int n = R(4);
            string s;
            for (int i = 0; i < n; ++i)
                s += "RGB";
            shuffle(s.begin(), s.end(), gen);
            array<vector<int>, 3> p;
            for (int i = 0; i < 3 * n; ++i)
                p[s[i] == 'R' ? 0 : s[i] == 'G' ? 1 : 2].push_back(i);
            int best = 999, ways = 0;
            do {
                do {
                    do {
                        int sum = 0;
                        for (int i = 0; i < n; ++i)
                            sum += max({p[0][i], p[1][i], p[2][i]}) - min({p[0][i], p[1][i], p[2][i]});
                        if (sum < best) {
                            best = sum;
                            ways = 0;
                        }
                        ways += sum == best;
                    } while (next_permutation(p[2].begin(), p[2].end()));
                } while (next_permutation(p[1].begin(), p[1].end()));
            } while (next_permutation(p[0].begin(), p[0].end()));
            W m = 1 + R(181);
            auto z = tricolor_min_span_allocations(s, m);
            ck(z.first == U(best) && z.second == unsigned(ways) % m);
        }
    }
    {

        for (int t = 0; t < 500; ++t) {
            vector<array<W, 3>> a(R(5));
            set<pair<int, int>> v{{0, 0}};
            for (auto &row : a) {
                for (auto &x : row)
                    x = R(5);
                set<pair<int, int>> u;
                for (auto [p, q] : v)
                    for (unsigned x = 0; x <= min(row[0], row[1]); ++x)
                        for (unsigned y = 0; y <= min(row[2], row[1] - x); ++y)
                            u.emplace(p + x, q + y);
                v.swap(u);
            }
            int k = 0;
            for (auto [x, y] : v)
                k = max(k, min(x, y));
            ck(twin_division_author_kits(a) == U(k));
        }
    }
    cout << checks << " independent checks passed\n";
}
