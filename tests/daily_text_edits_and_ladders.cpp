#include "../daily/string/DynamicStringHash.hpp"
#include "../daily/string/GlobMatcher.hpp"
#include "../daily/string/SubsequenceOccurrenceRank.hpp"
#include "../daily/string/WordLadderIndex.hpp"
#include <algorithm>
#include <cassert>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <numeric>
#include <optional>
#include <random>
#include <span>
#include <string>
#include <string_view>
#include <utility>
#include <vector>
using namespace eez::daily;

static std::string word(std::mt19937& g, unsigned n, unsigned alphabet, unsigned base = 0) {
    std::string s(n, '\0');
    for (auto& c : s) c = char(base + g() % alphabet);
    return s;
}
static std::vector<std::size_t> glob_oracle(std::string_view text,
                                           const std::vector<std::pair<char, unsigned char>>& tokens) {
    std::vector<bool> a(text.size() + 1), b(a.size());
    a[0] = true;
    for (const auto& [kind, c] : tokens) {
        b[0] = kind == '*' && a[0];
        for (std::size_t i = 1; i < a.size(); ++i)
            if (kind == '*') b[i] = a[i] || b[i - 1];
            else b[i] = a[i - 1] && (kind == '?' || c == static_cast<unsigned char>(text[i - 1]));
        a.swap(b);
    }
    std::vector<std::size_t> out;
    for (std::size_t i = 0; i < a.size(); ++i) if (a[i]) out.push_back(i);
    return out;
}

static bool near(std::string_view a, std::string_view b) {
    std::size_t diff = 0;
    for (std::size_t i = 0; i < a.size(); ++i) diff += a[i] != b[i];
    return diff == 1;
}
static std::optional<std::size_t> ladder_oracle(const std::vector<std::string_view>& w, std::size_t s,
                                                std::size_t t) {
    if (w[s] == w[t]) return 0;
    std::vector<std::size_t> d(w.size(), w.size()), q{s};
    d[s] = 0;
    for (std::size_t i = 0; i < q.size(); ++i) {
        const auto v = q[i];
        if (v == t) return d[v];
        for (std::size_t j = 0; j < w.size(); ++j)
            if (d[j] == w.size() && near(w[v], w[j])) { d[j] = d[v] + 1; q.push_back(j); }
    }
    return std::nullopt;
}

