#include "daily/algorithm/BagEditTariff.hpp"
#include "daily/algorithm/StepMatchedBags.hpp"
#include "daily/algorithm/TwoReadersBookSchedule.hpp"
#include "daily/algorithm/RequestedGroupSizes.hpp"
#include "daily/algorithm/ThresholdVoucherAssignment.hpp"
#include "daily/algorithm/CheapestFreeBundles.hpp"
#include "daily/algorithm/BottleLiquidConsolidation.hpp"
#include "daily/algorithm/UnorderedCapacityBins.hpp"
#include "daily/algorithm/UniformCooldownBag.hpp"
#include "daily/algorithm/AlternatingHitBudget.hpp"
#include "daily/algorithm/GuaranteedMonochromeDraws.hpp"
#include "daily/algorithm/SingleRecipeProduction.hpp"
#include "daily/algorithm/SurplusColorBarter.hpp"
#include "daily/algorithm/CyclicGestureMatches.hpp"
#include "daily/algorithm/TwoMinimumCookieMix.hpp"
#include "daily/algorithm/ResidueMexPromotion.hpp"
#include <bit>
#include <iostream>
#include <queue>
#include <set>
#include <string>
using A = std::vector<std::uint32_t>;
using U = std::uint64_t;
using O = std::optional<U>;
using namespace eez::daily;
static unsigned long long checks = 0;
static void ck(bool b) {
    ++checks;
    if (!b)
        throw std::runtime_error("batch5 mismatch " + std::to_string(checks));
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
static void edits() {
    for (unsigned n = 0; n <= 4; ++n)
        for (unsigned m = 0; m <= 4; ++m)
            words(n, 3, [&](const A &a) {
                words(m, 3, [&](const A &b) {
                    for (unsigned ins = 0; ins < 3; ++ins)
                        for (unsigned del = 1; del < 3; ++del)
                            for (unsigned sub = 0; sub < 4; ++sub) {
                                std::vector<unsigned> opt(1u << m, 100);
                                opt[0] = 0;
                                for (auto x : a) {
                                    std::vector<unsigned> nxt(opt.size(), 100);
                                    for (unsigned mask = 0; mask < opt.size(); ++mask) {
                                        nxt[mask] = std::min(nxt[mask], opt[mask] + del);
                                        for (unsigned j = 0; j < m; ++j)
                                            if (!(mask >> j & 1))
                                                nxt[mask | 1u << j] =
                                                    std::min(nxt[mask | 1u << j],
                                                             opt[mask] + (x == b[j] ? 0 : sub));
                                    }
                                    opt.swap(nxt);
                                }
                                unsigned best = 100;
                                for (unsigned mask = 0; mask < opt.size(); ++mask)
                                    best =
                                        std::min(best, opt[mask] + (m - std::popcount(mask)) * ins);
                                ck(minimum_multiset_edit_cost(a, b, ins, del, sub) == best);
                            }
                    for (unsigned h = 0; h <= 4; ++h)
                        for (bool up : {false, true}) {
                            O ans;
                            if (n == m) {
                                auto match = b;
                                do {
                                    bool ok = true;
                                    unsigned c = 0;
                                    for (unsigned i = 0; i < n; ++i) {
                                        unsigned diff =
                                            std::max(a[i], match[i]) - std::min(a[i], match[i]);
                                        if (!diff)
                                            continue;
                                        if (!h || diff % h || (up && match[i] < a[i])) {
                                            ok = false;
                                            break;
                                        }
                                        c += diff / h;
                                    }
                                    if (ok && (!ans || *ans > c))
                                        ans = c;
                                } while (std::next_permutation(match.begin(), match.end()));
                            }
                            ck(minimum_step_bag_moves(a, b, h, up) == ans);
                        }
                });
            });
}
static void assignments() {
    // Enumerate start orders of all 2N reader/book operations, allowing
    // different book orders and idle time. Each resource starts its next
    // scheduled task at max(reader free time, book free time).
    auto replay = [](const A &t) {
        auto p = schedule_two_readers(t);
        ck(p.start[0].size() == t.size() && p.start[1].size() == t.size());
        U end = 0;
        for (auto &row : p.start) {
            std::vector<std::pair<U, U>> slots;
            for (std::size_t i = 0; i < t.size(); ++i)
                if (t[i]) {
                    slots.emplace_back(row[i], row[i] + t[i]);
                    end = std::max(end, row[i] + t[i]);
                }
            std::sort(slots.begin(), slots.end());
            for (std::size_t j = 1; j < slots.size(); ++j)
                ck(slots[j - 1].second <= slots[j].first);
        }
        for (std::size_t i = 0; i < t.size(); ++i)
            ck(!t[i] || p.start[0][i] + t[i] <= p.start[1][i] ||
               p.start[1][i] + t[i] <= p.start[0][i]);
        ck(end == p.finish);
        return end;
    };
    for (unsigned n = 0; n <= 4; ++n)
        words(n, 5, [&](const A &t) {
            std::array<U, 2> readers{};
            std::vector<U> books(n);
            U best = std::numeric_limits<U>::max();
            auto rec = [&](auto &&self, unsigned used) -> void {
                if (used == ((1u << (2 * n)) - 1)) {
                    best = std::min(best, std::max(readers[0], readers[1]));
                    return;
                }
                for (unsigned r = 0; r < 2; ++r)
                    for (unsigned j = 0; j < n; ++j) {
                        unsigned bit = 1u << (r * n + j);
                        if (used & bit)
                            continue;
                        auto x = readers[r], y = books[j], next = std::max(x, y) + t[j];
                        if (next >= best)
                            continue;
                        readers[r] = books[j] = next;
                        self(self, used | bit);
                        readers[r] = x;
                        books[j] = y;
                    }
            };
            rec(rec, 0);
            ck(replay(t) == best);
        });
    constexpr auto W = std::numeric_limits<std::uint32_t>::max();
    ck(replay(A{W, 2, 1}) == 2 * U(W));
    ck(replay(A(200000, W)) == U(200000) * W);
    for (unsigned n = 0; n <= 7; ++n)
        words(n, 4, [&](const A &a) {
            auto groups = requested_size_teams(a);
            unsigned real = 0;
            std::vector<bool> used(n);
            for (auto g : groups)
                for (auto i : g) {
                    ck(i < n && !used[i] && a[i] == g.size());
                    used[i] = true;
                    ++real;
                }
            std::vector<unsigned> d(1u << n);
            for (unsigned m = 1; m < d.size(); ++m) {
                for (unsigned t = m; t; t = (t - 1) & m) {
                    bool fits = true;
                    unsigned size = std::popcount(t);
                    for (unsigned j = 0; j < n; ++j)
                        if ((t >> j & 1) && a[j] != size)
                            fits = false;
                    d[m] = std::max(d[m], d[m ^ t] + (fits ? size : 0));
                }
            }
            ck(d.back() == real);
        });
}
static void shopping() {
    for (unsigned n = 0; n <= 4; ++n)
        words(n, 5, [&](const A &a) {
            for (unsigned u = 0; u <= 2; ++u)
                for (unsigned v = 0; v <= 2; ++v)
                    for (unsigned x = 0; x <= u; ++x)
                        for (unsigned y = 0; y <= v; ++y) {
                            unsigned total = 0;
                            for (auto price : a)
                                total += price;
                            unsigned best = total;
                            A low{u, v}, dis{x, y};
                            auto coupons = [&](auto &&self, unsigned k, unsigned mask,
                                               unsigned cost) -> void {
                                if (k == 2) {
                                    best = std::min(best, cost);
                                    return;
                                }
                                self(self, k + 1, mask, cost);
                                for (unsigned j = 0; j < a.size(); ++j)
                                    if (!(mask >> j & 1) && low[k] <= a[j])
                                        self(self, k + 1, mask | 1u << j, cost - dis[k]);
                            };
                            coupons(coupons, 0, 0, total);
                            ck(minimum_voucher_checkout(a, low, dis) == best);
                        }
        });
    for (unsigned n = 0; n <= 7; ++n)
        words(n, 4, [&](const A &a) {
            for (unsigned k = 1; k <= 4; ++k)
                for (unsigned f = 0; f <= k; ++f) {
                    std::vector<unsigned> d(1u << n);
                    unsigned sum = 0;
                    for (auto x : a)
                        sum += x;
                    for (unsigned m = 1; m < d.size(); ++m)
                        for (unsigned t = m; t; t = (t - 1) & m)
                            if (unsigned(std::popcount(t)) == k) {
                                unsigned sav = 0, count = 0;
                                for (unsigned j = 0; j < n; ++j)
                                    if ((t >> j & 1) && count++ < f)
                                        sav += a[j];
                                d[m] = std::max(d[m], d[m ^ t] + sav);
                            }
                    ck(minimum_bundle_receipt(a, k, f) == sum - d.back());
                }
        });
}
static void stocks() {
    for (unsigned n = 0; n <= 4; ++n)
        words(
            n, 4,
            [&](const A &cap) {
                words(
                    n, 4,
                    [&](const A &w) {
                        unsigned total = 0;
                        for (unsigned j = 0; j < n; ++j) {
                            if (w[j] > cap[j])
                                return;
                            total += w[j];
                        }
                        std::pair<U, U> ans{100, 100};
                        for (unsigned mask = 0; mask < (1u << n); ++mask) {
                            unsigned c = 0, v = 0;
                            for (unsigned j = 0; j < n; ++j)
                                if (mask >> j & 1) {
                                    c += cap[j];
                                    v += w[j];
                                }
                            if (c >= total)
                                ans =
                                    std::min(ans, std::pair<U, U>{std::popcount(mask), total - v});
                        }
                        ck(minimum_remaining_bottles(cap, w) == ans);
                    },
                    false);
            },
            true);
    for (unsigned n = 0; n <= 7; ++n)
        words(n, 4, [&](const A &a) {
            for (unsigned c = 0; c <= 7; ++c) {
                unsigned best = 100;
                A loads;
                auto rec = [&](auto &&self, unsigned i) -> void {
                    if (i == n) {
                        best = std::min<unsigned>(best, loads.size());
                        return;
                    }
                    if (a[i] > c)
                        return;
                    for (unsigned j = 0; j < loads.size(); ++j)
                        if (loads[j] + a[i] <= c) {
                            loads[j] += a[i];
                            self(self, i + 1);
                            loads[j] -= a[i];
                        }
                    loads.push_back(a[i]);
                    self(self, i + 1);
                    loads.pop_back();
                };
                rec(rec, 0);
                ck(minimum_capacity_bin_count(a, c) == (best == 100 ? O{} : O(best)));
            }
            for (unsigned cooldown = 0; cooldown <= 4; ++cooldown) {
                auto perm = a;
                unsigned best = 1000;
                do {
                    std::vector<int> last(5, -100);
                    int tim = 0;
                    for (auto x : perm) {
                        tim = std::max(tim, last[x] + int(cooldown) + 1);
                        last[x] = tim++;
                    }
                    best = std::min<unsigned>(best, tim);
                } while (std::next_permutation(perm.begin(), perm.end()));
                ck(minimum_cooldown_time(a, cooldown) == best);
            }
        });
}
static void gameplay() {
    for (unsigned n = 0; n <= 3; ++n)
        words(n, 6, [&](A hp) {
            for (auto &x : hp)
                ++x;
            for (unsigned a = 1; a <= 4; ++a)
                for (unsigned b = 0; b <= 4; ++b) {
                    std::vector<unsigned> points(7);
                    for (auto x : hp) {
                        std::vector<unsigned> cost;
                        auto play = [&](auto &&self, unsigned h, unsigned spent) -> void {
                            if (h <= a) {
                                cost.push_back(spent);
                                return;
                            }
                            h -= a;
                            if (h > b)
                                self(self, h - b, spent);
                            self(self, h, spent + 1);
                        };
                        play(play, x, 0);
                        auto next = points;
                        for (auto d : cost)
                            for (unsigned j = d; j < points.size(); ++j)
                                next[j] = std::max(next[j], 1 + points[j - d]);
                        points.swap(next);
                    }
                    for (unsigned k = 0; k < points.size(); ++k)
                        ck(maximum_last_hits(hp, a, b, k) == points[k]);
                }
        });
    for (unsigned n = 0; n <= 4; ++n)
        words(n, 5, [&](const A &a) {
            for (unsigned h = 1; h <= 4; ++h) {
                std::vector<unsigned> worst(30, 1000);
                auto take = [&](auto &&self, unsigned i, unsigned s, unsigned g) -> void {
                    if (i == n) {
                        worst[s] = std::min(worst[s], g);
                        return;
                    }
                    for (unsigned x = 0; x <= a[i]; ++x)
                        self(self, i + 1, s + x, g + x / h);
                };
                take(take, 0, 0, 0);
                for (unsigned k = 0; k <= 7; ++k) {
                    O ans;
                    for (unsigned t = 0; t < worst.size(); ++t)
                        if (worst[t] != 1000 && worst[t] >= k) {
                            ans = t;
                            break;
                        }
                    ck(guaranteed_monochrome_groups(a, h, k) == ans);
                }
            }
        });
    for (unsigned n = 0; n <= 4; ++n)
        words(n, 6, [&](const A &p) {
            for (unsigned h = 0; h <= 15; ++h) {
                auto a = p;
                unsigned count = 0;
                while (a.size() >= 2 && *std::min_element(a.begin(), a.end()) < h) {
                    std::sort(a.begin(), a.end());
                    unsigned mix = a[0] + 2 * a[1];
                    a.erase(a.begin(), a.begin() + 2);
                    a.push_back(mix);
                    ++count;
                }
                O ans;
                if (a.empty() || *std::min_element(a.begin(), a.end()) >= h)
                    ans = count;
                ck(minimum_cookie_mixes(p, h) == ans);
            }
        });
}
static void groceries() {
    words(
        2, 3,
        [&](const A &rec) {
            words(
                2, 3,
                [&](const A &stock) {
                    words(
                        2, 3,
                        [&](const A &price) {
                            for (unsigned budget = 0; budget <= 6; ++budget) {
                                bool free = true;
                                for (unsigned i = 0; i < 2; ++i)
                                    if (rec[i] && price[i])
                                        free = false;
                                O best;
                                if (!free) {
                                    best = 0;
                                    for (unsigned p = 0; p <= 10; ++p)
                                        for (unsigned q = 0; q <= 10; ++q)
                                            if (p * price[0] + q * price[1] <= budget) {
                                                unsigned c = 100;
                                                for (unsigned i = 0; i < 2; ++i)
                                                    if (rec[i])
                                                        c = std::min(c, (stock[i] + (i ? q : p)) /
                                                                            rec[i]);
                                                *best = std::max<U>(*best, c);
                                            }
                                    // Unpriced ingredients can be obtained freely even beyond the
                                    // enumerated small purchase count.
                                    if (price[0] == 0 || price[1] == 0) {
                                        unsigned c = 100;
                                        for (unsigned i = 0; i < 2; ++i)
                                            if (rec[i] && price[i])
                                                c = std::min(c, (stock[i] + budget / price[i]) /
                                                                    rec[i]);
                                        *best = c;
                                    }
                                }
                                ck(maximum_affordable_recipe_copies(rec, stock, price, budget) ==
                                   best);
                            }
                        },
                        false);
                },
                false);
        },
        false);
    for (unsigned h = 1; h <= 3; ++h)
        words(
            3, 3,
            [&](const A &p) {
                std::map<A, unsigned> d;
                std::queue<A> todo;
                d[p] = 0;
                todo.push(p);
                while (!todo.empty()) {
                    auto s = todo.front();
                    todo.pop();
                    for (unsigned i = 0; i < 3; ++i)
                        if (s[i] >= h)
                            for (unsigned j = 0; j < 3; ++j)
                                if (i != j) {
                                    auto b = s;
                                    b[i] -= h;
                                    ++b[j];
                                    if (!d.contains(b)) {
                                        d[b] = d[s] + 1;
                                        todo.push(b);
                                    }
                                }
                }
                words(
                    3, 3,
                    [&](const A &q) {
                        O best;
                        for (auto &[s, t] : d)
                            if (s[0] >= q[0] && s[1] >= q[1] && s[2] >= q[2] &&
                                (!best || *best > t))
                                best = t;
                        ck(minimum_color_barter(p, q, h) == best);
                    },
                    false);
            },
            false);
}
static void match() {
    for (unsigned n = 0; n <= 7; ++n)
        words(n, 2, [&](const A &a) {
            words(n, 2, [&](A b) {
                A ca(3), cb(3);
                for (auto t : a)
                    ++ca[t];
                for (auto t : b)
                    ++cb[t];
                unsigned lo = 100, hi = 0;
                do {
                    unsigned v = 0;
                    for (unsigned i = 0; i < n; ++i)
                        v += (a[i] + 1) % 3 == b[i];
                    lo = std::min(lo, v);
                    hi = std::max(hi, v);
                } while (std::next_permutation(b.begin(), b.end()));
                auto r = cyclic_gesture_win_range(ca, cb);
                ck(r && r->first == lo && r->second == hi);
            });
        });
    for (unsigned n = 0; n <= 7; ++n)
        words(n, 4, [&](const A &a) {
            for (unsigned h = 1; h <= 5; ++h) {
                unsigned answer = 0;
                for (unsigned k = 1; k <= n; ++k) {
                    std::vector<bool> ok(1u << k);
                    ok[0] = true;
                    for (auto x : a) {
                        auto next = ok;
                        for (unsigned m = 0; m < ok.size(); ++m)
                            if (ok[m])
                                for (unsigned j = 0; j < k; ++j)
                                    if (!(m >> j & 1) && x % h == j % h)
                                        next[m | 1u << j] = 1;
                        ok.swap(next);
                    }
                    if (ok.back())
                        answer = k;
                }
                ck(maximum_residue_preserving_mex(a, h) == answer);
            }
        });
}
int main() {
    edits();
    assignments();
    shopping();
    stocks();
    gameplay();
    groceries();
    match();
    constexpr auto M = std::numeric_limits<std::uint32_t>::max();
    ck(minimum_cooldown_time(A{1, 1}, M) == U(M) + 2);
    ck(maximum_affordable_recipe_copies(A{1}, A{M}, A{1}, M) == 2 * U(M));
    ck(!maximum_affordable_recipe_copies(A{0}, A{2}, A{4}, 0));
    ck(!minimum_color_barter(A{1}, A{}, 1));
    ck(minimum_capacity_bin_count(A{0, 0}, 0) == 1);
    ck(guaranteed_monochrome_groups(A{M, M}, M, 2) == 2 * U(M));
    ck(minimum_cookie_mixes(A{M - 1, M - 1}, M) == 1);
    ck(minimum_voucher_checkout(A{M}, A{M}, A{M}) == 0);
    ck(!cyclic_gesture_win_range(A{0, 0, 0}, A{}));
    std::cout << checks << " batch-five comparisons and boundaries passed\n";
}
