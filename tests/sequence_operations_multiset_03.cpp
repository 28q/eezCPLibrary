#include "daily/algorithm/CouponDecrementEqualization.hpp"
#include "daily/algorithm/ArrayCloneEqualization.hpp"
#include "daily/algorithm/SplashDamageRounds.hpp"
#include "daily/algorithm/ParityDeviationReduction.hpp"
#include "daily/algorithm/TwoPilePayment.hpp"
#include "daily/algorithm/SquaredPileReduction.hpp"
#include "daily/algorithm/PortionCutting.hpp"
#include "daily/algorithm/BudgetedClassErasure.hpp"
#include "daily/algorithm/BudgetedOrderStatistic.hpp"
#include "daily/algorithm/DiceSumEdits.hpp"
#include "daily/algorithm/FairSingleExchange.hpp"
#include "daily/algorithm/MinimumLengthStreakPacking.hpp"
#include "daily/algorithm/MonochromeOrderFulfillment.hpp"
#include "daily/algorithm/LastStoneDiscrepancy.hpp"
#include <algorithm>
#include <bit>
#include <cstdlib>
#include <iostream>
#include <map>
#include <queue>
#include <set>
#include <stdexcept>
#include <string>
using A = std::vector<std::uint32_t>;
using U = std::uint64_t;
using O = std::optional<U>;
using namespace eez::daily;
static unsigned long long checks = 0;
static void ck(bool b) {
    ++checks;
    if (!b)
        throw std::runtime_error("batch3 mismatch " + std::to_string(checks));
}
template <class F> static void words(unsigned n, unsigned top, F f, bool sorted = true) {
    A a;
    auto rec = [&](auto &&self) -> void {
        if (a.size() == n) {
            f(a);
            return;
        }
        for (unsigned j = sorted && !a.empty() ? a.back() : 0; j <= top; ++j) {
            a.push_back(j);
            self(self);
            a.pop_back();
        }
    };
    rec(rec);
}
template <class F, class G> static unsigned first(A a, F next, G is_goal) {
    std::map<A, unsigned> d;
    d[a] = 0;
    std::queue<A> q;
    q.push(a);
    while (!q.empty()) {
        auto s = q.front();
        q.pop();
        auto depth = d.at(s);
        if (is_goal(s))
            return depth;
        next(s, [&](A y) {
            std::sort(y.begin(), y.end());
            if (d.emplace(y, depth + 1).second)
                q.push(y);
        });
    }
    return 1000;
}
static unsigned clone_oracle(unsigned f, unsigned n) {
    if (!n)
        return 0;
    return first(
        A{f},
        [&](const A &s, auto push) {
            for (unsigned i = 0; i < s.size(); ++i) {
                if (s.size() <= n) {
                    auto b = s;
                    b.push_back(s[i]);
                    push(b);
                }
                for (unsigned j = 0; j < s.size(); ++j)
                    if (i != j && s[i] && s[j] < n) {
                        auto b = s;
                        --b[i];
                        ++b[j];
                        push(b);
                    }
            }
        },
        [&](const A &s) { return s.back() == n; });
}
static void elementary() {
    std::map<std::pair<unsigned, unsigned>, unsigned> clones;
    for (unsigned n = 0; n <= 5; ++n)
        words(n, 4, [&](const A &a) {
            A coins(25, 1000);
            coins[0] = 0;
            for (unsigned j = 1; j < coins.size(); ++j)
                for (unsigned v : {1u, 2u, 5u})
                    if (v <= j)
                        coins[j] = std::min(coins[j], 1 + coins[j - v]);
            unsigned best = 1000;
            for (int goal = -16; goal <= int(a.empty() ? 0 : a.front()); ++goal) {
                unsigned cost = 0;
                for (auto x : a)
                    cost += coins[unsigned(int(x) - goal)];
                best = std::min(best, cost);
            }
            ck(equalize_with_125_decrements(a) == best);
            unsigned cmin = 1000;
            for (unsigned x : a) {
                auto f = unsigned(std::count(a.begin(), a.end(), x));
                auto t = std::pair{n, f};
                if (!clones.contains(t))
                    clones[t] = clone_oracle(f, n);
                cmin = std::min(cmin, clones[t]);
            }
            ck(clone_and_swap_equalization(a) == (n ? cmin : 0));
            if (a.empty() || a.front()) {
                std::set<A> seen{a};
                std::queue<A> q;
                q.push(a);
                unsigned dev = 1000;
                while (!q.empty()) {
                    auto s = q.front();
                    q.pop();
                    dev = std::min(dev, s.empty() ? 0 : s.back() - s.front());
                    for (unsigned j = 0; j < n; ++j) {
                        auto y = s;
                        y[j] = y[j] % 2 ? 2 * y[j] : y[j] / 2;
                        std::sort(y.begin(), y.end());
                        if (seen.insert(y).second)
                            q.push(y);
                    }
                }
                ck(minimum_parity_deviation(a) == dev);
            }
            for (unsigned base = 0; base < 3; ++base)
                for (unsigned extra = 0; extra < 4; ++extra) {
                    auto t = first(
                        a,
                        [&](const A &s, auto push) {
                            for (unsigned j = 0; j < n; ++j) {
                                auto y = s;
                                for (unsigned i = 0; i < n; ++i) {
                                    unsigned dam = base + (i == j ? extra : 0);
                                    y[i] = y[i] > dam ? y[i] - dam : 0;
                                }
                                push(y);
                            }
                        },
                        [](const A &s) { return s.empty() || !s.back(); });
                    ck(minimum_splash_damage_rounds(a, base, extra) == (t == 1000 ? O{} : O(t)));
                }
            for (unsigned budget = 0; budget <= 6; ++budget) {
                unsigned cheapest = 1000, rank_unused = 0;
                std::vector<std::uint32_t> ranks(n);
                auto reductions = [&](auto &&self, unsigned i, unsigned rem,
                                      unsigned sofar) -> void {
                    if (i == n) {
                        cheapest = std::min(cheapest, sofar);
                        return;
                    }
                    for (unsigned d = 0; d <= std::min(a[i], rem); ++d) {
                        unsigned v = a[i] - d;
                        self(self, i + 1, rem - d, sofar + v * v);
                    }
                };
                reductions(reductions, 0, budget, 0);
                ck(minimum_squared_piles(a, budget) == cheapest);
                A b = a;
                auto increments = [&](auto &&self, unsigned i, unsigned rem) -> void {
                    if (i == n) {
                        auto tmp = b;
                        std::sort(tmp.begin(), tmp.end());
                        for (unsigned j = 0; j < n; ++j)
                            ranks[j] = std::max(ranks[j], tmp[j]);
                        return;
                    }
                    for (unsigned d = 0; d <= rem; ++d) {
                        b[i] = a[i] + d;
                        self(self, i + 1, rem - d);
                    }
                };
                increments(increments, 0, budget);
                for (unsigned i = 0; i < n; ++i)
                    ck(maximum_incremented_rank(a, i, budget) == ranks[i]);
                (void)rank_unused;
                unsigned low = n;
                for (unsigned mask = 0; mask < (1u << n); ++mask)
                    if (unsigned(std::popcount(mask)) <= budget) {
                        std::set<unsigned> left;
                        for (unsigned i = 0; i < n; ++i)
                            if (!(mask >> i & 1))
                                left.insert(a[i]);
                        low = std::min<unsigned>(low, left.size());
                    }
                ck(fewest_remaining_classes(a, budget) == low);
            }
        });
    for (unsigned u = 0; u <= 4; ++u)
        for (unsigned v = 0; v <= 4; ++v)
            for (unsigned a = 0; a <= 12; ++a)
                for (unsigned b = 0; b <= 12; ++b) {
                    O ans;
                    for (unsigned x = 0; x <= 24; ++x)
                        for (unsigned y = 0; y <= 24; ++y)
                            if (x * u + y * v == a && y * u + x * v == b) {
                                unsigned k = x + y;
                                if (!ans || k < *ans)
                                    ans = k;
                            }
                    ck(two_pile_payments(A{a, b}, u, v) == ans);
                }
}
static void donate() {
    for (unsigned n = 0; n <= 3; ++n)
        words(n, 5, [&](const A &a) {
            for (unsigned k = 1; k <= 8; ++k) {
                unsigned best = 0;
                for (unsigned size = 1; size <= 5; ++size) {
                    // Choose how many portions to take from each bag using repeated legal cuts.
                    auto can = [&](auto &&self, unsigned i, unsigned left) -> bool {
                        if (!left)
                            return true;
                        if (i == n)
                            return false;
                        for (unsigned cut = 0; cut <= a[i] && cut / size <= left; cut += size)
                            if (self(self, i + 1, left - cut / size))
                                return true;
                        return false;
                    };
                    if (can(can, 0, k))
                        best = size;
                }
                ck(maximum_equal_portion(a, k) == best);
            }
        });
    for (unsigned n = 0; n <= 3; ++n)
        for (unsigned m = 0; m <= 3; ++m)
            words(n, 2, [&](A a) {
                for (auto &x : a)
                    ++x;
                words(m, 2, [&](A b) {
                    for (auto &x : b)
                        ++x;
                    A sa(14, 100), sb(14, 100);
                    auto sums = [&](const A &d, A &res) {
                        auto set = [&](auto &&self, unsigned i, unsigned s,
                                       unsigned moves) -> void {
                            if (i == d.size()) {
                                res[s] = std::min(res[s], moves);
                                return;
                            }
                            for (unsigned v = 1; v <= 3; ++v)
                                self(self, i + 1, s + v, moves + (v != d[i]));
                        };
                        set(set, 0, 0, 0);
                    };
                    sums(a, sa);
                    sums(b, sb);
                    unsigned cost = 1000;
                    for (unsigned i = 0; i < sa.size(); ++i)
                        if (sa[i] < 100 && sb[i] < 100)
                            cost = std::min(cost, sa[i] + sb[i]);
                    ck(minimum_dice_sum_edits(a, b, 3) == (cost == 1000 ? O{} : O(cost)));
                    unsigned count = 0;
                    for (unsigned i = 0; i < n; ++i)
                        for (unsigned j = 0; j < m; ++j) {
                            auto x = a, y = b;
                            std::swap(x[i], y[j]);
                            unsigned p = 0, q = 0;
                            for (auto t : x)
                                p += t;
                            for (auto t : y)
                                q += t;
                            count += (p == q);
                        }
                    ck(fair_sum_exchange_count(a, b) == count);
                });
            });
}
static void partitions() {
    for (unsigned n = 0; n <= 8; ++n)
        words(n, 4, [&](const A &a) {
            for (unsigned k = 1; k <= 5; ++k) {
                std::vector<unsigned char> valid(1u << n);
                valid[0] = 1;
                for (unsigned m = 1; m < valid.size(); ++m)
                    if (unsigned(std::popcount(m)) >= k) {
                        unsigned last = 1000;
                        bool ok = true;
                        for (unsigned j = 0; j < n; ++j)
                            if (m >> j & 1) {
                                if (last != 1000 && last + 1 != a[j])
                                    ok = false;
                                last = a[j];
                            }
                        if (ok)
                            for (unsigned t = 0; t < valid.size(); ++t)
                                if (!(t & m) && valid[t])
                                    valid[t | m] = 1;
                    }
                ck(long_streak_decomposition(a, k) == bool(valid.back()));
            }
            std::map<A, unsigned> memo;
            auto crash = [&](auto &&self, const A &s) -> unsigned {
                if (s.size() < 2)
                    return s.empty() ? 0 : s[0];
                if (memo.contains(s))
                    return memo[s];
                unsigned best = 100;
                for (unsigned i = 0; i < s.size(); ++i)
                    for (unsigned j = i + 1; j < s.size(); ++j) {
                        A b;
                        for (unsigned h = 0; h < s.size(); ++h)
                            if (h != i && h != j)
                                b.push_back(s[h]);
                        if (s[i] != s[j])
                            b.push_back(s[j] - s[i]);
                        std::sort(b.begin(), b.end());
                        best = std::min(best, self(self, b));
                    }
                return memo[s] = best;
            };
            ck(minimum_last_stone(a) == crash(crash, a));
        });
    for (unsigned n = 0; n <= 4; ++n)
        for (unsigned m = 0; m <= 4; ++m)
            words(n, 4, [&](A a) {
                words(m, 4, [&](const A &b) {
                    auto assign = [&](auto &&self, unsigned i) -> bool {
                        if (i == b.size())
                            return true;
                        if (!b[i])
                            return self(self, i + 1);
                        for (auto &c : a)
                            if (c >= b[i]) {
                                c -= b[i];
                                bool ok = self(self, i + 1);
                                c += b[i];
                                if (ok)
                                    return true;
                            }
                        return false;
                    };
                    ck(monochrome_orders_possible(a, b) == assign(assign, 0));
                });
            });
}
int main() {
    elementary();
    donate();
    partitions();
    constexpr auto M = std::numeric_limits<std::uint32_t>::max();
    ck(minimum_splash_damage_rounds(A{M, M}, M, M) == 1);
    ck(two_pile_payments(A{M, M}, M, M) == 1);
    ck(maximum_incremented_rank(A{M}, 0, M) == 2 * U(M));
    ck(!minimum_dice_sum_edits(A{4}, A{}, 3));
    ck(fair_sum_exchange_count(A(3000, M), A(3000, M)) == 9000000);
    ck(!maximum_incremented_rank(A{}, 0, 3));
    ck(minimum_squared_piles(A{M, M}, U(M) * 2) == 0);
    bool over = false;
    try {
        (void)minimum_squared_piles(A{M, M}, 0);
    } catch (const std::overflow_error &) {
        over = true;
    }
    ck(over);
    bool limit = false;
    try {
        (void)minimum_last_stone(A{M}, 100);
    } catch (const std::length_error &) {
        limit = true;
    }
    ck(limit);
    limit = false;
    try {
        (void)monochrome_orders_possible(A{1000}, A(17, 1));
    } catch (const std::length_error &) {
        limit = true;
    }
    ck(limit);
    std::cout << checks << " batch-three comparisons and boundaries passed\n";
}
