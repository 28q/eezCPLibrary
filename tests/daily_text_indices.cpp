#include "../daily/string/FMIndex.hpp"
#include "../daily/string/OrderPreservingMatching.hpp"
#include "../daily/string/ShortestAbsentSubsequence.hpp"
#include "../daily/string/SuffixTree.hpp"
#include <algorithm>
#include <array>
#include <cassert>
#include <climits>
#include <cstddef>
#include <numeric>
#include <queue>
#include <random>
#include <span>
#include <string>
#include <string_view>
#include <vector>
using namespace eez::daily;

static std::string word(std::mt19937& g, unsigned n, unsigned k, unsigned offset = 0) {
    std::string s(n, '\0');
    for (char& c : s) c = char(offset + g() % k);
    return s;
}

static std::vector<int> naive_sa(std::string_view s) {
    std::vector<int> suffixes(s.size() + 1);
    std::iota(suffixes.begin(), suffixes.end(), 0);
    std::sort(suffixes.begin(), suffixes.end(), [&](int a, int b) { return s.substr(a) < s.substr(b); });
    return suffixes;
}

template<class Compare, class Text, class Pattern>
static std::vector<std::size_t> naive_opm(const Text& t, const Pattern& p, Compare cmp) {
    std::vector<std::size_t> out;
    for (std::size_t s = 0; s + p.size() <= t.size(); ++s) {
        bool ok = true;
        for (std::size_t i = 0; i < p.size(); ++i)
            for (std::size_t j = 0; j < p.size(); ++j)
                ok &= cmp(t[s + i], t[s + j]) == cmp(p[i], p[j]);
        if (ok) out.push_back(s);
    }
    return out;
}

static std::optional<std::string> absent_oracle(std::string_view text, std::string alphabet) {
    if (alphabet.empty()) return std::nullopt;
    std::sort(alphabet.begin(), alphabet.end(), [](unsigned char a, unsigned char b) { return a < b; });
    alphabet.erase(std::unique(alphabet.begin(), alphabet.end()), alphabet.end());
    const auto contained = [&](std::string_view s) {
        std::size_t i = 0;
        for (char c : text) if (i < s.size() && c == s[i]) ++i;
        return i == s.size();
    };
    std::queue<std::string> q;
    q.push("");
    while (true) {
        auto s = q.front(); q.pop();
        if (!contained(s)) return s;
        for (char c : alphabet) q.push(s + c);
    }
}

int main() {
    std::mt19937 g(167499);
    for (int t = 0; t < 2800; ++t) {
        const auto s = word(g, g() % 90, 1 + g() % 40, t % 2 ? 214 : 0);
        const auto expected = naive_sa(s);
        const SuffixTree tree(s);
        const auto sa = tree.suffix_array();
        assert(std::equal(sa.begin(), sa.end(), expected.begin(), expected.end()));
        const auto ns = tree.nodes();
        assert(ns.size() <= 2 * s.size() + 1);
        for (std::size_t v = 0; v < ns.size(); ++v) {
            const auto& nd = ns[v];
            std::string path;
            for (int p = int(v); p != 0; p = ns[p].parent) {
                const auto [l, r] = tree.edge(p);
                assert(0 <= l && l < r && r <= int(s.size()));
                path.insert(0, s.substr(l, r - l));
                if (p == int(v)) assert(r - l == nd.depth - ns[nd.parent].depth);
            }
            assert(path.size() == std::size_t(nd.depth));
            if (nd.suffix_start >= 0) {
                assert(tree.suffix_node(nd.suffix_start) == int(v));
                assert(path == s.substr(nd.suffix_start));
            } else assert(nd.children.size() >= 2);
            for (std::size_t i = 1; i < nd.children.size(); ++i)
                assert(static_cast<unsigned char>(s[ns[nd.children[i - 1]].edge_begin]) <
                       static_cast<unsigned char>(s[ns[nd.children[i]].edge_begin]));
            for (std::size_t k = 0; k < expected.size(); ++k) {
                const bool in = int(k) >= nd.rank_begin && int(k) < nd.rank_end;
                assert(s.substr(expected[k]).starts_with(path) == in);
            }
        }
        const FMIndex fm(s, 1 + g() % 120);
        for (std::size_t row = 0; row < expected.size(); ++row) assert(fm.locate(row) == std::size_t(expected[row]));
        for (int i = 0; i < 24; ++i) {
            const auto p = i % 2 == 0 || s.empty() ? word(g, g() % 9, 4, t % 2 ? 214 : 0)
                                                  : s.substr(g() % s.size(), g() % 12);
            std::vector<std::size_t> hits;
            for (auto j : expected) if (s.substr(j).starts_with(p)) hits.push_back(j);
            assert(fm.count(p) == hits.size());
            assert(fm.occurrences(p) == hits);
        }
    }
    for (int t = 0; t < 14000; ++t) {
        const auto a = word(g, g() % 75, 1 + g() % 8, t % 2 ? 240 : 0);
        const auto p = word(g, g() % 30, 1 + g() % 8, t % 2 ? 0 : 240);
        assert(order_preserving_occurrences(a, p) == naive_opm(a, p, std::less<>{}));
        std::vector<int> x(a.begin(), a.end());
        std::vector<long long> y(p.begin(), p.end());
        const auto cmp = [](auto b, auto c) { return (b & 3) > (c & 3); };
        assert(order_preserving_occurrences(std::span(x), std::span(y), cmp) == naive_opm(x, y, cmp));
    }
    for (int t = 0; t < 13000; ++t) {
        const auto a = word(g, g() % 12, 1 + g() % 4, t % 2 ? 250 : 0);
        const auto alpha = word(g, g() % 8, 1 + g() % 4, t % 2 ? 250 : 0);
        assert(shortest_absent_subsequence(a, alpha) == absent_oracle(a, alpha));
    }
    {
        const long long a[]{LLONG_MIN, LLONG_MAX, LLONG_MIN}, alphabet[]{LLONG_MAX, LLONG_MIN, LLONG_MAX};
        const auto s = shortest_absent_subsequence(std::span(a), std::span(alphabet));
        assert(s && *s == (std::vector<long long>{LLONG_MAX, LLONG_MAX}));
        const SuffixTree tree{std::span(a)};
        assert(tree.suffix_array()[0] == 3 && tree.suffix_array()[1] == 2);
        assert(!shortest_absent_subsequence("abc", ""));
        constexpr unsigned n = 250000;
        const std::string repeated(n, char(255));
        const FMIndex fm(repeated, 37);
        assert(fm.count(std::string(10001, char(255))) == 240000);
        for (unsigned i = 0; i < n; i += 371) assert(fm.locate(i) == n - i);
        const auto absent = shortest_absent_subsequence(repeated, repeated.substr(0, 1));
        assert(absent && absent->size() == repeated.size() + 1);
        const SuffixTree dense(repeated);
        assert(dense.nodes().size() == n + 1 && dense.nodes()[0].rank_end == int(n + 1));
    }
}