int main() {
    std::mt19937 g(763272);
    for (int rep = 0; rep < 14500; ++rep) {
        std::vector<std::pair<char, unsigned char>> tokens;
        std::string pattern;
        for (unsigned n = rep % 7 ? g() % 45 : 61 + g() % 215, i = 0; i < n; ++i) {
            const char kind = "*?l"[g() % 3];
            if (kind != 'l') { tokens.emplace_back(kind, 0); pattern.push_back(kind); }
            else {
                const auto c = static_cast<unsigned char>(g() % 2 ? g() % 8 : "*?\\xyz"[g() % 6]);
                tokens.emplace_back('l', c);
                if (c == '*' || c == '?' || c == '\\' || g() % 3 == 0) pattern += '\\';
                pattern += static_cast<char>(c);
            }
        }
        const auto text = word(g, g() % 290, g() % 12 + 1, rep % 2 ? 0 : 215);
        const GlobMatcher index(pattern);
        const auto expect = glob_oracle(text, tokens);
        assert(index.prefix_lengths(text) == expect);
        assert(index.matches(text) == (!expect.empty() && expect.back() == text.size()));
    }
    {
        bool bad = false;
        try { GlobMatcher index("x\\"); }
        catch (const std::invalid_argument&) { bad = true; }
        assert(bad);
        const std::string text(290000, 'x');
        const auto a = GlobMatcher(std::string(131, '?') + "*x").prefix_lengths(text);
        assert(a.front() == 132 && a.back() == text.size());
    }
    for (int t = 0; t < 700; ++t) {
        std::string s = word(g, g() % 240, 5, t % 2 ? 250 : 0);
        const DynamicStringHash::Residues bases{21930733, 53982813};
        DynamicStringHash idx(s, bases);
        for (int rep = 0; rep < 150; ++rep) {
            if (!s.empty() && rep % 4 == 0) {
                const auto i = g() % s.size();
                const auto c = static_cast<unsigned char>(g());
                idx.set(i, c); s[i] = static_cast<char>(c);
                assert(idx.get(i) == c);
            }
            const auto interval = [&] {
                auto l = g() % (s.size() + 1), r = g() % (s.size() + 1);
                if (l > r) std::swap(l, r);
                return std::pair{l, r};
            };
            const auto [a, b] = interval();
            const auto [c, d] = interval();
            const auto v = std::string_view(s).substr(a, b - a), w = std::string_view(s).substr(c, d - c);
            const auto got = idx.query(a, b);
            const auto hash = [&](auto begin, auto end) {
                DynamicStringHash::Hash out;
                for (; begin != end; ++begin) {
                    for (unsigned k = 0; k < 2; ++k)
                        out.value[k] = (out.value[k] * bases[k] + static_cast<unsigned char>(*begin) + 1) %
                                       DynamicStringHash::moduli[k];
                    ++out.length;
                }
                return out;
            };
            assert(got.forward == hash(v.begin(), v.end()) && got.reverse == hash(v.rbegin(), v.rend()));
            assert(idx.probably_equal(a, b, c, d) == (v == w));
            assert(idx.probably_palindrome(a, b) == std::equal(v.begin(), v.end(), v.rbegin()));
            assert(idx.probable_lcp(a, b, c, d) == std::size_t(std::mismatch(v.begin(), v.end(), w.begin(), w.end()).first - v.begin()));
        }
        auto copy = idx;
        if (!s.empty()) {
            const auto old = copy.get(0);
            idx.set(0, old ^ 127);
            assert(copy.get(0) == old && copy.query(0, 1).forward != idx.query(0, 1).forward);
        }
    }
    for (int t = 0; t < 4100; ++t) {
        const auto s = word(g, g() % 13, 4, t % 2 ? 250 : 0), p = word(g, g() % 9, 4, t % 2 ? 250 : 0);
        const SubsequenceOccurrenceRank idx(s, p);
        std::vector<std::vector<std::size_t>> ways;
        for (unsigned mask = 0; mask < (1u << s.size()); ++mask) {
            std::vector<std::size_t> selected;
            std::string v;
            for (std::size_t i = 0; i < s.size(); ++i) if (mask >> i & 1) {
                selected.push_back(i);
                v.push_back(s[i]);
            }
            if (v == p) ways.push_back(std::move(selected));
        }
        std::sort(ways.begin(), ways.end());
        assert(idx.count_suffix() == (SubsequenceOccurrenceRank::Count{ways.size(), false}));
        for (std::size_t k = 0; k < ways.size(); ++k) {
            assert(idx.kth(k) == ways[k]);
            assert(idx.rank(ways[k]) == (SubsequenceOccurrenceRank::Count{k, false}));
        }
        assert(!idx.kth(ways.size()));
        if (!p.empty()) assert(!idx.rank(std::vector<std::size_t>(p.size(), s.size())));
    }
    {
        const SubsequenceOccurrenceRank idx(std::string(100, 'x'), std::string(50, 'x'));
        const auto max = std::numeric_limits<std::uint64_t>::max();
        assert(idx.count_suffix().overflow && idx.count_suffix(100, 50).value == 1);
        const auto w = idx.kth(max);
        assert(w && idx.rank(*w) == (SubsequenceOccurrenceRank::Count{max, false}));
        std::vector<std::size_t> last(50);
        std::iota(last.begin(), last.end(), std::size_t{50});
        assert(idx.rank(last)->overflow);
    }
    for (int t = 0; t < 4200; ++t) {
        const unsigned len = g() % 8, alph = 1 + g() % 6;
        std::vector<std::string> words(2 + g() % 50);
        std::vector<std::string_view> view;
        for (auto& w : words) { w = word(g, len, alph, t % 2 ? 240 : 0); view.emplace_back(w); }
        const WordLadderIndex index(view);
        for (int rep = 0; rep < 14; ++rep) {
            const auto i = g() % words.size(), j = g() % words.size();
            const auto expected = ladder_oracle(view, i, j);
            const auto got = index.shortest_path(i, j);
            assert(got.has_value() == expected.has_value());
            if (!got) continue;
            assert(got->size() == *expected + 1);
            assert(got->front() == i && view[got->back()] == view[j]);
            for (std::size_t k = 1; k < got->size(); ++k) assert(near(view[(*got)[k - 1]], view[(*got)[k]]));
        }
    }
    {
        std::vector<std::string> words(1 << 14, std::string(14, '0'));
        std::vector<std::string_view> view;
        for (unsigned i = 0; i < words.size(); ++i) {
            for (unsigned j = 0; j < 14; ++j) words[i][j] = char('0' + (i >> j & 1));
            view.emplace_back(words[i]);
        }
        const WordLadderIndex idx(view);
        assert(idx.shortest_path(0, words.size() - 1)->size() == 15);
    }
}
