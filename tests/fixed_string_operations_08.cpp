#include "../daily/string/RecursiveWordEdits.hpp"
#include "../daily/string/NeighborWordReductions.hpp"
#include <cassert>
#include <iostream>
#include <map>
#include <queue>
#include <random>
#include <set>
using namespace eez::daily;
using S = std::string;
using Z = std::size_t;
using VS = std::vector<S>;
VS words(unsigned hi, S a) {
    VS v{""}, cur{""};
    while (hi--) {
        VS next;
        for (auto &s : cur)
            for (char c : a)
                next.push_back(s + c);
        v.insert(v.end(), next.begin(), next.end());
        cur = std::move(next);
    }
    return v;
}
bool sub(const S &a, const S &b) {
    Z j = 0;
    for (auto c : b)
        if (j < a.size() && a[j] == c)
            ++j;
    return j == a.size();
}
int main() {
    Z checks = 0;
    auto ab = words(7, "AB");
    for (auto &p : words(3, "AB")) {
        std::set<S> reach{p};
        std::queue<S> todo;
        todo.push(p);
        while (!todo.empty()) {
            auto s = todo.front();
            todo.pop();
            if (s.size() == 7)
                continue;
            auto t = s + "B";
            std::reverse(t.begin(), t.end());
            for (auto x : VS{s + "A", t})
                if (reach.insert(x).second)
                    todo.push(x);
        }
        for (auto &q : ab) {
            auto w = append_ab_and_reverse_plan(p, q);
            assert(bool(w) == reach.count(q));
            if (w) {
                auto s = p;
                for (char c : *w) {
                    s += c;
                    if (c == 'B')
                        std::reverse(s.begin(), s.end());
                }
                assert(s == q);
            }
            ++checks;
        }
    }
    std::map<S, std::map<S, Z>> memo;
    auto scr = [&](auto &&self, const S &p) -> const std::map<S, Z> & {
        if (auto it = memo.find(p); it != memo.end())
            return it->second;
        auto &out = memo[p];
        out[p] = 0;
        for (Z k = 1; k < p.size(); k++) {
            auto &a = self(self, p.substr(0, k));
            auto &b = self(self, p.substr(k));
            for (auto &[u, x] : a)
                for (auto &[v, y] : b) {
                    for (auto z : std::array<std::pair<S, Z>, 2>{{{u + v, x + y}, {v + u, 1 + x + y}}}) {
                        auto [it, ins] = out.emplace(z);
                        if (!ins)
                            it->second = std::min(it->second, z.second);
                    }
                }
        }
        return out;
    };
    auto bin = words(6, "ab");
    for (auto &p : bin) {
        auto &opts = scr(scr, p);
        for (auto &q : bin)
            if (q.size() == p.size()) {
                auto w = minimum_scramble_swaps(p, q);
                auto it = opts.find(q);
                assert(bool(w) == (it != opts.end()));
                if (w)
                    assert(*w == it->second);
                ++checks;
            }
    }
    auto good = [&](auto &&self, unsigned h, unsigned depth) -> VS {
        if (depth == 0)
            return {S(1, char('a' + h))};
        auto child = self(self, h + 1, depth - 1);
        VS out;
        S solid(1u << (depth - 1), char('a' + h));
        for (auto &s : child) {
            out.push_back(solid + s);
            out.push_back(s + solid);
        }
        return out;
    };
    std::mt19937 gen(912);
    for (unsigned depth = 0; depth <= 6; depth++) {
        auto candidates = good(good, 0, depth);
        for (unsigned j = 0; j < 150; j++) {
            S p(1u << depth, 'a');
            for (char &c : p)
                c = char('a' + gen() % 7);
            auto w = good_halves_substitutions(p);
            Z best = p.size();
            for (auto &t : candidates) {
                Z d = 0;
                for (Z i = 0; i < t.size(); i++)
                    d += t[i] != p[i];
                best = std::min(best, d);
            }
            assert(best == w.substitutions &&
                   std::find(candidates.begin(), candidates.end(), w.word) != candidates.end());
            ++checks;
        }
    }
    for (auto &p : bin)
        for (auto &q : words(4, "ab")) {
            Z best = 999;
            for (unsigned m = 1; m < (1u << p.size()); ++m) {
                S t;
                for (Z i = 0; i < p.size(); ++i)
                    if (m >> i & 1)
                        t += p[i];
                if (!sub(t, q))
                    best = std::min(best, t.size());
            }
            auto w = shortest_uncommon_selection(p, q);
            assert(bool(w) == (best != 999));
            if (w) {
                S s;
                for (auto i : *w)
                    s += p[i];
                assert(w->size() == best && !sub(s, q));
            }
            ++checks;
        }
    auto tri = words(5, "abc");
    for (auto &p : tri) {
        std::set<S> fused{p}, removed{p};
        for (auto state : std::array<std::set<S> *, 2>{&fused, &removed}) {
            std::queue<S> todo;
            todo.push(p);
            while (!todo.empty()) {
                auto s = todo.front();
                todo.pop();
                for (Z j = 1; j < s.size(); ++j)
                    if (s[j] != s[j - 1]) {
                        auto t = s;
                        if (state == &fused)
                            t.replace(j - 1, 2, 1, char('a' + 3 - (s[j] - 'a') - (s[j - 1] - 'a')));
                        else
                            t.erase(j - 1, 2);
                        if (state->insert(t).second)
                            todo.push(t);
                    }
            }
        }
        for (auto &q : words(3, "abc")) {
            auto w = ternary_neighbor_merge(p, q);
            assert(bool(w) == fused.count(q));
            if (w) {
                assert(w->size() == q.size());
                if (!w->empty())
                    assert(w->back() == p.size());
            }
            ++checks;
            auto r = adjacent_unlike_pair_erases(p, q);
            assert(bool(r) == removed.count(q));
            if (r) {
                S t;
                for (auto i : *r)
                    t += p[i];
                assert(t == q);
            }
            ++checks;
        }
        for (Z k = 0; k <= 5; k++) {
            Z best = p.size();
            for (unsigned m = 0; m < (1u << p.size()); ++m) {
                bool ok = true;
                for (Z i = 0; i < p.size(); i++)
                    if (!(m >> i & 1))
                        for (Z j = i + 1; j < p.size() && j - i <= k; j++)
                            if (!(m >> j & 1) && p[j] == p[i])
                                ok = false;
                if (ok)
                    best = std::min(best, Z(std::popcount(m)));
            }
            auto w = fresh_label_spacing(p, k);
            assert(w.size() == best);
            ++checks;
        }
    }
    for (auto &p : words(8, "abc")) {
        std::vector<Z> live, dead(p.size());
        for (Z i = 0; i < p.size(); i++)
            live.push_back(i);
        for (Z round = 1;; round++) {
            std::vector<Z> nxt;
            for (Z j = 0; j < live.size(); j++)
                if ((j && p[live[j]] != p[live[j - 1]]) ||
                    (j + 1 < live.size() && p[live[j]] != p[live[j + 1]]))
                    dead[live[j]] = round;
                else
                    nxt.push_back(live[j]);
            if (live == nxt)
                break;
            live = std::move(nxt);
        }
        auto w = color_boundary_erosion(p);
        S s;
        for (auto i : live)
            s += p[i];
        assert(w.remaining == s && w.removed_at == dead);
        ++checks;
    }
    for (auto &p : words(8, "01")) {
        Z best = p.size();
        auto solve = [&](auto &&self, Z i, S tails) -> void {
            if (i == p.size()) {
                best = std::min(best, tails.size());
                return;
            }
            for (Z j = 0; j < tails.size(); j++)
                if (tails[j] != p[i]) {
                    S t = tails;
                    t[j] = p[i];
                    self(self, i + 1, t);
                }
            if (tails.size() < best)
                self(self, i + 1, tails + p[i]);
        };
        solve(solve, 0, "");
        auto w = alternating_subsequence_tracks(p);
        assert(w);
        std::map<Z, char> tails;
        for (Z i = 0; i < p.size(); i++) {
            assert(!tails.count((*w)[i]) || tails[(*w)[i]] != p[i]);
            tails[(*w)[i]] = p[i];
        }
        assert(tails.size() == best);
        ++checks;
    }
    auto rom = [](const S &s) -> std::int64_t {
        constexpr std::array<int, 5> v{1, 10, 100, 1000, 10000};
        std::int64_t z = 0;
        for (Z i = 0; i < s.size(); i++) {
            bool neg = false;
            for (Z j = i + 1; j < s.size(); j++)
                neg = neg || s[j] > s[i];
            z += neg ? -v[s[i] - 'A'] : v[s[i] - 'A'];
        }
        return z;
    };
    auto candidates = words(4, "ABCDE");
    for (auto &p : words(4, "ABDE")) {
        std::vector<std::int64_t> best(p.size() + 1, std::numeric_limits<std::int64_t>::min());
        for (auto &q : candidates)
            if (p.size() == q.size()) {
                Z d = 0;
                for (Z i = 0; i < p.size(); i++)
                    d += p[i] != q[i];
                for (auto k = d; k <= p.size(); ++k)
                    best[k] = std::max(best[k], rom(q));
            }
        for (Z k = 0; k <= p.size(); k++) {
            assert(ranom_substitution_value(p, k) == best[k]);
            ++checks;
        }
    }
    assert(!alternating_subsequence_tracks("a"));
    assert(fresh_label_spacing(S(200000, 'a'), SIZE_MAX).size() == 199999);
    std::cout << checks << " independent comparisons passed\n";
}
