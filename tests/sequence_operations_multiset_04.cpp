#include "daily/algorithm/ResiduePairClearing.hpp"
#include "daily/algorithm/PairDifferenceBottleneck.hpp"
#include "daily/algorithm/DisjointNestedPairs.hpp"
#include "daily/algorithm/ThresholdBulkPurchase.hpp"
#include "daily/algorithm/EnergyTokenTrading.hpp"
#include "daily/algorithm/NeighborhoodEarning.hpp"
#include "daily/algorithm/BudgetedBagSwaps.hpp"
#include "daily/algorithm/NonemptyParityGrouping.hpp"
#include "daily/algorithm/ContinuousBagReplacement.hpp"
#include "daily/algorithm/EqualSumParcelGroups.hpp"
#include "daily/algorithm/DistinctGroupSpread.hpp"
#include "daily/algorithm/TwinSupportHeight.hpp"
#include "daily/algorithm/ThreeColorProductPairs.hpp"
#include "daily/algorithm/DivisibleCoinInventory.hpp"
#include <bit>
#include <iostream>
#include <set>
#include <string>
using A = std::vector<std::uint32_t>;
using U = std::uint64_t;
using O = std::optional<U>;
using namespace eez::daily;
static unsigned long long comparisons = 0;
static void ck(bool b) {
    ++comparisons;
    if (!b)
        throw std::runtime_error("batch4 mismatch " + std::to_string(comparisons));
}
template <class F> static void words(unsigned n, unsigned high, F f, bool ordered = true) {
    A a;
    auto rec = [&](auto &&self) -> void {
        if (a.size() == n) {
            f(a);
            return;
        }
        for (unsigned j = ordered && !a.empty() ? a.back() : 0; j <= high; ++j) {
            a.push_back(j);
            self(self);
            a.pop_back();
        }
    };
    rec(rec);
}
template <class F> static unsigned pairs(const A &a, F legal) {
    std::vector<unsigned> d(1u << a.size());
    for (unsigned m = 1; m < d.size(); ++m) {
        unsigned i = std::countr_zero(m), u = m ^ (1u << i);
        d[m] = d[u];
        for (unsigned j = i + 1; j < a.size(); ++j)
            if ((u >> j & 1) && legal(a[i], a[j]))
                d[m] = std::max(d[m], 1 + d[u ^ (1u << j)]);
    }
    return d.back();
}
static void matching() {
    for (unsigned n = 0; n <= 7; ++n)
        words(n, 4, [&](const A &a) {
            for (unsigned mod = 1; mod <= 4; ++mod)
                for (unsigned t = 0; t < mod; ++t)
                    ck(residue_pair_clearable(a, mod, t) ==
                       (2 * pairs(a, [&](auto x, auto y) { return (x + y) % mod == t; }) == n));
            for (unsigned k = 0; k <= n / 2 + 1; ++k) {
                O ans;
                for (unsigned h = 0; h <= 4; ++h)
                    if (pairs(a, [&](auto x, auto y) { return y - x <= h; }) >= k) {
                        ans = h;
                        break;
                    }
                ck(minimum_pair_difference_cap(a, k) == ans);
            }
            for (unsigned r = 1; r <= 4; ++r)
                ck(maximum_nested_pairs(a, r) ==
                   pairs(a, [&](auto x, auto y) { return r * x <= y; }));
            for (unsigned radius = 0; radius <= 4; ++radius) {
                std::vector<unsigned> dp(1u << n);
                for (unsigned m = 1; m < dp.size(); ++m)
                    for (unsigned i = 0; i < n; ++i)
                        if (m >> i & 1) {
                            unsigned rem = m ^ (1u << i);
                            for (unsigned j = 0; j < n; ++j)
                                if (a[j] != a[i] &&
                                    unsigned(std::abs(int(a[j]) - int(a[i]))) <= radius)
                                    rem &= ~(1u << j);
                            dp[m] = std::max(dp[m], a[i] + dp[rem]);
                        }
                ck(maximum_neighborhood_earnings(a, radius) == dp.back());
            }
            unsigned best = n;
            for (unsigned start = 0; start <= 5; ++start) {
                std::set<unsigned> keep;
                for (auto v : a)
                    if (v >= start && v < start + n)
                        keep.insert(v);
                best = std::min<unsigned>(best, n - keep.size());
            }
            ck(minimum_contiguous_value_replacements(a) == best);
        });
}
static void shopping() {
    for (unsigned n = 0; n <= 3; ++n)
        words(
            n, 3,
            [&](const A &qty) {
                words(
                    n, 5,
                    [&](const A &threshold) {
                        std::map<A, unsigned> memo;
                        auto buy = [&](auto &&self, A v) -> unsigned {
                            if (memo.contains(v))
                                return memo[v];
                            unsigned bought = 0;
                            for (auto x : v)
                                bought += x;
                            unsigned best = 1000;
                            for (unsigned i = 0; i < v.size(); ++i)
                                if (v[i] < qty[i]) {
                                    auto next = v;
                                    ++next[i];
                                    best = std::min(best, (bought >= threshold[i] ? 1u : 2u) +
                                                              self(self, next));
                                }
                            return memo[v] = (best == 1000 ? 0 : best);
                        };
                        ck(minimum_threshold_purchase_cost(qty, threshold) == buy(buy, A(n)));
                    },
                    false);
            },
            false);
    for (unsigned n = 0; n <= 7; ++n)
        words(n, 4, [&](const A &a) {
            for (unsigned start = 0; start <= 6; ++start) {
                std::vector<std::vector<int>> dp(1u << n, std::vector<int>(n + 1, -1));
                dp[0][0] = int(start);
                unsigned ans = 0;
                for (unsigned m = 0; m < dp.size(); ++m)
                    for (unsigned s = 0; s <= n; ++s)
                        if (dp[m][s] >= 0) {
                            ans = std::max(ans, s);
                            for (unsigned i = 0; i < n; ++i)
                                if (!(m >> i & 1)) {
                                    auto &nxt = dp[m | 1u << i];
                                    if (dp[m][s] >= int(a[i]))
                                        nxt[s + 1] = std::max(nxt[s + 1], dp[m][s] - int(a[i]));
                                    if (s)
                                        nxt[s - 1] = std::max(nxt[s - 1], dp[m][s] + int(a[i]));
                                }
                        }
                ck(maximum_token_score(a, start) == ans);
            }
        });
    for (unsigned n = 0; n <= 4; ++n)
        for (unsigned m = 0; m <= 4; ++m)
            words(n, 3, [&](const A &a) {
                words(m, 3, [&](const A &b) {
                    unsigned s = 0;
                    for (auto v : a)
                        s += v;
                    A best(6, s);
                    for (unsigned x = 0; x < (1u << n); ++x)
                        for (unsigned y = 0; y < (1u << m); ++y)
                            if (std::popcount(x) == std::popcount(y)) {
                                unsigned current = s;
                                for (unsigned i = 0; i < n; ++i)
                                    if (x >> i & 1)
                                        current -= a[i];
                                for (unsigned j = 0; j < m; ++j)
                                    if (y >> j & 1)
                                        current += b[j];
                                for (unsigned k = std::popcount(x); k < best.size(); ++k)
                                    best[k] = std::max(best[k], current);
                            }
                    for (unsigned k = 0; k < best.size(); ++k)
                        ck(maximum_sum_after_cross_swaps(a, b, k) == best[k]);
                });
            });
}
static void partitions() {
    for (unsigned n = 0; n <= 7; ++n)
        words(n, 4, [&](const A &a) {
            std::vector<A> gr;
            std::set<std::pair<unsigned, unsigned>> parity;
            std::set<unsigned> equal;
            std::map<unsigned, unsigned> incompat;
            auto visit = [&](auto &&self, unsigned i) -> void {
                if (i < n) {
                    for (unsigned j = 0; j < gr.size(); ++j) {
                        gr[j].push_back(a[i]);
                        self(self, i + 1);
                        gr[j].pop_back();
                    }
                    gr.push_back(A{a[i]});
                    self(self, i + 1);
                    gr.pop_back();
                    return;
                }
                unsigned o = 0, e = 0, spread = 0;
                bool same = true, unique = true;
                unsigned prev = 0, j = 0;
                for (const auto &b : gr) {
                    unsigned s = 0;
                    for (auto x : b)
                        s += x;
                    if (j && prev != s)
                        same = false;
                    prev = s;
                    ++j;
                    if (s % 2)
                        ++o;
                    else
                        ++e;
                    spread += b.back() - b.front();
                    unique &= b.size() == gr.front().size() &&
                              std::adjacent_find(b.begin(), b.end()) == b.end();
                }
                parity.emplace(o, e);
                unsigned k = gr.size();
                if (same)
                    equal.insert(k);
                if (unique && (!incompat.contains(k) || incompat[k] > spread))
                    incompat[k] = spread;
            };
            visit(visit, 0);
            for (unsigned k = 0; k <= n + 1; ++k) {
                ck(equal_sum_parcel_groups(a, k) == equal.contains(k));
                ck(minimum_distinct_group_spread(a, k) ==
                   (incompat.contains(k) ? O(incompat[k]) : O{}));
                for (unsigned o = 0; o <= k; ++o)
                    ck(prescribed_parity_groups(a, o, k - o) ==
                       parity.contains(std::pair{o, k - o}));
            }
            unsigned h = 0;
            auto assign = [&](auto &&self, unsigned i, unsigned l, unsigned r) -> void {
                if (i == n) {
                    if (l == r)
                        h = std::max(h, l);
                    return;
                }
                self(self, i + 1, l, r);
                self(self, i + 1, l + a[i], r);
                self(self, i + 1, l, r + a[i]);
            };
            assign(assign, 0, 0, 0);
            ck(maximum_equal_support_height(a) == h);
        });
}
static void color() {
    for (unsigned r = 0; r <= 2; ++r)
        for (unsigned g = 0; g <= 2; ++g)
            for (unsigned b = 0; b <= 2; ++b)
                words(r, 3, [&](const A &x) {
                    words(g, 3, [&](const A &y) {
                        words(b, 3, [&](const A &z) {
                            A types, values;
                            for (unsigned group = 0; group < 3; ++group)
                                for (auto v : group == 0 ? x : group == 1 ? y : z) {
                                    types.push_back(group);
                                    values.push_back(v);
                                }
                            std::vector<unsigned> dp(1u << values.size());
                            for (unsigned m = 1; m < dp.size(); ++m)
                                for (unsigned i = 0; i < values.size(); ++i)
                                    if (m >> i & 1)
                                        for (unsigned j = i + 1; j < values.size(); ++j)
                                            if ((m >> j & 1) && types[i] != types[j])
                                                dp[m] = std::max(dp[m],
                                                                 values[i] * values[j] +
                                                                     dp[m ^ (1u << i) ^ (1u << j)]);
                            ck(maximum_three_color_pair_score(x, y, z) == dp.back());
                        });
                    });
                });
}
static void cash() {
    for (auto d : std::vector<A>{A{}, A{2}, A{1, 2, 8, 16}, A{3, 9, 18}})
        words(
            d.size(), 3,
            [&](const A &stock) {
                A dp(120, 1000);
                auto choose = [&](auto &&self, unsigned i, unsigned s, unsigned c) -> void {
                    if (i == d.size()) {
                        if (s < dp.size())
                            dp[s] = std::min(dp[s], c);
                        return;
                    }
                    for (unsigned k = 0; k <= stock[i]; ++k)
                        self(self, i + 1, s + k * d[i], c + k);
                };
                choose(choose, 0, 0, 0);
                for (unsigned t = 0; t < dp.size(); ++t) {
                    auto w = divisible_inventory_payment(d, stock, t);
                    ck(bool(w) == (dp[t] != 1000));
                    if (!w)
                        continue;
                    unsigned cnt = 0, sum = 0;
                    for (unsigned i = 0; i < w->size(); ++i) {
                        ck((*w)[i] <= stock[i]);
                        cnt += (*w)[i];
                        sum += (*w)[i] * d[i];
                    }
                    ck(sum == t && cnt == dp[t]);
                }
            },
            false);
}
int main() {
    matching();
    shopping();
    partitions();
    color();
    cash();
    constexpr auto M = std::numeric_limits<std::uint32_t>::max();
    ck(minimum_threshold_purchase_cost(A{M, M}, A{M, M}) == 3 * U(M));
    ck(maximum_token_score(A{M, M}, std::numeric_limits<U>::max()) == 2);
    ck(minimum_pair_difference_cap(A{0, M}, 1) == M);
    ck(maximum_nested_pairs(A{1, M}, M) == 1);
    ck(maximum_three_color_pair_score(A{M}, A{M}, A{}) == U(M) * M);
    bool over = false;
    try {
        (void)maximum_three_color_pair_score(A{M, M}, A{M, M}, A{});
    } catch (const std::overflow_error &) {
        over = true;
    }
    ck(over);
    bool limited = false;
    try {
        (void)maximum_equal_support_height(A{1000}, 10);
    } catch (const std::length_error &) {
        limited = true;
    }
    ck(limited);
    bool bad = false;
    try {
        (void)divisible_inventory_payment(A{3, 4}, A{1, 1}, 0);
    } catch (const std::invalid_argument &) {
        bad = true;
    }
    ck(bad);
    ck(!residue_pair_clearable(A{}, 0, 0));
    ck(!residue_pair_clearable(A{}, 2, 2));
    std::cout << comparisons << " batch-four comparisons and boundaries passed\n";
}
