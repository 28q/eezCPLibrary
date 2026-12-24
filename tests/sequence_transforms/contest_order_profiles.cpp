#include "../../daily/algorithm/ContestOrderProfiles.hpp"
#include <iostream>
#include <queue>
#include <random>
using namespace eez::daily::arrangement;
using V = std::vector<int>;
using T = std::array<int, 3>;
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
auto windows(const V &v) {
    std::vector<T> out;
    for (int i = 2; i < (int)v.size(); ++i) {
        T t{v[i - 2], v[i - 1], v[i]};
        std::sort(t.begin(), t.end());
        out.push_back(t);
    }
    std::sort(out.begin(), out.end());
    return out;
}
V mx(V a) {
    for (int i = 1; i < (int)a.size(); ++i)
        a[i] = std::max(a[i], a[i - 1]);
    return a;
}
int collect(const V &p) {
    int t = 0, r = 0, n = p.size();
    while (t < n) {
        ++r;
        for (int x : p)
            if (x == t)
                ++t;
    }
    return r;
}
std::vector<V> words(int n, int d) {
    std::vector<V> list(1);
    while (n--) {
        std::vector<V> more;
        for (auto v : list) {
            v.push_back(0);
            for (int i = 0; i < d; ++i) {
                v.back() = i;
                more.push_back(v);
            }
        }
        list.swap(more);
    }
    return list;
}
std::vector<U> ors(const std::vector<U> &a, const V &ix) {
    std::vector<U> out;
    U cur = 0;
    for (int i : ix) {
        cur |= a[i];
        out.push_back(cur);
    }
    return out;
}
int main() {
    std::mt19937 rng(761877);
    for (int n = 0; n <= 8; ++n) {
        V goal = id(n), p = goal;
        std::map<V, std::pair<V, V>> ext;
        std::map<std::vector<T>, std::vector<V>> triple;
        do {
            auto &e = ext[mx(p)];
            if (e.first.empty())
                e.first = p;
            e.second = p;
            triple[windows(p)].push_back(p);
            auto packet = sort_by_reversing_packet_order(p);
            V v = p;
            OK((int)packet.size() <= std::max(0, n - 1));
            for (auto lens : packet) {
                std::vector<V> seq;
                int at = 0;
                for (int l : lens) {
                    OK(l > 0 && at + l <= n);
                    seq.emplace_back(v.begin() + at, v.begin() + at + l);
                    at += l;
                }
                OK(at == n && lens.size() >= 2);
                v.clear();
                while (!seq.empty()) {
                    v.insert(v.end(), seq.back().begin(), seq.back().end());
                    seq.pop_back();
                }
            }
            OK(v == goal);
            for (int k = 1; k <= n; ++k) {
                int t = best_fixed_window_sort(p, k);
                V best;
                for (int l = 0; l + k <= n; ++l) {
                    v = p;
                    std::sort(v.begin() + l, v.begin() + l + k);
                    best = std::max(best, v);
                }
                v = p;
                std::sort(v.begin() + t, v.begin() + t + k);
                OK(v == best);
            }
            if (n <= 7) {
                CollectingNumberRounds c(p);
                v = p;
                OK(c.rounds() == collect(v));
                for (int j = 0; j < n; ++j) {
                    int k = int(rng() % n);
                    std::swap(v[j], v[k]);
                    OK(c.swap_positions(j, k) == collect(v));
                }
            }
        } while (std::next_permutation(p.begin(), p.end()));
        for (const auto &[q, e] : ext) {
            auto out = permutations_with_prefix_maxima(q);
            OK(out && out->least == e.first && out->greatest == e.second);
        }
        for (const auto &[trip, list] : triple)
            OK(restore_unordered_triple_windows(n, trip) == list);
        for (int t = 0; t < 200; ++t) {
            V q(n);
            for (int &x : q)
                x = int(rng() % (n + 3)) - 1;
            OK(bool(permutations_with_prefix_maxima(q)) == ext.contains(q));
        }
        if (n >= 3)
            for (int t = 0; t < 150; ++t) {
                std::vector<T> tri(n - 2);
                for (auto &x : tri) {
                    for (int &j : x)
                        j = rng() % n;
                    std::sort(x.begin(), x.end());
                }
                std::sort(tri.begin(), tri.end());
                auto f = triple.find(tri);
                auto out = restore_unordered_triple_windows(n, tri);
                OK(f == triple.end() ? out.empty() : f->second == out);
            }
    }
    for (int n = 0; n <= 6; ++n) {
        auto all = words(n, 3);
        std::map<V, int> group;
        int code = 0;
        for (auto p : all)
            if (!group.contains(p)) {
                std::queue<V> todo;
                todo.push(p);
                group[p] = code;
                while (!todo.empty()) {
                    auto v = todo.front();
                    todo.pop();
                    for (int i = 0; i < n; ++i)
                        for (int j = 0; j < i; ++j)
                            if (v[i] == v[j]) {
                                V w = v;
                                std::reverse(w.begin() + j, w.begin() + i + 1);
                                if (group.emplace(w, code).second)
                                    todo.push(w);
                            }
                }
                ++code;
            }
        for (const auto &[p, g] : group)
            for (const auto &[q, h] : group)
                OK(reverse_between_equal_endpoints(p, q) == (g == h));
    }
    for (int n = 0; n <= 6; ++n) {
        V goal = id(n);
        for (int t = 0; t < 6; ++t) {
            V color(n);
            for (int &x : color)
                x = rng() % 3;
            std::queue<V> q;
            std::map<V, std::pair<int, int>> d;
            d[goal] = {0, 0};
            q.push(goal);
            while (!q.empty()) {
                auto v = q.front();
                q.pop();
                auto [depth, score] = d[v];
                for (int j = 0; j < n; ++j)
                    for (int i = 0; i < j; ++i) {
                        std::swap(v[i], v[j]);
                        int r = score + (color[i] == color[j]);
                        auto [it, fresh] = d.emplace(v, std::pair{depth + 1, r});
                        if (fresh)
                            q.push(v);
                        else if (it->second.first == depth + 1)
                            it->second.second = std::max(it->second.second, r);
                        std::swap(v[i], v[j]);
                    }
            }
            for (auto &[v, c] : d) {
                auto a = maximize_same_color_shortest_swaps(v, color);
                OK(a.swaps == c.first && a.reward == c.second);
            }
        }
    }
    for (int rep = 0; rep < 1800; ++rep) {
        int n = rng() % 9;
        auto p = id(n);
        std::shuffle(p.begin(), p.end(), rng);
        int k = rng() % 10;
        V todo = p, team(n);
        int who = 0;
        while (!todo.empty()) {
            int j = int(std::max_element(todo.begin(), todo.end()) - todo.begin());
            int l = std::max(0, j - k), r = std::min((int)todo.size(), j + k + 1);
            for (int i = l; i < r; ++i)
                team[todo[i]] = who;
            todo.erase(todo.begin() + l, todo.begin() + r);
            who ^= 1;
        }
        auto a = alternating_priority_neighborhood_draft(p, k);
        for (int i = 0; i < n; ++i)
            OK(a[i] == team[p[i]]);
        std::vector<std::pair<int, bool>> ops;
        auto w = p;
        for (int t = 0; t < 15; ++t) {
            int r = rng() % (n + 1);
            bool asc = rng() & 1;
            ops.emplace_back(r, asc);
            std::sort(w.begin(), w.begin() + r);
            if (!asc)
                std::reverse(w.begin(), w.begin() + r);
        }
        OK(apply_prefix_sort_schedule(p, ops) == w);
        std::vector<U> bits(n);
        for (auto &x : bits)
            x = rng() % 32;
        auto v = id(n);
        std::vector<U> best;
        do {
            best = std::max(best, ors(bits, v));
        } while (std::next_permutation(v.begin(), v.end()));
        OK(ors(bits, maximum_prefix_or_order(bits)) == best);
    }
    std::cout << num << " oracle/replay checks\n";
}
