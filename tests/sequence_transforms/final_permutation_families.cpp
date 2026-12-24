#include "../../daily/algorithm/PermutationConstructionPuzzles.hpp"
#include "../../daily/algorithm/OrderingRepairPlans.hpp"
#include <iostream>
#include <random>
#include <set>
using namespace eez::daily::arrangement;
using V = std::vector<int>;
using U = std::uint64_t;
static U checks = 0;
#define OK(e)                                                                                                \
    do {                                                                                                     \
        ++checks;                                                                                            \
        if (!(e)) {                                                                                          \
            std::cerr << __LINE__ << "\n";                                                                   \
            std::abort();                                                                                    \
        }                                                                                                    \
    } while (false)
V id(int n) {
    V p(n);
    std::iota(p.begin(), p.end(), 0);
    return p;
}
std::vector<V> perms(int n) {
    auto p = id(n);
    std::vector<V> a;
    do {
        a.push_back(p);
    } while (std::next_permutation(p.begin(), p.end()));
    return a;
}
std::vector<V> words(int n, int d) {
    std::vector<V> a(1);
    while (n--) {
        std::vector<V> b;
        for (auto v : a) {
            v.push_back(0);
            for (int x = 0; x < d; ++x) {
                v.back() = x;
                b.push_back(v);
            }
        }
        a.swap(b);
    }
    return a;
}
V stackout(const V &p) {
    V stack, out;
    for (int x : p) {
        while (!stack.empty() && stack.back() < x) {
            out.push_back(stack.back());
            stack.pop_back();
        }
        stack.push_back(x);
    }
    while (!stack.empty()) {
        out.push_back(stack.back());
        stack.pop_back();
    }
    return out;
}
V bst(V p) {
    std::vector<std::array<int, 2>> child(p.size(), std::array{-1, -1});
    if (p.empty())
        return {};
    for (int j = 1; j < (int)p.size(); ++j) {
        int root = p.front();
        for (;;) {
            int &c = child[root][p[j] > root];
            if (c < 0) {
                c = p[j];
                break;
            }
            root = c;
        }
    }
    V sig{p.front()};
    for (auto [l, r] : child) {
        sig.push_back(l);
        sig.push_back(r);
    }
    return sig;
}
V ng(const V &p) {
    int n = p.size();
    V q(n);
    for (int i = 0; i < n; ++i) {
        int j = i + 1;
        while (j < n && p[j] < p[i])
            ++j;
        q[i] = j;
    }
    return q;
}
int discord(const V &p, const V &q) {
    V at(p.size());
    for (int j = 0; j < (int)p.size(); ++j)
        at[p[j]] = j;
    int c = 0;
    for (int j = 0; j < (int)p.size(); ++j)
        for (int i = 0; i < j; ++i)
            c += at[q[i]] > at[q[j]];
    return c;
}
std::int64_t dot(const V &a, const V &b) {
    std::int64_t s = 0;
    for (int i = 0; i < (int)a.size(); ++i)
        s += std::int64_t(a[i]) * b[i];
    return s;
}
int cross(std::vector<Swap> a) {
    int c = 0;
    for (auto &x : a)
        if (x.first > x.second)
            std::swap(x.first, x.second);
    std::sort(a.begin(), a.end());
    for (int j = 0; j < (int)a.size(); ++j)
        for (int i = 0; i < j; ++i)
            c += a[j].first < a[i].second && a[i].second < a[j].second;
    return c;
}
void generate_matchings(V free, std::vector<Swap> &now, auto &&visit) {
    if (free.empty()) {
        visit(now);
        return;
    }
    for (int i = 1; i < (int)free.size(); ++i) {
        V v = free;
        int l = v[0], r = v[i];
        v.erase(v.begin() + i);
        v.erase(v.begin());
        now.emplace_back(l, r);
        generate_matchings(v, now, visit);
        now.pop_back();
    }
}
int main() {
    std::mt19937 rng(611873);
    for (int n = 0; n <= 8; ++n) {
        auto all = perms(n);
        std::map<V, int> pre, bshape, rc;
        V succession(n + 1);
        std::set<V> ngs;
        std::set<int> jumps;
        U divides = 0;
        for (const V &p : all) {
            for (bool start : {false, true}) {
                const auto z = alternating_extrema_adjacent_plan(p, start);
                V live = p;
                U total = 0;
                OK(z.steps.size() == p.size());
                for (int i = 0; i < n; ++i) {
                    const auto step = z.steps[i];
                    const bool left = (i % 2 == 0) == start;
                    int at = int((left ? std::min_element(live.begin(), live.end())
                                       : std::max_element(live.begin(), live.end())) -
                                 live.begin());
                    int value = live[at], count = 0;
                    OK(step.to_left == left && step.value == value && p[step.original_index] == value);
                    while (left ? at > 0 : at + 1 < int(live.size())) {
                        int next = at + (left ? -1 : 1);
                        std::swap(live[at], live[next]);
                        at = next;
                        ++count;
                    }
                    if (left)
                        live.erase(live.begin());
                    else
                        live.pop_back();
                    total += count;
                    OK(step.swaps == count);
                }
                OK(z.total_swaps == total);
            }
            ++pre[stackout(p)];
            ++bshape[bst(p)];
            ngs.insert(ng(p));
            int k = 0;
            std::set<int> d;
            bool div = true;
            for (int i = 0; i < n; ++i) {
                if (i) {
                    k += p[i] == p[i - 1] + 1;
                    d.insert(std::abs(p[i] - p[i - 1]));
                }
                div &= !(int(p[i] + 1) % (i + 1)) || !((i + 1) % (p[i] + 1));
            }
            ++succession[k];
            jumps.insert(int(d.size()));
            divides += div;
            V best = p;
            for (int l = 0; l < n; ++l)
                for (int r = l; r < n; ++r) {
                    V v = p;
                    std::reverse(v.begin() + l, v.begin() + r + 1);
                    best = std::min(best, v);
                }
            ++rc[best];
        }
        for (const V &p : all) {
            OK(stack_sort_preimages(p) == unsigned(pre[p]));
            OK(same_bst_insertion_orders(p) == unsigned(bshape[bst(p)]));
            OK(count_preimages_of_best_reversal(p) == (U)rc[p]);
        }
        for (int k = 0; k <= n; ++k) {
            OK(count_exact_preserved_adjacencies(n, k) == unsigned(succession[k]));
            auto v = permutation_with_k_neighbor_distances(n, k);
            OK(bool(v) == jumps.contains(k));
            if (v) {
                std::set<int> d;
                for (int i = 1; i < n; ++i)
                    d.insert(std::abs((*v)[i] - (*v)[i - 1]));
                std::sort(v->begin(), v->end());
                OK(*v == id(n) && (int)d.size() == k);
            }
        }
        OK(count_divisible_position_permutations(n) == divides);
        for (int t = 0; t < 600; ++t) {
            V q = ng(all[rng() % all.size()]);
            for (int &x : q) {
                auto w = rng() % 5;
                if (w < 2)
                    x = -1;
                else if (!w || w == 4)
                    x = rng() % (n + 1);
            }
            auto matches = [&](const V &a) {
                for (int i = 0; i < n; ++i)
                    if (q[i] != -1 && q[i] != a[i])
                        return false;
                return true;
            };
            bool possible = false;
            for (auto &v : ngs)
                if (matches(v)) {
                    possible = true;
                    break;
                }
            auto ans = realize_next_greater_positions(q);
            OK(bool(ans) == possible);
            if (ans) {
                OK(matches(ng(*ans)));
                std::sort(ans->begin(), ans->end());
                OK(*ans == id(n));
            }
        }
    }
    for (int n = 1; n <= 6; ++n) {
        V v{1};
        for (int i = 2; i <= n; ++i) {
            v.push_back(i);
            v.push_back(i);
        }
        V best;
        do {
            V prev(n + 1, -1);
            bool fits = true;
            for (int i = 0; i < (int)v.size(); ++i) {
                int k = v[i];
                if (prev[k] >= 0 && i - prev[k] != k) {
                    fits = false;
                    break;
                }
                prev[k] = i;
            }
            if (fits)
                best = std::max(best, v);
        } while (std::next_permutation(v.begin(), v.end()));
        auto r = greatest_distanced_sequence(n);
        OK(r.status == DistancedStatus::found && r.values == best);
        OK(greatest_distanced_sequence(n, 0).status == DistancedStatus::limit);
    }
    for (int trial = 0; trial < 1400; ++trial) {
        int n = rng() % 7;
        V a(n), b(n), wish(n);
        std::vector<bool> fixed(n), down(n);
        for (int i = 0; i < n; ++i) {
            a[i] = int(rng() % 11) - 4;
            b[i] = int(rng() % 11) - 4;
            wish[i] = rng() % n;
            fixed[i] = rng() % 4 == 0;
            down[i] = rng() & 1;
        }
        auto all = perms(n);
        std::vector<V> ballots;
        for (int j = 0; j < 3; ++j)
            ballots.push_back(all[rng() % all.size()]);
        int best = 999, most = -1;
        bool side = false;
        for (const V &p : all) {
            int cost = 0;
            for (const V &vote : ballots)
                cost += discord(p, vote);
            best = std::min(best, cost);
            int sat = 0;
            bool good = true, s = true;
            for (int i = 0; i < n; ++i) {
                sat += p[i] == wish[i];
                good &= p[i] != i;
                s &= down[i] ? p[i] + 1 <= a[i] : p[i] + 1 >= a[i];
            }
            if (good)
                most = std::max(most, sat);
            side |= s;
        }
        auto kc = minimum_total_adjacent_consensus(n, ballots);
        int actual = 0;
        for (auto &x : ballots)
            actual += discord(kc.order, x);
        OK(kc.cost == (U)best && actual == best);
        auto gd = maximize_receiving_preferences(wish);
        OK(bool(gd) == (most >= 0));
        if (gd) {
            int sat = 0;
            for (int i = 0; i < n; ++i) {
                OK(gd->recipient[i] != i);
                sat += gd->recipient[i] == wish[i];
            }
            auto pp = gd->recipient;
            std::sort(pp.begin(), pp.end());
            OK(sat == most && gd->satisfied == most && pp == id(n));
        }
        auto slots = one_sided_permutation_slots(a, down);
        OK(bool(slots) == side);
        if (slots) {
            for (int i = 0; i < n; ++i)
                OK(down[i] ? (*slots)[i] <= a[i] : (*slots)[i] >= a[i]);
        }
        int edit = 999;
        for (int mask = 0; mask < (1 << n); ++mask) {
            bool ok = true;
            int prev = -1;
            for (int i = 0; i < n; ++i) {
                if (mask >> i & 1) {
                    if (prev >= 0 && a[i] - a[prev] < i - prev)
                        ok = false;
                    prev = i;
                } else if (fixed[i])
                    ok = false;
            }
            if (ok)
                edit = std::min(edit, n - std::popcount(unsigned(mask)));
        }
        auto e = strict_replacements_with_anchors(a, fixed);
        OK(bool(e) == (edit != 999));
        if (e)
            OK(*e == edit);
        std::int64_t opt = dot(a, b);
        std::set<Interval> er;
        int len = n + 1;
        for (int l = 0; l <= n; ++l)
            for (int r = l; r <= n; ++r) {
                V v = a;
                std::reverse(v.begin() + l, v.begin() + r);
                opt = std::max(opt, dot(v, b));
                v = a;
                v.erase(v.begin() + l, v.begin() + r);
                if (!std::is_sorted(v.begin(), v.end()))
                    continue;
                if (r - l < len) {
                    len = r - l;
                    er.clear();
                }
                if (r - l == len)
                    er.emplace(l, r);
            }
        auto rd = maximize_dot_after_reversal(a, b);
        V v = a;
        std::reverse(v.begin() + rd.interval.first, v.begin() + rd.interval.second);
        OK(rd.value == opt && dot(v, b) == opt);
        if (!len)
            er = {{0, 0}};
        auto out = shortest_erasures_for_sorted_remainder(a);
        OK((std::set<Interval>(out.begin(), out.end()) == er));
        auto fuel = starting_credit_for_all_rotations(a);
        for (int t = 0; t < n; ++t) {
            int bal = 0, need = 0;
            for (int j = 0; j < n; ++j) {
                bal += a[(t + j) % n];
                need = std::max(need, -bal);
            }
            OK(fuel[t] == need);
        }
    }
    for (int n = 0; n <= 4; ++n) {
        auto all = perms(n);
        std::set<V> possible;
        for (const V &x : all)
            for (const V &y : all) {
                V z(n);
                for (int i = 0; i < n; ++i)
                    z[i] = std::max(x[i], y[i]);
                possible.insert(z);
            }
        for (auto p : words(n, std::max(1, n))) {
            auto z = decompose_into_pointwise_max_permutations(p);
            OK(bool(z) == possible.contains(p));
            if (z) {
                for (int i = 0; i < n; ++i)
                    OK(std::max(z->first[i], z->second[i]) == p[i]);
                std::sort(z->first.begin(), z->first.end());
                std::sort(z->second.begin(), z->second.end());
                OK(z->first == id(n) && z->second == id(n));
            }
        }
    }
    for (int t = 0; t < 600; ++t) {
        int n = rng() % 7;
        V perm = id(2 * n);
        std::shuffle(perm.begin(), perm.end(), rng);
        int f = rng() % (n + 1);
        std::vector<Swap> fixed;
        for (int i = 0; i < 2 * f; i += 2)
            fixed.emplace_back(perm[i], perm[i + 1]);
        int best = -1;
        V rem(perm.begin() + 2 * f, perm.end());
        auto init = fixed;
        generate_matchings(rem, init, [&](auto &a) { best = std::max(best, cross(a)); });
        auto z = maximize_completed_chord_crossings(n, fixed);
        fixed.insert(fixed.end(), z.added.begin(), z.added.end());
        OK(best == z.crossings && cross(fixed) == best);
    }
    std::cout << checks << " oracle/witness checks\n";
}
