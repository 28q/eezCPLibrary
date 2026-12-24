#pragma once // eez CP Library:
             // https://github.com/28q/eezCPLibrary/blob/main/daily/string/WordFragmentsAndFilters.hpp
// https://28q.github.io/eezCPLibrary/daily/string/WordFragmentsAndFilters.hpp.html
#include <algorithm>
#include <array>
#include <cstddef>
#include <limits>
#include <map>
#include <optional>
#include <stdexcept>
#include <string>
#include <string_view>
#include <utility>
#include <vector>
#include "AhoCorasick.hpp"

namespace eez::daily {

struct AvoidFactorDeletion {
    std::size_t deletions;
    std::vector<std::size_t> kept;
};
// Delete positions so that no member of the literal lowercase dictionary occurs as a factor.
inline std::optional<AvoidFactorDeletion> delete_forbidden_factors(std::string_view p,
                                                                   const std::vector<std::string_view> &dict,
                                                                   std::size_t cap = 3000000) {
    for (char c : p)
        if (c < 'a' || c > 'z')
            throw std::invalid_argument("lowercase letters required");
    AhoCorasick ac(dict);
    auto w = std::size_t(ac.states());
    std::vector<bool> bad(w);
    for (std::size_t i = 0; i < dict.size(); ++i)
        bad[ac.terminal_state(i)] = true;
    if (bad[0])
        return std::nullopt;
    for (int a : ac.bfs_order())
        if (a)
            bad[a] = bad[a] || bad[ac.failure(a)];
    const auto n = p.size();
    if (n > cap / w)
        throw std::length_error("factor filter cap");
    std::vector<bool> keep(n * w);
    std::vector<std::size_t> d(w), next(w);
    for (auto i = n; i--;) {
        for (std::size_t a = 0; a < w; ++a) {
            auto b = ac.advance(static_cast<int>(a), p[i]);
            next[a] = 1 + d[a];
            if (!bad[b] && d[b] <= next[a]) {
                next[a] = d[b];
                keep[i * w + a] = true;
            }
        }
        d.swap(next);
    }
    AvoidFactorDeletion out{d[0], {}};
    int state = 0;
    for (std::size_t i = 0; i < n; ++i)
        if (keep[i * w + std::size_t(state)]) {
            out.kept.push_back(i);
            state = ac.advance(state, p[i]);
        }
    return out;
}
struct ParityWordRepair {
    std::size_t edits;
    std::optional<std::size_t> deleted;
    char even, odd;
};
// Delete at most one position and substitute any letters to obtain an even-length 2-periodic word.
inline ParityWordRepair repair_even_period_two(std::string_view p) {
    std::array<std::array<std::size_t, 26>, 2> left{}, right{};
    auto n = p.size();
    for (std::size_t i = 0; i < n; ++i) {
        if (p[i] < 'a' || p[i] > 'z')
            throw std::invalid_argument("lowercase letters required");
        ++right[i % 2][p[i] - 'a'];
    }
    ParityWordRepair best{n + 1, std::nullopt, 'a', 'a'};
    auto eval = [&](std::optional<std::size_t> drop) {
        std::size_t saved = 0;
        std::array<int, 2> letters{};
        for (int t = 0; t < 2; ++t) {
            std::size_t mx = 0;
            for (int c = 0; c < 26; ++c) {
                auto z = left[t][c] + right[t ^ (drop.has_value() ? 1 : 0)][c];
                if (z > mx) {
                    mx = z;
                    letters[t] = c;
                }
            }
            saved += mx;
        }
        if (n - saved < best.edits)
            best = {n - saved, drop, char('a' + letters[0]), char('a' + letters[1])};
    };
    if (n % 2 == 0)
        eval(std::nullopt);
    else
        for (std::size_t i = 0; i < n; ++i) {
            auto c = p[i] - 'a';
            --right[i % 2][c];
            eval(i);
            ++left[i % 2][c];
        }
    return best;
}
struct FactorAssembly {
    std::string word;
    std::vector<std::size_t> order;
};
// Assemble all equal-length fragments as consecutive length-k windows, each copy exactly once.
inline std::optional<FactorAssembly> assemble_kgrams(const std::vector<std::string_view> &grams) {
    if (grams.empty())
        return FactorAssembly{};
    const auto k = grams[0].size();
    if (!k)
        throw std::invalid_argument("nonempty fragments required");
    using Edge = std::pair<std::size_t, std::size_t>;
    std::map<std::string_view, std::size_t> ids;
    std::vector<std::vector<Edge>> adj;
    std::vector<std::size_t> in;
    auto id = [&](std::string_view s) {
        auto [it, fresh] = ids.emplace(s, ids.size());
        if (fresh) {
            adj.emplace_back();
            in.push_back(0);
        }
        return it->second;
    };
    for (std::size_t i = 0; i < grams.size(); ++i) {
        auto g = grams[i];
        if (g.size() != k)
            throw std::invalid_argument("fragment lengths differ");
        auto a = id(g.substr(0, k - 1)), b = id(g.substr(1));
        adj[a].emplace_back(b, i);
        ++in[b];
    }
    std::size_t plus = 0, minus = 0, start = id(grams[0].substr(0, k - 1));
    for (std::size_t a = 0; a < in.size(); ++a) {
        auto out = adj[a].size();
        if (out == in[a])
            continue;
        if (out > in[a] && out - in[a] == 1) {
            ++plus;
            start = a;
        } else if (in[a] > out && in[a] - out == 1)
            ++minus;
        else
            return std::nullopt;
    }
    if (plus != minus || plus > 1)
        return std::nullopt;
    const auto none = grams.size();
    std::vector<Edge> st{{start, none}};
    FactorAssembly result;
    while (!st.empty()) {
        auto [u, e] = st.back();
        if (adj[u].empty()) {
            st.pop_back();
            if (e != none)
                result.order.push_back(e);
        } else {
            auto v = adj[u].back();
            adj[u].pop_back();
            st.push_back(v);
        }
    }
    if (result.order.size() != none)
        return std::nullopt;
    std::reverse(result.order.begin(), result.order.end());
    result.word = grams[result.order[0]].substr(0, k - 1);
    for (auto e : result.order)
        result.word += grams[e].back();
    return result;
}
struct PrefixSuffixLabeling {
    std::string word, roles;
};
// All nonempty proper prefixes/suffixes of one n-byte word were shuffled.
inline std::vector<PrefixSuffixLabeling>
restore_prefix_suffix_fragments(std::size_t n, const std::vector<std::string_view> &pieces) {
    if (n < 2)
        throw std::invalid_argument("word length must be at least two");
    if (pieces.size() % 2 || pieces.size() / 2 != n - 1)
        return {};
    std::vector<std::array<std::size_t, 2>> by(n);
    std::vector<unsigned char> num(n);
    for (std::size_t i = 0; i < pieces.size(); ++i) {
        auto j = pieces[i].size();
        if (!j || j >= n || num[j] == 2)
            return {};
        by[j][num[j]++] = i;
    }
    auto x = by[n - 1][0], y = by[n - 1][1];
    std::vector<PrefixSuffixLabeling> out;
    for (int t = 0; t < 2; ++t) {
        std::string s(pieces[x]);
        s += pieces[y].back();
        std::swap(x, y);
        if (!out.empty() && out[0].word == s)
            continue;
        std::string roles(pieces.size(), 'S');
        bool good = true;
        std::string_view v = s;
        for (std::size_t k = 1; k < n; ++k) {
            auto [a, b] = by[k];
            if (pieces[a] == v.substr(0, k) && pieces[b] == v.substr(n - k)) {
                roles[a] = 'P';
            } else if (pieces[b] == v.substr(0, k) && pieces[a] == v.substr(n - k)) {
                roles[b] = 'P';
            } else {
                good = false;
                break;
            }
        }
        if (good)
            out.push_back({std::move(s), std::move(roles)});
    }
    return out;
}
struct PredecessorIntervals {
    std::string word;
    std::vector<std::pair<std::size_t, std::size_t>> ranges;
};
// Choose exactly k maximal nonempty disjoint blocks separated by at least one untouched letter.
inline std::optional<PredecessorIntervals> smallest_interval_predecessors(std::string_view p, std::size_t k) {
    const auto n = p.size();
    for (char c : p)
        if (c < 'a' || c > 'z')
            throw std::invalid_argument("lowercase letters required");
    if (k > n / 2 + n % 2)
        return std::nullopt;
    PredecessorIntervals out{std::string(p), {}};
    std::size_t used = 0;
    bool prev = false;
    for (std::size_t i = 0; i < n; ++i) {
        bool best = p[i] != 'a';
        auto feasible = [&](bool x) {
            auto groups = used + (x && !prev), rem = n - i - 1;
            auto more = rem / 2 + (rem % 2 && !x);
            return groups <= k && k - groups <= more;
        };
        if (!feasible(best))
            best = !best;
        if (best) {
            if (!prev) {
                out.ranges.emplace_back(i, i + 1);
                ++used;
            } else
                out.ranges.back().second = i + 1;
            out.word[i] = p[i] == 'a' ? 'z' : char(p[i] - 1);
        }
        prev = best;
    }
    return out;
}
} // namespace eez::daily
