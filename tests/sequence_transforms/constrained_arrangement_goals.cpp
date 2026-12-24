#include "../../daily/algorithm/ConstrainedArrangementGoals.hpp"
#include <iostream>
#include <map>
#include <set>
#include <random>
using namespace eez::daily::arrangement;
using V = std::vector<int>;
using U = std::uint64_t;
static U num = 0;
#define OK(e)                                                                                                \
    do {                                                                                                     \
        ++num;                                                                                               \
        if (!(e)) {                                                                                          \
            std::cerr << __LINE__ << "\n";                                                                   \
            std::abort();                                                                                    \
        }                                                                                                    \
    } while (false)
V id(int n) {
    V a(n);
    std::iota(a.begin(), a.end(), 0);
    return a;
}
int inv(const V &a) {
    int c = 0;
    for (int j = 0; j < (int)a.size(); ++j)
        for (int i = 0; i < j; ++i)
            c += a[i] > a[j];
    return c;
}
std::vector<V> words(int n, int d) {
    std::vector<V> a(1);
    while (n--) {
        std::vector<V> b;
        for (auto v : a) {
            v.push_back(0);
            for (int i = 0; i < d; ++i) {
                v.back() = i;
                b.push_back(v);
            }
        }
        a.swap(b);
    }
    return a;
}
using E = std::optional<int>;
bool replay(const std::vector<E> &events, const V &values) {
    std::multiset<int> q;
    int t = 0;
    for (E e : events) {
        if (!e) {
            if (t == (int)values.size())
                return false;
            q.insert(values[t++]);
        } else {
            if (q.empty() || *q.begin() != *e)
                return false;
            q.erase(q.begin());
        }
    }
    return q.empty() && t == (int)values.size();
}
int main() {
    std::mt19937 rng(2913);
    for (int n = 0; n <= 8; ++n) {
        std::set<std::pair<int, int>> shapes;
        V p = id(n);
        do {
            int a = 0, b = 0;
            for (int i = 1; i + 1 < n; ++i) {
                a += p[i] > p[i - 1] && p[i] > p[i + 1];
                b += p[i] < p[i - 1] && p[i] < p[i + 1];
            }
            shapes.emplace(a, b);
            if (n > 7)
                continue;
            auto plan = lexicographically_largest_suffix_packets(p);
            V want, got;
            for (auto [l, r] : plan)
                got.insert(got.end(), p.begin() + l, p.begin() + r);
            for (int s = 0; s < (1 << std::max(0, n - 1)); ++s) {
                V w;
                int end = n;
                for (int i = n - 2; i >= -1; --i)
                    if (i < 0 || (s >> i & 1)) {
                        w.insert(w.end(), p.begin() + i + 1, p.begin() + end);
                        end = i + 1;
                    }
                want = std::max(want, w);
            }
            OK(want == got);
            for (int first = 0; first < 2; ++first) {
                auto q = p;
                auto rounds = forced_odd_even_sort_rounds(q, first);
                OK((int)rounds.size() <= n);
                int phase = first;
                for (const auto &edges : rounds) {
                    V expected;
                    for (int i = phase; i + 1 < n; i += 2)
                        if (q[i] > q[i + 1]) {
                            expected.push_back(i);
                            std::swap(q[i], q[i + 1]);
                        }
                    OK(expected == edges);
                    phase ^= 1;
                }
                OK(q == id(n));
            }
        } while (std::next_permutation(p.begin(), p.end()));
        for (int a = 0; a <= n + 1; ++a)
            for (int b = 0; b <= n + 1; ++b) {
                auto out = arrange_peak_valley_counts(n, a, b);
                OK(bool(out) == shapes.contains({a, b}));
                if (out) {
                    int A = 0, B = 0;
                    auto v = *out;
                    for (int i = 1; i + 1 < n; ++i) {
                        A += v[i] > v[i - 1] && v[i] > v[i + 1];
                        B += v[i] < v[i - 1] && v[i] < v[i + 1];
                    }
                    std::sort(v.begin(), v.end());
                    OK(A == a && B == b && v == id(n));
                }
            }
        for (int l = 0; l <= n; ++l)
            for (int r = l; r <= n; ++r) {
                std::set<int> sums;
                for (int m = 0; m < (1 << n); ++m) {
                    int k = 0, sum = 0;
                    for (int i = 0; i < n; ++i)
                        if (m >> i & 1) {
                            ++k;
                            sum += i + 1;
                        }
                    if (k == r - l)
                        sums.insert(sum);
                }
                for (int s = -1; s <= n * (n + 1) / 2 + 1; ++s) {
                    auto v = permutation_with_interval_sum(n, l, r, s);
                    OK(bool(v) == sums.contains(s));
                    if (v) {
                        OK(std::accumulate(v->begin() + l, v->begin() + r, 0) == s);
                        std::sort(v->begin(), v->end());
                        for (int i = 0; i < n; ++i)
                            OK((*v)[i] == i + 1);
                    }
                }
            }
        for (auto v : words(n, 2)) {
            auto plan = minimum_adjacent_swaps_to_alternate_parity(v);
            V values = v;
            std::sort(values.begin(), values.end());
            int best = 999;
            do {
                bool alt = true;
                for (int i = 1; i < n; ++i)
                    alt &= values[i] != values[i - 1];
                if (!alt)
                    continue;
                int j[2]{};
                V p2;
                for (int t : values) {
                    while (v[j[t]] != t)
                        ++j[t];
                    p2.push_back(j[t]++);
                }
                best = std::min(best, inv(p2));
            } while (std::next_permutation(values.begin(), values.end()));
            OK((best < 999) == bool(plan));
            if (plan) {
                OK(plan->swaps == best && inv(plan->indices) == best);
                for (int i = 1; i < n; ++i)
                    OK(v[plan->indices[i]] != v[plan->indices[i - 1]]);
            }
        }
    }
    for (int n = 0; n <= 300; ++n) {
        auto v = nonaveraging_permutation(n);
        V pos(n);
        for (int i = 0; i < n; ++i)
            pos[v[i]] = i;
        for (int a = 0; a < n; ++a)
            for (int b = a + 2; b < n; b += 2)
                OK((pos[a] < pos[(a + b) / 2]) == (pos[b] < pos[(a + b) / 2]));
        std::sort(v.begin(), v.end());
        OK(v == id(n));
    }
    for (int t = 0; t < 3500; ++t) {
        int n = rng() % 8;
        V a(n), b(n);
        std::vector<PairScoreBlock> blocks(n);
        for (int i = 0; i < n; ++i) {
            a[i] = rng() % 5;
            b[i] = rng() % 5;
            blocks[i] = {static_cast<std::uint32_t>(a[i]), static_cast<std::uint32_t>(b[i])};
        }
        auto score = [&](const V &p) {
            int s = 0, prior = 0;
            for (int i : p) {
                s += prior * b[i];
                prior += a[i];
            }
            return s;
        };
        int ways = 0, best = 0;
        auto p = id(n);
        do {
            bool win = true;
            for (int i = 0; i < n; ++i)
                win &= a[p[i]] > b[i];
            ways += win;
            best = std::max(best, score(p));
        } while (std::next_permutation(p.begin(), p.end()));
        OK(count_all_winning_assignments(a, b, 17) == unsigned(ways % 17));
        OK(score(order_blocks_by_cross_score(blocks)) == best);
        for (int &x : a)
            x = rng() % std::max(1, n);
        auto cost = circular_assignment_rotation_costs(a);
        for (int r = 0; r < n; ++r) {
            int s = 0;
            for (int i = 0; i < n; ++i) {
                int d = std::abs((i + r) % n - a[i]);
                s += std::min(d, n - d);
            }
            OK(cost[r] == s);
        }
    }
    for (int n = 0; n <= 4; ++n) {
        V event(n, 0);
        event.insert(event.end(), n, 1);
        do {
            for (V vals : words(n, 3)) {
                std::vector<E> events;
                int i = 0;
                for (int e : event)
                    events.push_back(e ? E(vals[i++]) : E{});
                auto z = recover_priority_queue_insertions(events);
                std::sort(vals.begin(), vals.end());
                bool can = false;
                do {
                    if (replay(events, vals)) {
                        can = true;
                        break;
                    }
                } while (std::next_permutation(vals.begin(), vals.end()));
                OK(bool(z) == can);
                if (z)
                    OK(replay(events, *z));
            }
        } while (std::next_permutation(event.begin(), event.end()));
    }
    std::cout << num << " oracle / witness checks\n";
}
