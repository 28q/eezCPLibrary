#include "daily/algorithm/CappedPeriodicProduction.hpp"
#include "daily/algorithm/OrangeHeapDays.hpp"
#include "daily/algorithm/ReplaceByWholeBagSum.hpp"
#include "daily/algorithm/UniformPileFiring.hpp"
#include "daily/algorithm/OrderedPairGcdInventory.hpp"
#include "daily/algorithm/PairedGiftEqualization.hpp"
#include "daily/algorithm/ReusableFlatDiscount.hpp"
#include "daily/algorithm/CanOpenerSelection.hpp"
#include "daily/algorithm/WildcardTwoQuotas.hpp"
#include "daily/algorithm/TrainingMultiplierBottleneck.hpp"
#include "daily/algorithm/DiversityBonusSelection.hpp"
#include "daily/algorithm/QuotaUnionRetention.hpp"
#include "daily/algorithm/BalancedColorHalfSubsets.hpp"
#include "daily/algorithm/TwoThreeScalingMeeting.hpp"
#include "daily/algorithm/LastDigitAddMeeting.hpp"
#include "daily/algorithm/DigitLengthBagMeeting.hpp"
#include <bit>
#include <iostream>
#include <queue>
#include <random>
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
        throw std::runtime_error("batch6 mismatch " + std::to_string(checks));
}
template <class F> static void words(unsigned n, unsigned high, F f, bool sort = true) {
    A a;
    auto rec = [&](auto &&self) -> void {
        if (a.size() == n) {
            f(a);
            return;
        }
        for (unsigned j = sort && !a.empty() ? a.back() : 0; j <= high; ++j) {
            a.push_back(j);
            self(self);
            a.pop_back();
        }
    };
    rec(rec);
}
static void stock() {
    for (unsigned n = 0; n <= 3; ++n)
        words(n, 3, [&](A period) {
            for (auto &v : period)
                ++v;
            words(
                n, 3,
                [&](const A &quota) {
                    A events;
                    for (unsigned j = 0; j < n; ++j)
                        for (unsigned u = 1; u <= quota[j]; ++u)
                            events.push_back(period[j] * u);
                    std::sort(events.begin(), events.end());
                    for (unsigned t = 0; t <= 12; ++t) {
                        O ans;
                        if (!t)
                            ans = 0;
                        else if (t <= events.size())
                            ans = events[t - 1];
                        ck(earliest_stock_completion(period, quota, t) == ans);
                    }
                },
                false);
        });
    A d(5000);
    for (unsigned i = 1; i < d.size(); ++i) {
        d[i] = 1 + d[i - 1];
        if (i % 2 == 0)
            d[i] = std::min(d[i], 1 + d[i / 2]);
        if (i % 3 == 0)
            d[i] = std::min(d[i], 1 + d[i / 3]);
        ck(minimum_orange_heap_days(A{i}) == d[i]);
    }
    for (unsigned n = 1; n <= 4; ++n) {
        std::map<A, unsigned> dist;
        std::queue<A> q;
        dist[A(n, 1)] = 0;
        q.push(A(n, 1));
        while (!q.empty()) {
            auto s = q.front();
            q.pop();
            unsigned z = 0;
            for (auto v : s)
                z += v;
            if (z > 11)
                continue;
            for (unsigned i = 0; i < n; ++i) {
                auto b = s;
                b[i] = z;
                std::sort(b.begin(), b.end());
                if (!dist.contains(b)) {
                    dist[b] = dist[s] + 1;
                    q.push(b);
                }
            }
        }
        words(n, 11, [&](const A &s) {
            ck(whole_sum_build_moves(s) == (dist.contains(s) ? O(dist[s]) : O{}));
        });
    }
    for (unsigned n = 0; n <= 5; ++n)
        words(n, 7, [&](const A &a) {
            auto check_order = [&](bool rev) {
                A s = a;
                unsigned count = 0;
                for (;;) {
                    unsigned pick = n;
                    for (unsigned i = 0; i < n; ++i) {
                        unsigned j = rev ? n - i - 1 : i;
                        if (s[j] >= n) {
                            pick = j;
                            break;
                        }
                    }
                    if (pick == n)
                        break;
                    ++count;
                    for (unsigned i = 0; i < n; ++i)
                        if (i == pick)
                            s[i] -= n;
                        else
                            ++s[i];
                }
                return std::pair<U, A>{count, s};
            };
            auto got = complete_pile_stabilization(a);
            ck(got == check_order(false));
            ck(got == check_order(true));
        });
    // Generate every small image independently; then test tables that do not
    // come from a source as well. The oracle uses trial divisors, not Euclid.
    auto table = [](const A &p) {
        A t;
        for (auto x : p)
            for (auto y : p) {
                unsigned g = 0;
                for (unsigned i = 1; i <= std::max(x, y); ++i)
                    if (x % i == 0 && y % i == 0)
                        g = i;
                t.push_back(g);
            }
        std::sort(t.begin(), t.end());
        return t;
    };
    for (unsigned n = 0; n <= 4; ++n) {
        std::map<A, A> images;
        words(n, 4, [&](A p) {
            auto t = table(p);
            std::reverse(p.begin(), p.end());
            images.emplace(t, p);
            std::reverse(t.begin(), t.end());
            ck(recover_ordered_gcd_bag(t) == std::optional<A>(p));
        });
        words(n * n, 4, [&](const A &t) {
            auto w = recover_ordered_gcd_bag(t);
            auto it = images.find(t);
            ck(it == images.end() ? !w : w == std::optional<A>(it->second));
        });
    }
    std::mt19937 rng(582);
    for (unsigned k = 0; k <= 250; ++k) {
        A source(k == 250 ? 500 : rng() % 30);
        for (auto &v : source)
            v = rng() % 5 == 0 ? 0 : (rng() % 2 ? rng() : rng() % 12);
        A mixed;
        for (auto x : source)
            for (auto y : source)
                mixed.push_back(std::gcd(x, y));
        std::shuffle(mixed.begin(), mixed.end(), rng);
        std::sort(source.rbegin(), source.rend());
        ck(recover_ordered_gcd_bag(mixed) == std::optional<A>(source));
    }
    for (unsigned len = 0; len <= 70; ++len) {
        unsigned n = 0;
        while ((n + 1) * (n + 1) <= len)
            ++n;
        auto w = recover_ordered_gcd_bag(A(len, 0));
        ck(n * n == len ? w == std::optional<A>(A(n, 0)) : !w);
    }
}
static void optimize() {
    for (unsigned n = 0; n <= 3; ++n)
        words(
            n, 3,
            [&](const A &a) {
                words(
                    n, 3,
                    [&](const A &b) {
                        unsigned best = 100;
                        for (unsigned x = 0; x <= 3; ++x)
                            for (unsigned y = 0; y <= 3; ++y) {
                                unsigned cost = 0;
                                bool ok = true;
                                for (unsigned i = 0; i < n; ++i) {
                                    if (a[i] < x || b[i] < y) {
                                        ok = false;
                                        break;
                                    }
                                    std::vector<A> d(a[i] - x + 1, A(b[i] - y + 1, 100));
                                    d[0][0] = 0;
                                    for (unsigned u = 0; u < d.size(); ++u)
                                        for (unsigned v = 0; v < d[u].size(); ++v) {
                                            if (u)
                                                d[u][v] = std::min(d[u][v], 1 + d[u - 1][v]);
                                            if (v)
                                                d[u][v] = std::min(d[u][v], 1 + d[u][v - 1]);
                                            if (u && v)
                                                d[u][v] = std::min(d[u][v], 1 + d[u - 1][v - 1]);
                                        }
                                    cost += d.back().back();
                                }
                                if (ok)
                                    best = std::min(best, cost);
                            }
                        ck(paired_gift_equalization(a, b) == best);
                        for (unsigned k = 0; k <= 5; ++k) {
                            auto f = b;
                            unsigned low = 100;
                            do {
                                auto train = [&](auto &&self, unsigned i, unsigned rem,
                                                 unsigned peak) -> void {
                                    if (i == n) {
                                        low = std::min(low, peak);
                                        return;
                                    }
                                    for (unsigned d = 0; d <= std::min(rem, a[i]); ++d)
                                        self(self, i + 1, rem - d,
                                             std::max(peak, (a[i] - d) * f[i]));
                                };
                                train(train, 0, k, 0);
                            } while (std::next_permutation(f.begin(), f.end()));
                            ck(minimum_trained_product_cap(a, b, k) == low);
                        }
                    },
                    true);
            },
            true);
    for (unsigned n = 0; n <= 5; ++n)
        words(n, 5, [&](const A &a) {
            for (unsigned x = 0; x <= 4; ++x)
                for (unsigned k = 0; k <= 5; ++k) {
                    unsigned best = 100;
                    auto pick = [&](auto &&self, unsigned i, unsigned rem, unsigned sum) -> void {
                        if (i == n) {
                            best = std::min(best, sum);
                            return;
                        }
                        for (unsigned d = 0; d <= rem; ++d)
                            self(self, i + 1, rem - d, sum + (a[i] > x * d ? a[i] - x * d : 0));
                    };
                    pick(pick, 0, k, 0);
                    ck(minimum_flat_coupon_total(a, x, k) == best);
                }
        });
}
static void selects() {
    for (unsigned nr = 0; nr <= 2; ++nr)
        for (unsigned nl = 0; nl <= 2; ++nl)
            for (unsigned no = 0; no <= 2; ++no)
                words(nr, 3, [&](const A &r) {
                    words(nl, 3, [&](const A &l) {
                        words(no, 3, [&](const A &o) {
                            A best(7), wild(9, 1000);
                            for (unsigned m = 0; m < (1u << (nr + nl + no)); ++m) {
                                unsigned val = 0, wr = 0, wl = 0, wo = 0, capacity = 0, locked = 0;
                                for (unsigned j = 0; j < nr; ++j)
                                    if (m >> j & 1) {
                                        val += r[j];
                                        ++wr;
                                    }
                                for (unsigned j = 0; j < nl; ++j)
                                    if (m >> (j + nr) & 1) {
                                        val += l[j];
                                        ++locked;
                                        ++wl;
                                    }
                                for (unsigned j = 0; j < no; ++j)
                                    if (m >> (j + nr + nl) & 1) {
                                        capacity += o[j];
                                        ++wo;
                                    }
                                if (capacity >= locked) {
                                    for (unsigned k = std::popcount(m); k <= 6; ++k)
                                        best[k] = std::max(best[k], val);
                                }
                                for (unsigned j = 0; j < no; ++j)
                                    if (m >> (j + nr + nl) & 1)
                                        val += o[j];
                                for (unsigned assigned = 0; assigned <= wo; ++assigned) {
                                    unsigned x = wr + assigned, y = wl + wo - assigned;
                                    if (x < 3 && y < 3) {
                                        auto &i = wild[x * 3 + y];
                                        if (i == 1000)
                                            i = val;
                                        else
                                            i = std::max(i, val);
                                    }
                                }
                            }
                            for (unsigned k = 0; k < 7; ++k)
                                ck(maximum_openable_can_value(r, l, o, k) == best[k]);
                            for (unsigned x = 0; x < 3; ++x)
                                for (unsigned y = 0; y < 3; ++y)
                                    ck(maximum_wildcard_quota_sum(r, l, o, x, y) ==
                                       (wild[x * 3 + y] == 1000 ? O{} : O(wild[x * 3 + y])));
                        });
                    });
                });
    for (unsigned n = 0; n <= 4; ++n)
        words(n, 3, [&](const A &v) {
            words(
                n, 2,
                [&](const A &l) {
                    A best(n + 1);
                    for (unsigned mask = 0; mask < (1u << n); ++mask) {
                        std::set<unsigned> s;
                        unsigned sum = 0;
                        for (unsigned i = 0; i < n; ++i)
                            if (mask >> i & 1) {
                                s.insert(l[i]);
                                sum += v[i];
                            }
                        sum += s.size() * s.size();
                        auto &z = best[std::popcount(mask)];
                        z = std::max(z, sum);
                    }
                    for (unsigned k = 0; k <= n; ++k)
                        ck(maximum_diversity_square_score(l, v, k) == best[k]);
                },
                false);
        });
    for (unsigned n = 0; n <= 4; ++n)
        for (unsigned m = 0; m <= 4; ++m)
            words(n, 3, [&](const A &a) {
                words(m, 3, [&](const A &b) {
                    A best((n + 1) * (m + 1));
                    for (unsigned x = 0; x < (1u << n); ++x)
                        for (unsigned y = 0; y < (1u << m); ++y) {
                            std::set<unsigned> s;
                            for (unsigned i = 0; i < n; ++i)
                                if (x >> i & 1)
                                    s.insert(a[i]);
                            for (unsigned i = 0; i < m; ++i)
                                if (y >> i & 1)
                                    s.insert(b[i]);
                            auto &q = best[std::popcount(x) * (m + 1) + std::popcount(y)];
                            q = std::max<unsigned>(q, s.size());
                        }
                    for (unsigned i = 0; i <= n; ++i)
                        for (unsigned j = 0; j <= m; ++j)
                            ck(maximum_retained_union(a, b, i, j) == best[i * (m + 1) + j]);
                });
            });
}
static void meeting() {
    for (unsigned d = 0; d <= 5; ++d)
        words(d, 3, [&](const A &freq) {
            A label;
            for (unsigned i = 0; i < d; ++i)
                for (unsigned j = 0; j < freq[i]; ++j)
                    label.push_back(i);
            unsigned n = label.size(), ways = 0;
            if (n % 2 == 0)
                for (unsigned m = 0; m < (1u << n); ++m)
                    if (unsigned(std::popcount(m)) * 2 == n) {
                        std::set<unsigned> x, y;
                        for (unsigned j = 0; j < n; ++j)
                            ((m >> j & 1) ? x : y).insert(label[j]);
                        ways += x.size() == y.size();
                    }
            for (unsigned mod : {1u, 2u, 6u, 97u, 4294967295u})
                ck(equal_palette_half_selections(freq, mod) == ways % mod);
        });
    for (unsigned n = 0; n <= 4; ++n)
        words(n, 14, [&](const A &a) {
            std::map<unsigned, std::pair<unsigned, unsigned>> reach;
            for (auto v : a) {
                if (!v)
                    continue;
                std::queue<unsigned> q;
                q.push(v);
                std::map<unsigned, unsigned> d;
                d[v] = 0;
                while (!q.empty()) {
                    unsigned x = q.front();
                    q.pop();
                    ++reach[x].first;
                    reach[x].second += d[x];
                    for (auto m : {2u, 3u})
                        if (x * m <= 196 && !d.contains(x * m)) {
                            d[x * m] = d[x] + 1;
                            q.push(x * m);
                        }
                }
            }
            std::optional<std::pair<U, U>> ans;
            if (!n)
                ans = std::pair<U, U>{1, 0};
            else
                for (auto [v, res] : reach)
                    if (res.first == n && (!ans || ans->second > res.second))
                        ans = std::pair<U, U>{v, res.second};
            ck(multiply_two_three_meeting(a) == ans);
        });
    for (unsigned n = 0; n <= 4; ++n)
        words(n, 24, [&](const A &a) {
            std::map<unsigned, std::pair<unsigned, unsigned>> hits;
            for (auto v : a) {
                unsigned steps = 0;
                while (v <= 250) {
                    ++hits[v].first;
                    hits[v].second += steps++;
                    if (v % 10 == 0)
                        break;
                    v += v % 10;
                }
            }
            std::optional<std::pair<U, U>> ans;
            if (!n)
                ans = std::pair<U, U>{0, 0};
            else
                for (auto [v, r] : hits)
                    if (r.first == n) {
                        ans = std::pair<U, U>{v, r.second};
                        break;
                    }
            ck(last_digit_add_meeting(a) == ans);
        });
    for (unsigned n = 0; n <= 3; ++n) {
        std::vector<unsigned> alphabet{1, 2, 3, 7, 10, 123, 99};
        words(n, 6, [&](A a) {
            for (auto &x : a)
                x = alphabet[x];
            std::sort(a.begin(), a.end());
            auto visit = [&](A s) {
                std::queue<A> q;
                std::map<A, unsigned> d;
                q.push(s);
                d[s] = 0;
                while (!q.empty()) {
                    auto x = q.front();
                    q.pop();
                    for (unsigned i = 0; i < n; ++i) {
                        auto y = x;
                        y[i] = std::to_string(y[i]).size();
                        std::sort(y.begin(), y.end());
                        if (!d.contains(y)) {
                            d[y] = d[x] + 1;
                            q.push(y);
                        }
                    }
                }
                return d;
            };
            auto left = visit(a);
            words(n, 6, [&](A b) {
                for (auto &x : b)
                    x = alphabet[x];
                std::sort(b.begin(), b.end());
                unsigned best = 100;
                for (auto &[x, c] : visit(b))
                    if (left.contains(x))
                        best = std::min(best, c + left[x]);
                ck(digit_length_meeting_cost(a, b) == best);
            });
        });
    }
}
int main() {
    stock();
    optimize();
    selects();
    meeting();
    constexpr auto M = std::numeric_limits<std::uint32_t>::max();
    ck(earliest_stock_completion(A{M}, A{M}, M) == U(M) * M);
    ck(whole_sum_build_moves(A{1, M}) == M - 1);
    ck(complete_pile_stabilization(A{M}).first == M);
    ck(recover_ordered_gcd_bag(A{M, M, M, 0}) == std::optional<A>(A{M, 0}));
    ck(minimum_trained_product_cap(A{M}, A{M}, 0) == U(M) * M);
    ck(minimum_flat_coupon_total(A{M, M}, M, std::numeric_limits<U>::max()) == 0);
    ck(equal_palette_half_selections(A(60, 1), 4294967295u) ==
       U(118264581564861424ULL) % 4294967295u);
    ck(last_digit_add_meeting(A{M, M})->first == M);
    ck(!digit_length_meeting_cost(A{0}, A{1}));
    ck(digit_length_meeting_cost(A{M}, A{2}) == 2);
    std::cout << checks << " batch-six comparisons and boundaries passed\n";
}
