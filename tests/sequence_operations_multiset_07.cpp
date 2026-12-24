#include "daily/algorithm/LargestPileStrikeOrder.hpp"
#include "daily/algorithm/RangeWidthPeeling.hpp"
#include "daily/algorithm/UniformRainbowSquads.hpp"
#include "daily/algorithm/HalvingSpellBudget.hpp"
#include "daily/algorithm/ReusableAndThrownTools.hpp"
#include "daily/algorithm/RadixPaymentChange.hpp"
#include "daily/algorithm/TwoTraitDominancePairs.hpp"
#include "daily/algorithm/ValueSeparatedBoxes.hpp"
#include "daily/algorithm/VatUpgradePour.hpp"
#include "daily/algorithm/SingleSupplierPackageWaste.hpp"
#include "daily/algorithm/ProportionalWageSelection.hpp"
#include "daily/algorithm/ClassSuccessAllocation.hpp"
#include "daily/algorithm/MinimumFreshLabelSum.hpp"
#include "daily/algorithm/TwoForbiddenDivisorSets.hpp"
#include "daily/algorithm/WeightedMajorityFlips.hpp"
#include "daily/algorithm/EqualAverageBipartition.hpp"
#include <bit>
#include <iostream>
#include <queue>
#include <set>
#include <string>
using A = std::vector<std::uint32_t>;
using U = std::uint64_t;
using O = std::optional<U>;
using namespace eez::daily;
static U checks = 0;
static void ck(bool b) {
    ++checks;
    if (!b)
        throw std::runtime_error("batch7 mismatch " + std::to_string(checks));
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
static void peelgroups() {
    for (unsigned n = 0; n <= 6; ++n)
        words(n, 4, [&](const A &a) {
            for (unsigned k = 1; k <= 5; ++k) {
                auto b = a;
                std::vector<std::size_t> order;
                while (!b.empty()) {
                    auto it = std::max_element(b.begin(), b.end());
                    if (!*it)
                        break;
                    if (*it > k)
                        *it -= k;
                    else {
                        *it = 0;
                        order.push_back(it - b.begin());
                    }
                }
                ck(largest_pile_elimination_order(a, k) == order);
            }
            unsigned best = 1000;
            auto p = a;
            do {
                unsigned total = 0;
                for (unsigned i = 0; i < n; ++i) {
                    auto [l, r] = std::minmax_element(p.begin() + i, p.end());
                    total += *r - *l;
                }
                best = std::min(best, total);
            } while (std::next_permutation(p.begin(), p.end()));
            ck(minimum_peeling_width_sum(a) == best);
            unsigned team = 0;
            for (unsigned x = 0; x < (1u << n); ++x)
                for (unsigned y = 0; y < (1u << n); ++y)
                    if (!(x & y) && std::popcount(x) == std::popcount(y)) {
                        std::set<unsigned> sx, sy;
                        for (unsigned i = 0; i < n; ++i) {
                            if (x >> i & 1)
                                sx.insert(a[i]);
                            if (y >> i & 1)
                                sy.insert(a[i]);
                        }
                        if (sx.size() <= 1 && sy.size() == unsigned(std::popcount(y)))
                            team = std::max(team, unsigned(std::popcount(x)));
                    }
            ck(maximum_uniform_rainbow_squads(a) == team);
            for (unsigned d = 0; d <= 4; ++d) {
                std::vector<std::vector<unsigned>> bins;
                unsigned smallest = n;
                auto place = [&](auto &&self, unsigned i) -> void {
                    if (i == n) {
                        smallest = std::min<unsigned>(smallest, bins.size());
                        return;
                    }
                    for (unsigned j = 0; j < bins.size(); ++j) {
                        bool safe = true;
                        for (auto x : bins[j])
                            if (a[i] - x < d)
                                safe = false;
                        if (!safe)
                            continue;
                        bins[j].push_back(a[i]);
                        self(self, i + 1);
                        bins[j].pop_back();
                    }
                    bins.push_back({a[i]});
                    self(self, i + 1);
                    bins.pop_back();
                };
                place(place, 0);
                auto [k, owner] = minimum_value_separated_boxes(a, d);
                ck(k == smallest && owner.size() == n);
                for (unsigned i = 0; i < n; ++i) {
                    ck(owner[i] < k);
                    for (unsigned j = 0; j < i; ++j)
                        if (owner[i] == owner[j])
                            ck(a[i] - a[j] >= d);
                }
            }
        });
}
static void magic() {
    for (unsigned hp = 0; hp <= 25; ++hp)
        for (unsigned c = 0; c <= 5; ++c)
            for (unsigned d = 0; d <= 5; ++d)
                for (unsigned h = 0; h <= 3; ++h)
                    for (unsigned s = 0; s <= 3; ++s) {
                        O ans;
                        auto attack = [&](auto &&self, unsigned x, unsigned u, unsigned v) -> void {
                            if (!x) {
                                unsigned t = u + v;
                                if (!ans || *ans > t)
                                    ans = t;
                                return;
                            }
                            if (u < h)
                                self(self, x / 2 + c, u + 1, v);
                            if (v < s)
                                self(self, x > d ? x - d : 0, u, v + 1);
                        };
                        attack(attack, hp, 0, 0);
                        ck(minimum_bounded_spells(hp, c, d, h, s) == ans);
                    }
    for (unsigned n = 0; n <= 3; ++n)
        words(n, 3, [&](const A &a) {
            words(
                n, 3,
                [&](const A &b) {
                    for (unsigned hp = 0; hp <= 8; ++hp) {
                        std::vector<std::vector<unsigned>> d(1u << n, A(hp + 1, 200));
                        d.back()[hp] = 0;
                        for (unsigned m = d.size(); m-- > 0;)
                            for (unsigned life = hp + 1; life-- > 1;)
                                if (d[m][life] < 200) {
                                    for (unsigned j = 0; j < n; ++j)
                                        if (m >> j & 1) {
                                            auto touch = [&](unsigned mask, unsigned value) {
                                                unsigned r = life > value ? life - value : 0;
                                                d[mask][r] = std::min(d[mask][r], d[m][life] + 1);
                                            };
                                            touch(m, a[j]);
                                            touch(m ^ (1u << j), b[j]);
                                        }
                                }
                        unsigned best = 200;
                        for (auto &row : d)
                            best = std::min(best, row[0]);
                        ck(minimum_swing_throw_attacks(a, b, hp) == (best == 200 ? O{} : O(best)));
                    }
                },
                false);
        });
    for (unsigned b = 2; b <= 10; ++b) {
        A powers{1};
        while (powers.back() < 100)
            powers.push_back(powers.back() * b);
        const int bound = 4 * int(powers.back());
        std::vector<int> d(2 * bound + 1, -1);
        std::queue<int> q;
        q.push(0);
        d[bound] = 0;
        while (!q.empty()) {
            int x = q.front();
            q.pop();
            for (int v : powers)
                for (int step : {v, -v})
                    if (std::abs(x + step) <= bound && d[bound + x + step] == -1) {
                        d[bound + x + step] = d[bound + x] + 1;
                        q.push(x + step);
                    }
        }
        for (unsigned x = 0; x <= 100; ++x) {
            A digits;
            for (unsigned y = x; y; y /= b)
                digits.push_back(y % b);
            ck(minimum_radix_coin_actions(digits, b) == unsigned(d[x + bound]));
        }
    }
}
static unsigned rnd = 137;
static unsigned take(unsigned cap) {
    rnd ^= rnd << 13;
    rnd ^= rnd >> 17;
    rnd ^= rnd << 5;
    return rnd % cap;
}
static void dimension() {
    for (unsigned test = 0; test < 3500; ++test) {
        unsigned n = take(7), m = take(7);
        A a(n), b(n), x(m), y(m);
        for (auto *p : {&a, &b, &x, &y})
            for (auto &v : *p)
                v = take(5);
        A states(1u << m);
        for (unsigned i = 0; i < n; ++i) {
            auto next = states;
            for (unsigned mask = 0; mask < states.size(); ++mask)
                for (unsigned j = 0; j < m; ++j)
                    if (!(mask >> j & 1) && a[i] < x[j] && b[i] < y[j])
                        next[mask | 1u << j] = std::max(next[mask | 1u << j], states[mask] + 1);
            states = next;
        }
        auto pairs = strict_dominance_bag_pairs(a, b, x, y);
        ck(pairs.size() == *std::max_element(states.begin(), states.end()));
        std::set<std::size_t> l, r;
        for (auto [i, j] : pairs)
            ck(i < n && j < m && a[i] < x[j] && b[i] < y[j] && l.insert(i).second &&
               r.insert(j).second);
    }
    for (unsigned n = 0; n <= 3; ++n)
        words(
            n, 3,
            [&](A a) {
                words(
                    n, 5,
                    [&](const A &v) {
                        unsigned best = 100;
                        A c = a;
                        auto widen = [&](auto &&self, unsigned i, unsigned cost) -> void {
                            if (i == n) {
                                unsigned pours = 0;
                                for (unsigned j = 0; j < n; ++j) {
                                    if (!v[j])
                                        continue;
                                    if (!c[j])
                                        return;
                                    unsigned water = 0, t = 0;
                                    while (water < v[j]) {
                                        water += c[j];
                                        ++t;
                                    }
                                    pours = std::max(pours, t);
                                }
                                best = std::min(best, cost + pours);
                                return;
                            }
                            for (unsigned x = a[i]; x <= std::max(a[i], v[i]); ++x) {
                                c[i] = x;
                                self(self, i + 1, cost + x - a[i]);
                            }
                        };
                        widen(widen, 0, 0);
                        ck(minimum_vat_actions(a, v) == best);
                    },
                    false);
            },
            true);
    for (unsigned n = 0; n < 5; ++n)
        words(n, 5, [&](const A &a) {
            for (unsigned t = 0; t < 30; ++t) {
                std::vector<A> bins(take(5));
                for (auto &b : bins) {
                    b.resize(take(5));
                    for (auto &x : b)
                        x = take(8);
                }
                std::optional<std::pair<std::size_t, U>> expect;
                for (unsigned i = 0; i < bins.size(); ++i) {
                    unsigned cost = 0;
                    bool good = true;
                    for (auto x : a) {
                        unsigned box = 100;
                        for (auto v : bins[i])
                            if (v >= x)
                                box = std::min(box, v);
                        if (box == 100)
                            good = false;
                        cost += box - x;
                    }
                    if (good && (!expect || cost < expect->second))
                        expect = std::pair<std::size_t, U>{i, cost};
                }
                ck(minimum_supplier_waste(a, bins) == expect);
            }
        });
}
static void fractions() {
    for (unsigned test = 0; test < 2000; ++test) {
        unsigned n = take(8), k = take(n + 2);
        A q(n), w(n);
        for (auto &v : q)
            v = take(9) + 1;
        for (auto &v : w)
            v = take(13);
        std::optional<std::pair<U, U>> best;
        for (unsigned m = 0; m < (1u << n); ++m)
            if (unsigned(std::popcount(m)) == k) {
                unsigned sum = 0, x = 0, y = 1;
                for (unsigned j = 0; j < n; ++j)
                    if (m >> j & 1) {
                        sum += q[j];
                        if (w[j] * y > x * q[j]) {
                            x = w[j];
                            y = q[j];
                        }
                    }
                x *= sum;
                unsigned g = std::gcd(x, y);
                x /= g;
                y /= g;
                if (!best || x * best->second < y * best->first)
                    best = std::pair<U, U>{x, y};
            }
        ck(minimum_proportional_pay(q, w, k) == best);
    }
    for (unsigned test = 0; test < 1000; ++test) {
        unsigned n = 1 + take(5), e = take(7);
        A p(n), t(n), add(n);
        for (unsigned i = 0; i < n; ++i) {
            t[i] = 1 + take(6);
            p[i] = take(t[i] + 1);
        }
        auto ratio = [&](const A &a) {
            U x = 0, y = 1;
            for (unsigned i = 0; i < n; ++i) {
                unsigned den = t[i] + a[i], num = p[i] + a[i];
                x = x * den + U(num) * y;
                y *= den;
                auto g = std::gcd(x, y);
                x /= g;
                y /= g;
            }
            return std::pair{x, y};
        };
        std::pair<U, U> best{0, 1};
        auto go = [&](auto &&self, unsigned i, unsigned left) -> void {
            if (i == n) {
                if (left)
                    return;
                auto [x, y] = ratio(add);
                if (x * best.second > best.first * y)
                    best = {x, y};
                return;
            }
            for (unsigned k = 0; k <= left; ++k) {
                add[i] = k;
                self(self, i + 1, left - k);
            }
        };
        go(go, 0, e);
        auto got = optimal_success_additions(p, t, e);
        U quota = 0;
        for (auto v : got)
            quota += v;
        ck(got.size() == n && quota == e && ratio(got) == best);
    }
}
static void bags() {
    for (unsigned n = 0; n <= 5; ++n)
        words(n, 6, [&](const A &a) {
            for (unsigned k = 0; k <= 8; ++k) {
                unsigned count = 0, sum = 0;
                for (unsigned i = 1; count < k; ++i)
                    if (std::find(a.begin(), a.end(), i) == a.end()) {
                        ++count;
                        sum += i;
                    }
                ck(minimum_fresh_positive_sum(a, k) == sum);
            }
        });
    for (unsigned a = 1; a <= 5; ++a)
        for (unsigned b = 1; b <= 5; ++b)
            for (unsigned x = 0; x <= 4; ++x)
                for (unsigned y = 0; y <= 4; ++y) {
                    std::set<std::pair<unsigned, unsigned>> ok{{0, 0}};
                    O best;
                    for (unsigned t = 0; t <= 20; ++t) {
                        if (ok.contains({x, y})) {
                            best = t;
                            break;
                        }
                        auto nxt = ok;
                        for (auto [i, j] : ok) {
                            if (i < x && (t + 1) % a)
                                nxt.emplace(i + 1, j);
                            if (j < y && (t + 1) % b)
                                nxt.emplace(i, j + 1);
                        }
                        ok.swap(nxt);
                    }
                    ck(minimum_avoiding_set_maximum(x, y, a, b) == best);
                }
    for (unsigned test = 0; test < 3000; ++test) {
        unsigned n = take(7);
        A a(n), b(n), w(n);
        unsigned W = 0;
        for (unsigned i = 0; i < n; ++i) {
            a[i] = take(4);
            b[i] = take(4);
            w[i] = take(5);
            W += w[i];
        }
        O best;
        auto go = [&](auto &&self, unsigned i, unsigned cost, unsigned sum) -> void {
            if (i == n) {
                if (sum * 2 > W && (!best || cost < *best))
                    best = cost;
                return;
            }
            for (unsigned k = 0; k <= b[i]; ++k)
                self(self, i + 1, cost + k, sum + ((a[i] + k > b[i] - k) ? w[i] : 0));
        };
        go(go, 0, 0, 0);
        ck(minimum_weighted_majority_flips(a, b, w) == best);
    }
    for (unsigned n = 0; n <= 9; ++n)
        words(n, 5, [&](const A &a) {
            unsigned total = 0;
            for (auto x : a)
                total += x;
            bool exists = false;
            unsigned full = (1u << n) - 1;
            for (unsigned m = 1; m < full && !exists; ++m) {
                unsigned s = 0;
                for (unsigned i = 0; i < n; ++i)
                    if (m >> i & 1)
                        s += a[i];
                if (s * n == unsigned(std::popcount(m)) * total)
                    exists = true;
            }
            auto w = same_average_bag_subset(a);
            ck(bool(w) == exists);
            if (w) {
                U s = 0;
                std::set<std::size_t> seen;
                for (auto i : *w) {
                    ck(i < n && seen.insert(i).second);
                    s += a[i];
                }
                ck(!w->empty() && w->size() < n && s * n == w->size() * total);
            }
        });
}
int main() {
    peelgroups();
    magic();
    dimension();
    fractions();
    bags();
    constexpr auto M = std::numeric_limits<std::uint32_t>::max();
    ck(minimum_bounded_spells(M, 0, 0, M, 0) == 32);
    ck(minimum_swing_throw_attacks(A{1}, A{0}, std::numeric_limits<U>::max()) ==
       std::numeric_limits<U>::max());
    ck(minimum_radix_coin_actions(A{M - 1}, M) == 2);
    ck(minimum_fresh_positive_sum(A{}, M) == U(M) * (U(M) + 1) / 2);
    ck(minimum_avoiding_set_maximum(M, M, 2, 2) == 4 * U(M) - 1);
    ck(maximum_uniform_rainbow_squads(A{}) == 0);
    ck(minimum_vat_actions(A{0}, A{M}) > 0);
    bool cap = false;
    try {
        (void)minimum_vat_actions(A{0}, A{M}, 0);
    } catch (const std::length_error &) {
        cap = true;
    }
    ck(cap);
    ck(same_average_bag_subset(A(32, M))->size() > 0);
    bool large = false;
    try {
        (void)minimum_proportional_pay(A(4, M), A(4, M), 1);
    } catch (const std::length_error &) {
        large = true;
    }
    ck(large);
    std::cout << checks << " batch-seven comparisons and boundaries passed\n";
}
