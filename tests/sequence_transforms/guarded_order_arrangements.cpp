#include "../../daily/algorithm/GuardedOrderArrangements.hpp"
#include <cassert>
#include <iostream>
#include <random>
#include <set>
using namespace eez::daily::arrangement;
using V = std::vector<int>;
using U = std::uint64_t;
static U num = 0;
#define OK(expr)                                                                                             \
    do {                                                                                                     \
        ++num;                                                                                               \
        if (!(expr)) {                                                                                       \
            std::cerr << "line " << __LINE__ << "\n";                                                        \
            std::abort();                                                                                    \
        }                                                                                                    \
    } while (false)
std::vector<V> words(int n, int d) {
    std::vector<V> rows(1);
    while (n--) {
        std::vector<V> next;
        for (V v : rows) {
            v.push_back(0);
            for (int i = 0; i < d; ++i) {
                v.back() = i;
                next.push_back(v);
            }
        }
        rows.swap(next);
    }
    return rows;
}
template <class F> std::map<V, int> orbit(const V &s, F neighbors) {
    std::map<V, int> d;
    std::queue<V> q;
    q.push(s);
    d[s] = 0;
    while (!q.empty()) {
        V v = q.front();
        q.pop();
        int k = d[v];
        neighbors(v, [&](const V &w) {
            if (d.emplace(w, k + 1).second)
                q.push(w);
        });
    }
    return d;
}
void moves(const V &p, int m, auto emit) {
    const int n = p.size();
    V v = p;
    for (int i = 0; i < n; ++i)
        for (int j = i + 1; j < n; ++j) {
            if ((m == 1 && std::gcd(p[i], p[j]) == *std::min_element(p.begin(), p.end())) ||
                (m == 2 && j == i + 1)) {
                std::swap(v[i], v[j]);
                emit(v);
                std::swap(v[i], v[j]);
            }
        }
    if (m == 0)
        for (int i = 0; i + 2 < n; ++i)
            if ((p[i] + p[i + 1] + p[i + 2]) % 2 == 0) {
                v = p;
                std::sort(v.begin() + i, v.begin() + i + 3);
                do {
                    emit(v);
                } while (std::next_permutation(v.begin() + i, v.begin() + i + 3));
            }
    if (m == 3)
        for (int k = 1; k * 2 <= n; ++k) {
            v = p;
            std::swap_ranges(v.begin(), v.begin() + k, v.end() - k);
            emit(v);
        }
}
void equivalence(const std::vector<V> &all, int m) {
    std::map<V, int> label;
    int id = 0;
    for (auto v : all)
        if (!label.contains(v)) {
            auto d = orbit(v, [&](auto a, auto f) { moves(a, m, f); });
            for (auto &[b, k] : d) {
                (void)k;
                label[b] = id;
            }
            ++id;
        }
    for (auto &a : all)
        for (auto &b : all) {
            bool z = m == 0   ? permute_even_sum_triples(a, b)
                     : m == 1 ? swap_when_gcd_is_minimum(a, b)
                              : swap_equal_ends(a, b);
            OK(z == (label[a] == label[b]));
        }
}
auto distances(V s) {
    std::map<V, int> d;
    std::priority_queue<std::pair<int, V>, std::vector<std::pair<int, V>>, std::greater<>> pq;
    d[s] = 0;
    pq.emplace(0, s);
    while (!pq.empty()) {
        auto [cost, v] = pq.top();
        pq.pop();
        if (d[v] != cost)
            continue;
        for (int i = 0; i < (int)v.size(); ++i)
            for (int j = 0; j < i; ++j) {
                V w = v;
                std::swap(w[i], w[j]);
                int c = cost + i + j;
                if (!d.contains(w) || c < d[w]) {
                    d[w] = c;
                    pq.emplace(c, w);
                }
            }
    }
    return d;
}
int main() {
    for (int n = 0; n <= 5; ++n) {
        auto w = words(n, 3);
        equivalence(w, 0);
        equivalence(w, 3);
        for (auto &a : w)
            for (int &x : a)
                x = (x + 1) * 2;
        equivalence(w, 1);
    }
    for (int n = 0; n <= 6; ++n)
        for (auto p : words(n, 3)) {
            auto inv = [](const V &v) {
                int r = 0;
                for (int i = 0; i < (int)v.size(); ++i)
                    for (int j = 0; j < i; ++j)
                        r += v[j] > v[i];
                return r;
            };
            auto z = best_inversion_swap(p);
            OK(bool(z) == (n >= 2));
            if (z) {
                int best = 999, ways = 0;
                for (int i = 0; i < n; ++i)
                    for (int j = 0; j < i; ++j) {
                        V v = p;
                        std::swap(v[i], v[j]);
                        int d = inv(v) - inv(p);
                        if (d < best) {
                            best = d;
                            ways = 0;
                        }
                        if (d == best)
                            ++ways;
                    }
                V v = p;
                std::swap(v[z->example.first], v[z->example.second]);
                OK(z->change == best && z->choices == U(ways) && inv(v) - inv(p) == best);
            }
            for (bool lower : {true, false}) {
                std::optional<V> best;
                for (int i = 0; i < n; ++i)
                    for (int j = 0; j < i; ++j) {
                        auto v = p;
                        std::swap(v[i], v[j]);
                        if (lower ? v < p : p < v) {
                            if (!best || (lower ? *best < v : v < *best))
                                best = v;
                        }
                    }
                auto pair = nearest_by_one_swap(p, lower);
                OK(bool(pair) == bool(best));
                if (pair) {
                    auto v = p;
                    std::swap(v[pair->first], v[pair->second]);
                    OK(v == *best);
                }
            }
        }
    for (int n = 0; n <= 5; ++n) {
        auto all = words(n, 3);
        for (auto a : all) {
            auto dist = distances(a);
            for (auto b : all) {
                int best = 999;
                for (const auto &[v, d] : dist) {
                    bool ok = true;
                    for (int i = 0; i < n; ++i)
                        ok &= v[i] != b[i];
                    if (ok)
                        best = std::min(best, d);
                }
                auto z = position_cost_avoid_equal(a, b);
                OK((best != 999) == bool(z));
                if (z)
                    OK(*z == U(best));
            }
        }
    }
    for (int n = 0; n <= 7; ++n) {
        V p(n);
        std::iota(p.begin(), p.end(), 0);
        do {
            V q = p;
            for (auto [i, j] : sort_with_prime_lengths(q)) {
                int len = j - i + 1;
                OK(i >= 0 && i < j && j < n);
                for (int d = 2; d * d <= len; ++d)
                    OK(len % d != 0);
                std::swap(q[i], q[j]);
            }
            OK(std::is_sorted(q.begin(), q.end()));
        } while (std::next_permutation(p.begin(), p.end()));
    }
    std::mt19937 rng(9804);
    for (int trial = 0; trial < 7000; ++trial) {
        int n = rng() % 8;
        V a(n), b(n);
        for (auto &x : a)
            x = rng() % std::max(1, n);
        for (auto &x : b)
            x = rng() % std::max(1, n);
        if (trial % 2) {
            std::iota(a.begin(), a.end(), 0);
            std::iota(b.begin(), b.end(), 0);
            std::shuffle(b.begin(), b.end(), rng);
            for (int i = 0; i < n; ++i)
                if (rng() & 1)
                    std::swap(a[i], b[i]);
        }
        int best = 99;
        for (int s = 0; s < (1 << n); ++s) {
            std::set<int> x, y;
            int c = 0;
            for (int i = 0; i < n; ++i) {
                bool t = s >> i & 1;
                c += t;
                x.insert(t ? b[i] : a[i]);
                y.insert(t ? a[i] : b[i]);
            }
            if (x == y && (int)x.size() == n)
                best = std::min(best, c);
        }
        auto r = flip_into_two_permutations(a, b);
        OK(bool(r) == (best != 99));
        if (r) {
            OK((int)r->size() == best);
            for (int i : *r)
                std::swap(a[i], b[i]);
            std::sort(a.begin(), a.end());
            std::sort(b.begin(), b.end());
            OK(a == b && std::adjacent_find(a.begin(), a.end()) == a.end());
        }
        V v(n), at(n), want;
        for (int i = 0; i < n; ++i) {
            v[i] = int(rng() % 11) - 5;
            at[i] = rng() % (i + 1);
            want.insert(want.begin() + at[i], v[i]);
        }
        OK(reconstruct_indexed_insertions(v, at) == want);
        V id(n), k(n);
        std::iota(id.begin(), id.end(), 0);
        std::shuffle(id.begin(), id.end(), rng);
        for (int i = 0; i < n; ++i)
            for (int j = 0; j < i; ++j)
                k[id[i]] += v[id[j]] >= v[id[i]];
        if (trial % 2 && n)
            k[rng() % n] = rng() % (n + 1);
        auto valid = [&](const V &p) {
            for (int i = 0; i < n; ++i) {
                int cnt = 0;
                for (int j = 0; j < i; ++j)
                    cnt += v[p[j]] >= v[p[i]];
                if (k[p[i]] != cnt)
                    return false;
            }
            return true;
        };
        std::sort(id.begin(), id.end());
        bool can = false;
        do {
            if (valid(id)) {
                can = true;
                break;
            }
        } while (std::next_permutation(id.begin(), id.end()));
        auto q = queue_from_taller_counts(v, k);
        OK(bool(q) == can);
        if (q)
            OK(valid(*q));
    }
    OK(best_inversion_swap({std::numeric_limits<int>::max(), -1})->change == -1);
    bool threw = false;
    try {
        reconstruct_indexed_insertions({1}, {1});
    } catch (const std::invalid_argument &) {
        threw = true;
    }
    OK(threw);
    std::cout << num << " finite oracle/replay checks\n";
}
