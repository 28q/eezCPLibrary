#include "daily/algorithm/SquareSumStackPrefix.hpp"
#include "daily/algorithm/StrengthLimitedTurtleStack.hpp"
#include "daily/algorithm/DailyReceiptExtrema.hpp"
#include "daily/algorithm/ModalCourseBundles.hpp"
#include "daily/algorithm/BalancedBagNesting.hpp"
#include "daily/algorithm/RoundedTripReimbursements.hpp"
#include "daily/algorithm/LeastOverpayDistinctNotes.hpp"
#include "daily/algorithm/PassingCourseHourAllocation.hpp"
#include "daily/algorithm/UnitOrHalvingWorkFees.hpp"
#include "daily/algorithm/AdversarialCardSupplement.hpp"
#include "daily/algorithm/RotatingPriorityPrintOrder.hpp"
#include "daily/algorithm/DistinctTableTeamSeating.hpp"
#include <cassert>
#include <cmath>
#include <climits>
#include <deque>
#include <iostream>
#include <numeric>
#include <random>
#include <set>
#include <bit>
using namespace std;
using namespace eez::daily;
static uint64_t checks;
static void ck(bool x) {
    ++checks;
    assert(x);
}
static mt19937 gen(413295);
static unsigned rnd(unsigned m) { return gen() % m; }
static bool sq(unsigned a) {
    auto d = unsigned(sqrt(a));
    return d * d == a;
}
int main() {
    for (unsigned p = 0; p <= 30; ++p) {
        auto z = square_sum_stack_prefix(p);
        ck(z.stacks.size() <= p);
        vector<unsigned> seen(z.count + 1);
        for (auto &row : z.stacks)
            for (size_t j = 0; j < row.size(); ++j) {
                ck(row[j] && row[j] <= z.count && !seen[row[j]]++);
                if (j)
                    ck(row[j - 1] < row[j] && sq(row[j - 1] + row[j]));
            }
        ck(accumulate(seen.begin(), seen.end(), 0u) == z.count);
        if (p <= 5) {
            vector<unsigned> top(p);
            unsigned best = 0;
            auto dfs = [&](auto &&self, unsigned x) -> void {
                best = max(best, x - 1);
                set<unsigned> used;
                for (auto &v : top)
                    if ((!v || sq(v + x)) && used.insert(v).second) {
                        auto old = v;
                        v = x;
                        self(self, x + 1);
                        v = old;
                    }
            };
            dfs(dfs, 1);
            ck(z.count == best);
        }
    }
    for (unsigned it = 0; it < 160; ++it) {
        unsigned n = rnd(8);
        vector<pair<uint32_t, uint32_t>> a(n);
        for (auto &[w, s] : a) {
            w = rnd(12);
            s = rnd(25);
        }
        unsigned best = 0;
        auto rec = [&](auto &&self, unsigned mask, unsigned sum) -> void {
            best = max(best, unsigned(popcount(mask)));
            for (unsigned i = 0; i < n; ++i)
                if (!(mask >> i & 1) && a[i].second >= sum + a[i].first)
                    self(self, mask | (1u << i), sum + a[i].first);
        };
        rec(rec, 0, 0);
        ck(strength_limited_turtle_stack(a) == best);
    }
    for (unsigned it = 0; it < 500; ++it) {
        vector<vector<uint32_t>> days(rnd(9));
        vector<uint32_t> pool, pays;
        bool ok = true;
        for (auto &row : days) {
            row.resize(rnd(6));
            for (auto &x : row)
                x = rnd(12);
            if (!ok)
                continue;
            pool.insert(pool.end(), row.begin(), row.end());
            if (pool.size() < 2) {
                ok = false;
                continue;
            }
            auto m = min_element(pool.begin(), pool.end());
            auto lo = *m;
            pool.erase(m);
            auto h = max_element(pool.begin(), pool.end());
            pays.push_back(*h - lo);
            pool.erase(h);
        }
        auto z = daily_receipt_extrema(days);
        ck(bool(z) == ok);
        if (ok)
            ck(z->daily == pays && z->total == accumulate(pays.begin(), pays.end(), uint64_t{}));
    }
    for (unsigned it = 0; it < 350; ++it) {
        vector<vector<int32_t>> a(rnd(15));
        vector<set<int32_t>> p;
        for (auto &r : a) {
            r.resize(rnd(7));
            for (auto &x : r)
                x = rnd(5);
            p.emplace_back(r.begin(), r.end());
        }
        size_t high = 0, people = 0;
        set<set<int32_t>> modes;
        for (const auto &x : p)
            high = max(high, size_t(count(p.begin(), p.end(), x)));
        for (const auto &x : p)
            if (size_t(count(p.begin(), p.end(), x)) == high) {
                ++people;
                modes.insert(x);
            }
        auto z = modal_course_bundles(a);
        set<set<int32_t>> out;
        for (const auto &x : z.bundles)
            out.emplace(x.begin(), x.end());
        ck(z.frequency == high && z.people == people && modes == out && z.bundles.size() == modes.size());
    }
    for (unsigned it = 0; it < 280; ++it) {
        unsigned n = rnd(9);
        vector<int32_t> a(n);
        for (auto &x : a)
            x = rnd(5);
        vector<set<int>> bags;
        pair<unsigned, unsigned> best{n + 1, n + 1};
        auto rec = [&](auto &&self, unsigned i) -> void {
            if (i == n) {
                unsigned h = 0;
                for (const auto &b : bags)
                    h = max(h, unsigned(b.size()));
                best = min(best, pair{unsigned(bags.size()), h});
                return;
            }
            for (size_t j = 0; j < bags.size(); ++j)
                if (bags[j].insert(a[i]).second) {
                    self(self, i + 1);
                    bags[j].erase(a[i]);
                }
            bags.push_back(set<int>{a[i]});
            self(self, i + 1);
            bags.pop_back();
        };
        rec(rec, 0);
        auto z = balanced_bag_nesting(a);
        unsigned h = 0, mask = 0;
        for (auto &b : z) {
            h = max(h, unsigned(b.size()));
            for (size_t j = 0; j < b.size(); ++j) {
                ck(b[j] < n && !(mask >> b[j] & 1));
                mask |= 1u << b[j];
                if (j)
                    ck(a[b[j - 1]] < a[b[j]]);
            }
        }
        ck(mask == (1u << n) - 1 && best == pair{unsigned(z.size()), h});
    }
    for (unsigned it = 0; it < 500; ++it) {
        unsigned n = 1 + rnd(9);
        vector<uint64_t> a(n);
        for (auto &x : a)
            x = rnd(35);
        auto s = accumulate(a.begin(), a.end(), uint64_t{});
        unsigned hi = s % n;
        uint64_t best = UINT64_MAX;
        for (unsigned m = 0; m < (1u << n); ++m)
            if (unsigned(popcount(m)) == hi) {
                uint64_t d = 0;
                for (unsigned i = 0; i < n; ++i) {
                    auto v = s / n + (m >> i & 1);
                    if (a[i] > v)
                        d += a[i] - v;
                }
                best = min(best, d);
            }
        auto z = rounded_trip_reimbursements(a);
        ck(z.transferred == best && accumulate(z.final_paid.begin(), z.final_paid.end(), uint64_t{}) == s);
        ck(*max_element(z.final_paid.begin(), z.final_paid.end()) -
               *min_element(z.final_paid.begin(), z.final_paid.end()) <=
           1);
    }
    for (unsigned it = 0; it < 450; ++it) {
        unsigned n = rnd(12), p = rnd(110);
        vector<uint32_t> a(n);
        for (auto &x : a)
            x = 1 + rnd(25);
        pair<unsigned, unsigned> best{UINT_MAX, UINT_MAX};
        for (unsigned m = 0; m < (1u << n); ++m) {
            unsigned s = 0;
            for (unsigned i = 0; i < n; ++i)
                if (m >> i & 1)
                    s += a[i];
            if (s >= p)
                best = min(best, pair{s, unsigned(popcount(m))});
        }
        auto z = least_overpay_distinct_notes(a, p);
        ck(bool(z) == (best.first != UINT_MAX));
        if (z)
            ck(z->amount == best.first && z->count == best.second);
    }
    for (unsigned it = 0; it < 350; ++it) {
        unsigned n = rnd(5), h = rnd(13);
        int pass = int(rnd(8)) - 4;
        vector<vector<int32_t>> a(n);
        for (auto &r : a) {
            r.resize(rnd(6));
            for (auto &x : r)
                x = int(rnd(14)) - 5;
        }
        int best = INT_MIN;
        auto rec = [&](auto &&self, unsigned i, unsigned left, int v) -> void {
            if (i == n) {
                best = max(best, v);
                return;
            }
            for (unsigned j = 1; j <= a[i].size() && j <= left; ++j)
                if (a[i][j - 1] >= pass)
                    self(self, i + 1, left - j, v + a[i][j - 1]);
        };
        rec(rec, 0, h, 0);
        auto z = passing_course_hour_allocation(a, h, pass);
        ck(bool(z) == (best != INT_MIN));
        if (z) {
            unsigned hh = 0;
            int vv = 0;
            for (unsigned i = 0; i < n; ++i) {
                auto t = z->hours[i];
                ck(t && t <= a[i].size() && a[i][t - 1] >= pass);
                hh += t;
                vv += a[i][t - 1];
            }
            ck(hh <= h && vv == best && z->marks == best);
        }
    }
    for (unsigned n = 0; n < 32; ++n)
        for (unsigned m = 0; m <= n; ++m)
            for (unsigned a = 0; a < 8; ++a)
                for (unsigned b = 0; b < 8; ++b) {
                    vector<unsigned> d(n + 1);
                    for (unsigned j = m + 1; j <= n; ++j) {
                        d[j] = d[j - 1] + a;
                        if (j / 2 >= m)
                            d[j] = min(d[j], d[j / 2] + b);
                    }
                    auto z = unit_or_halving_work_fees(n, m, a, b);
                    ck(z.cost == d[n] && z.cost == z.units * a + z.halves * b);
                }
    for (unsigned it = 0; it < 400; ++it) {
        unsigned n = 1 + rnd(5), D = 2 * n - 1 + rnd(7), w = rnd(n + 1);
        vector<uint32_t> r(D);
        iota(r.begin(), r.end(), 1);
        shuffle(r.begin(), r.end(), gen);
        vector<uint32_t> a(r.begin(), r.begin() + n), b(r.begin() + n, r.begin() + 2 * n - 1);
        optional<unsigned> best;
        for (unsigned x = 1; x <= D; ++x)
            if (find(r.begin(), r.begin() + 2 * n - 1, x) == r.begin() + 2 * n - 1) {
                auto p = b;
                p.push_back(x);
                sort(p.begin(), p.end());
                unsigned worst = n;
                do {
                    unsigned t = 0;
                    for (unsigned i = 0; i < n; ++i)
                        t += p[i] > a[i];
                    worst = min(worst, t);
                } while (next_permutation(p.begin(), p.end()));
                if (worst >= w) {
                    best = x;
                    break;
                }
            }
        ck(adversarial_card_supplement(a, b, D, w) == best);
    }
    for (unsigned it = 0; it < 400; ++it) {
        unsigned n = rnd(25);
        vector<int32_t> a(n);
        deque<unsigned> q;
        for (unsigned i = 0; i < n; ++i) {
            a[i] = int(rnd(7)) - 3;
            q.push_back(i);
        }
        vector<size_t> order;
        while (!q.empty()) {
            auto x = q.front();
            q.pop_front();
            if (any_of(q.begin(), q.end(), [&](auto y) { return a[y] > a[x]; }))
                q.push_back(x);
            else
                order.push_back(x);
        }
        auto z = rotating_priority_print_order(a);
        ck(z.jobs == order);
        for (unsigned i = 0; i < n; ++i)
            ck(z.rank[order[i]] == i + 1);
    }
    for (unsigned it = 0; it < 600; ++it) {
        unsigned n = rnd(6), m = rnd(6);
        vector<unsigned> a(n), b(m);
        for (auto &x : a)
            x = rnd(5);
        for (auto &x : b)
            x = rnd(5);
        auto cap = b;
        auto rec = [&](auto &&self, unsigned i) -> bool {
            if (i == n)
                return true;
            for (unsigned mask = 0; mask < (1u << m); ++mask)
                if (unsigned(popcount(mask)) == a[i]) {
                    bool ok = true;
                    for (unsigned j = 0; j < m; ++j)
                        if ((mask >> j & 1) && !cap[j])
                            ok = false;
                    if (!ok)
                        continue;
                    for (unsigned j = 0; j < m; ++j)
                        if (mask >> j & 1)
                            --cap[j];
                    bool yes = self(self, i + 1);
                    for (unsigned j = 0; j < m; ++j)
                        if (mask >> j & 1)
                            ++cap[j];
                    if (yes)
                        return true;
                }
            return false;
        };
        auto z = distinct_table_team_seating(a, b);
        ck(bool(z) == rec(rec, 0));
        if (z)
            for (unsigned i = 0; i < n; ++i) {
                set<size_t> seen;
                ck(z->at(i).size() == a[i]);
                for (auto j : z->at(i)) {
                    ck(j < m && b[j] && seen.insert(j).second);
                    --b[j];
                }
            }
    }
    cout << checks << " independent checks passed\n";
}
