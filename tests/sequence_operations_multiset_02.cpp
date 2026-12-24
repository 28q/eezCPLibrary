// Independent small-state enumerations; no reference solution calls another chooser API.
#include "../daily/algorithm/IncrementDistinctLabels.hpp"
#include "../daily/algorithm/BoostValueMultiplicity.hpp"
#include "../daily/algorithm/BudgetedValueSpread.hpp"
#include "../daily/algorithm/IncrementMexProfile.hpp"
#include "../daily/algorithm/SubsetPaymentPatches.hpp"
#include "../daily/algorithm/DyadicBillBreaking.hpp"
#include "../daily/algorithm/AbsorbableStartingPiles.hpp"
#include "../daily/algorithm/DyadicSumPairs.hpp"
#include "../daily/algorithm/TwoSeatPacking.hpp"
#include "../daily/algorithm/SuitMeldDecomposition.hpp"
#include "../daily/algorithm/DisjointMexAllocation.hpp"
#include "../daily/algorithm/MinimumSkillTeamPacking.hpp"
#include "../daily/algorithm/OneTrimStickRectangles.hpp"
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
        throw std::runtime_error("oracle disagreement at case " + std::to_string(checks));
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
static unsigned mex(const A &a) {
    unsigned x = 0;
    while (std::find(a.begin(), a.end(), x) != a.end())
        ++x;
    return x;
}
static void edit() {
    for (unsigned n = 0; n <= 5; ++n)
        words(n, 4, [&](const A &a) {
            unsigned best = 100;
            std::vector<O> choices(n + 1);
            unsigned lim = std::max(5u, n + 1);
            // Enumerate all sorted final multisets and compare every attainable in-order cost.
            // For monotone increments, infeasible assignments are discarded; edits use both
            // directions.
            A maxf(7), width(7, n ? 100 : 0);
            words(n, lim + 1, [&](A b) {
                unsigned ec = 0, ic = 0;
                bool ok = true;
                for (unsigned i = 0; i < n; ++i) {
                    int delta = int(b[i]) - int(a[i]);
                    ec += unsigned(std::abs(delta));
                    if (delta < 0)
                        ok = false;
                    else
                        ic += unsigned(delta);
                }
                if (ec <= 6 && n)
                    for (unsigned k = ec; k <= 6; ++k)
                        width[k] = std::min(width[k], b.back() - b.front());
                if (!ok)
                    return;
                auto t = mex(b);
                if (!choices[t] || *choices[t] > ic)
                    choices[t] = ic;
                if (std::adjacent_find(b.begin(), b.end()) == b.end())
                    best = std::min(best, ic);
                if (ic <= 6) {
                    unsigned top = 0;
                    for (auto x : b)
                        top = std::max<unsigned>(top, std::count(b.begin(), b.end(), x));
                    for (unsigned k = ic; k <= 6; ++k)
                        maxf[k] = std::max(maxf[k], top);
                }
            });
            // For values concentrated near the upper limit, the distinct target can reach 4+n-1.
            if (n) {
                best = 100;
                std::set<unsigned> used;
                auto pick = [&](auto &&self, unsigned i, unsigned cost) -> void {
                    if (cost >= best)
                        return;
                    if (i == n) {
                        best = cost;
                        return;
                    }
                    for (unsigned x = a[i]; x <= 4 + n; ++x)
                        if (!used.contains(x)) {
                            used.insert(x);
                            self(self, i + 1, cost + x - a[i]);
                            used.erase(x);
                        }
                };
                pick(pick, 0, 0);
            }
            ck(distinct_label_increment_cost(a) == best);
            ck(increment_mex_costs(a) == choices);
            for (unsigned k = 0; k <= 6; ++k) {
                ck(minimum_unit_edit_spread(a, k) == width[k]);
                ck(largest_increment_multiplicity(a, k) == maxf[k]);
            }
        });
}
static void coins() {
    for (unsigned n = 0; n <= 4; ++n)
        words(n, 6, [&](const A &a) {
            for (unsigned target = 0; target <= 9; ++target) {
                unsigned mask = 1, full = (1u << (target + 1)) - 1;
                for (auto v : a)
                    mask = (mask | (mask << v)) & full;
                std::queue<unsigned> todo;
                std::map<unsigned, unsigned> dist;
                dist[mask] = 0;
                todo.push(mask);
                while (!dist.contains(full)) {
                    auto u = todo.front();
                    todo.pop();
                    for (unsigned x = 1; x <= target; ++x) {
                        auto z = (u | (u << x)) & full;
                        if (!dist.contains(z)) {
                            dist[z] = dist[u] + 1;
                            todo.push(z);
                        }
                    }
                }
                auto out = minimum_payment_patches(a, target);
                ck(out.size() == dist[full]);
                for (auto x : out) {
                    ck(x <= target);
                    mask = (mask | (mask << x)) & full;
                }
                ck(mask == full);
            }
        });
    for (unsigned n = 0; n <= 4; ++n)
        words(n, 3, [&](A power) {
            for (auto &x : power)
                x = 1u << x;
            std::queue<A> todo;
            std::map<A, unsigned> dist;
            todo.push(power);
            dist[power] = 0;
            std::vector<O> answers(35);
            while (!todo.empty()) {
                auto a = todo.front();
                todo.pop();
                auto d = dist[a];
                std::uint64_t sums = 1;
                for (auto v : a)
                    sums |= sums << v;
                for (unsigned t = 0; t < answers.size(); ++t)
                    if ((sums >> t & 1) && !answers[t])
                        answers[t] = d;
                for (unsigned i = 0; i < a.size(); ++i)
                    if (a[i] >= 2) {
                        auto b = a;
                        b[i] /= 2;
                        b.push_back(b[i]);
                        std::sort(b.begin(), b.end());
                        if (!dist.contains(b)) {
                            dist[b] = d + 1;
                            todo.push(b);
                        }
                    }
            }
            for (unsigned t = 0; t < answers.size(); ++t)
                ck(minimum_dyadic_bill_splits(power, t) == answers[t]);
        });
}
static void packing() {
    for (unsigned n = 0; n <= 7; ++n)
        words(n, 4, [&](const A &a) {
            const unsigned all = (1u << n) - 1;
            // Subset DP for all possible participants in an absorption order.
            std::vector<unsigned> sums(all + 1), mins(all + 1), cnt(all + 1);
            for (unsigned mask = 1; mask <= all; ++mask) {
                unsigned x = std::countr_zero(mask), prev = mask & (mask - 1);
                sums[mask] = sums[prev] + a[x];
                mins[mask] = prev ? std::min(mins[prev], a[x]) : a[x];
                cnt[mask] = cnt[prev] + 1;
            }
            std::vector<std::size_t> idx;
            for (unsigned i = 0; i < n; ++i) {
                std::vector<bool> ok(all + 1);
                ok[1u << i] = true;
                for (unsigned m = 0; m <= all; ++m)
                    if (ok[m])
                        for (unsigned j = 0; j < n; ++j)
                            if (!(m >> j & 1) && a[j] <= sums[m])
                                ok[m | (1u << j)] = true;
                if (ok[all])
                    idx.push_back(i);
            }
            ck(absorb_all_start_indices(a) == idx);
            for (unsigned c = 0; c <= 8; ++c) {
                std::vector<unsigned> minbox(all + 1, 99), team(all + 1);
                minbox[0] = 0;
                for (unsigned m = 1; m <= all; ++m)
                    for (unsigned s = m; s; s = (s - 1) & m) {
                        if (cnt[s] <= 2 && sums[s] <= c)
                            minbox[m] = std::min(minbox[m], minbox[m ^ s] + 1);
                        team[m] = std::max(team[m], team[m ^ s] + (mins[s] * cnt[s] >= c));
                    }
                ck(minimum_two_seat_containers(a, c) == (minbox[all] == 99 ? O{} : O(minbox[all])));
                ck(maximum_strong_teams(a, c) == team[all]);
            }
            if (n && a.front() == 0)
                return;
            std::vector<unsigned> pair(all + 1);
            for (unsigned m = 1; m <= all; ++m)
                for (unsigned s = m; s; s = (s - 1) & m) {
                    if (cnt[s] == 2 && std::has_single_bit(sums[s]))
                        pair[m] = std::max(pair[m], 1 + pair[m ^ s]);
                    pair[m] = std::max(pair[m], pair[m ^ s]);
                }
            ck(maximum_dyadic_sum_pairs(a) == pair[all]);
        });
}
static void meld() {
    words(
        5, 4,
        [&](A a) {
            auto possible = [&](auto &&self, A &b, bool head) -> bool {
                if (std::all_of(b.begin(), b.end(), [](auto x) { return !x; }))
                    return !head;
                for (unsigned i = 0; i < b.size(); ++i) {
                    for (unsigned t = 2; t <= 3; ++t)
                        if (b[i] >= t && (t == 3 || head)) {
                            b[i] -= t;
                            bool ok = self(self, b, t == 3 && head);
                            b[i] += t;
                            if (ok)
                                return true;
                        }
                    if (i + 2 < b.size() && b[i] && b[i + 1] && b[i + 2]) {
                        --b[i];
                        --b[i + 1];
                        --b[i + 2];
                        bool ok = self(self, b, head);
                        ++b[i];
                        ++b[i + 1];
                        ++b[i + 2];
                        if (ok)
                            return true;
                    }
                }
                return false;
            };
            ck(suit_melds_possible(a) == possible(possible, a, false));
            ck(suit_melds_possible(a, true) == possible(possible, a, true));
        },
        false);
    for (unsigned n = 0; n <= 6; ++n)
        words(n, 3, [&](const A &a) {
            for (unsigned k = 1; k <= 3; ++k) {
                unsigned best = 0;
                std::vector<A> boxes(k);
                auto put = [&](auto &&self, unsigned i) -> void {
                    if (i == n) {
                        unsigned s = 0;
                        for (auto &b : boxes)
                            s += mex(b);
                        best = std::max(best, s);
                        return;
                    }
                    for (auto &b : boxes) {
                        b.push_back(a[i]);
                        self(self, i + 1);
                        b.pop_back();
                    }
                };
                put(put, 0);
                ck(maximum_group_mex_sum(a, k) == best);
            }
        });
}
static void sticks() {
    for (unsigned n = 0; n <= 9; ++n)
        words(n, 5, [&](const A &a) {
            unsigned all = (1u << n) - 1;
            std::vector<unsigned> possible(all + 1), best(all + 1);
            for (unsigned m = 0; m <= all; ++m)
                if (std::popcount(m) == 4) {
                    A t;
                    for (unsigned i = 0; i < n; ++i)
                        if (m >> i & 1)
                            t.push_back(a[i]);
                    // Try every subset to shorten; a legal rectangle has equal adjacent pairs after
                    // sorting.
                    for (unsigned trim = 0; trim < 16; ++trim) {
                        auto u = t;
                        for (unsigned i = 0; i < 4; ++i)
                            if ((trim >> i & 1) && u[i])
                                --u[i];
                        std::sort(u.begin(), u.end());
                        if (u[0] == u[1] && u[2] == u[3])
                            possible[m] = std::max(possible[m], u[0] * u[2]);
                    }
                }
            for (unsigned m = 1; m <= all; ++m)
                for (unsigned s = m; s; s = (s - 1) & m)
                    if (possible[s])
                        best[m] = std::max(best[m], possible[s] + best[m ^ s]);
            ck(maximum_trimmed_rectangle_area(a) == best[all]);
        });
}
int main() {
    edit();
    coins();
    packing();
    meld();
    sticks();
    constexpr auto M = std::numeric_limits<std::uint32_t>::max();
    ck(!minimum_dyadic_bill_splits(A{0}, 0));
    ck(!minimum_dyadic_bill_splits(A{3}, 1));
    ck(minimum_dyadic_bill_splits(A{1u << 31}, 1) == 31);
    auto p = minimum_payment_patches(A{}, std::numeric_limits<U>::max());
    ck(p.size() == 64 && p.back() == (U{1} << 63));
    ck(distinct_label_increment_cost(A{M, M, M}) == 3);
    ck(minimum_unit_edit_spread(A{0, M}, 1) == M - 1);
    ck(maximum_dyadic_sum_pairs(A{1, M}) == 1);
    ck(absorb_all_start_indices(A{M, 0, 0}) == std::vector<std::size_t>{0});
    bool overflow = false;
    try {
        (void)maximum_trimmed_rectangle_area(A(8, M));
    } catch (const std::overflow_error &) {
        overflow = true;
    }
    ck(overflow);
    ck(maximum_trimmed_rectangle_area(A(4, M)) == U(M) * M);
    ck(increment_mex_costs(A(200000, 0)).size() == 200001);
    bool invalid = false;
    try {
        (void)maximum_dyadic_sum_pairs(A{0});
    } catch (const std::invalid_argument &) {
        invalid = true;
    }
    ck(invalid);
    std::cout << checks << " batch-two comparisons and boundaries passed\n";
}
