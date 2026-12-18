#include "../daily/string/DamerauLevenshtein.hpp"
#include "../daily/string/LongestPalindromicSubsequence.hpp"
#include "../daily/string/PrefixBorderIndex.hpp"
#include "../daily/string/PrefixFunctionReconstruction.hpp"
#include "../daily/string/RunLengthPatternMatching.hpp"
#include <algorithm>
#include <cassert>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <map>
#include <queue>
#include <random>
#include <span>
#include <string>
#include <string_view>
#include <unordered_map>
#include <utility>
#include <vector>
using namespace eez::daily;

static std::string word(std::mt19937& g, unsigned n, unsigned alph, unsigned offset = 0) {
    std::string s(n, '\0');
    for (char& x : s) x = char(offset + g() % alph);
    return s;
}

template<class S>
static std::vector<std::size_t> enumerate_prefix(const S& v) {
    std::vector<std::size_t> out(v.size());
    for (std::size_t i = 1; i < v.size(); ++i)
        for (std::size_t n = 1; n <= i; ++n)
            if (std::equal(v.begin(), v.begin() + n, v.begin() + (i + 1 - n))) out[i] = n;
    return out;
}

static std::vector<std::string> words(unsigned n) {
    std::vector<std::string> out{""};
    for (std::size_t i = 0; i < out.size(); ++i)
        if (out[i].size() < n)
            for (char c : {char(0), char(250), char(255)}) out.push_back(out[i] + c);
    return out;
}

static std::unordered_map<std::string, unsigned> edit_oracle(const std::string& a) {
    std::unordered_map<std::string, unsigned> d{{a, 0}};
    std::queue<std::string> q;
    q.push(a);
    while (!q.empty()) {
        auto s = q.front(); q.pop();
        const auto next = d.at(s) + 1;
        if (next > 3) continue;
        const auto add = [&](std::string t) { if (d.emplace(t, next).second) q.push(std::move(t)); };
        for (std::size_t i = 0; i <= s.size(); ++i) {
            for (char c : {char(0), char(250), char(255)}) {
                auto t = s; t.insert(i, 1, c); add(t);
                if (i < s.size()) { t = s; t[i] = c; add(t); }
            }
            if (i < s.size()) { auto t = s; t.erase(i, 1); add(t); }
            if (i + 1 < s.size()) { auto t = s; std::swap(t[i], t[i + 1]); add(t); }
        }
    }
    return d;
}

int main() {
    std::mt19937 g(503911);
    for (const auto& a : words(3)) {
        const auto d = edit_oracle(a);
        for (const auto& b : words(3)) assert(damerau_levenshtein(a, b) == d.at(b));
    }
    assert(damerau_levenshtein("CA", "ABC") == 2);
    for (int t = 0; t < 1200; ++t) {
        const auto s = word(g, g() % 14, 4, g() % 2 ? 250 : 0);
        std::size_t max = 0;
        for (unsigned m = 0; m < (1u << s.size()); ++m) {
            std::string chosen;
            for (std::size_t i = 0; i < s.size(); ++i) if (m >> i & 1) chosen.push_back(s[i]);
            if (std::equal(chosen.begin(), chosen.end(), chosen.rbegin()))
                max = std::max(max, chosen.size());
        }
        const auto answer = longest_palindromic_subsequence(s);
        assert(answer.length == max && answer.positions.size() == max);
        std::string witness;
        for (auto i : answer.positions) { assert(i < s.size()); witness.push_back(s[i]); }
        assert(std::is_sorted(answer.positions.begin(), answer.positions.end()));
        assert(std::adjacent_find(answer.positions.begin(), answer.positions.end()) == answer.positions.end());
        assert(std::equal(witness.begin(), witness.end(), witness.rbegin()));
        const auto score = longest_palindromic_subsequence(s, false);
        assert(score.length == max && score.positions.empty());
    }
    for (std::size_t n = 0; n <= 8; ++n) for (unsigned alph = 1; alph <= 4; ++alph) {
        std::map<std::vector<std::size_t>, std::vector<unsigned>> exact;
        const auto gen = [&](auto&& self, std::vector<unsigned> v) -> void {
            if (v.size() == n) { exact.try_emplace(enumerate_prefix(v), v); return; }
            v.push_back(0);
            for (unsigned k = 0; k < alph; ++k) { v.back() = k; self(self, v); }
        };
        gen(gen, {});
        const auto check = [&](auto&& self, std::vector<std::size_t> p) -> void {
            if (p.size() == n) {
                const auto found = exact.find(p);
                const auto got = reconstruct_prefix_function(p, alph);
                assert(got.has_value() == (found != exact.end()));
                if (got) assert(*got == found->second);
                return;
            }
            p.push_back(0);
            for (std::size_t i = 0; i < p.size(); ++i) { p.back() = i; self(self, p); }
        };
        check(check, {});
    }
    for (int t = 0; t < 300; ++t) {
        const auto s = word(g, g() % 240, g() % 4 + 1);
        const auto p = enumerate_prefix(s);
        const auto out = reconstruct_prefix_function(p);
        assert(out && enumerate_prefix(*out) == p);
    }
    assert(!reconstruct_prefix_function(std::vector<std::size_t>{2, 0}));
    assert(!reconstruct_prefix_function(std::vector<std::size_t>{0}, 0));
    for (int t = 0; t < 1500; ++t) {
        const auto s = word(g, g() % 26, g() % 4 + 1);
        const PrefixBorderIndex tree(s);
        std::vector<std::vector<std::size_t>> borders(s.size() + 1);
        for (std::size_t i = 0; i <= s.size(); ++i) {
            auto& b = borders[i];
            for (std::size_t len = 0; len <= i; ++len)
                if (s.compare(0, len, s, i - len, len) == 0) b.push_back(len);
            std::reverse(b.begin(), b.end());
            assert(tree.border_count(i) == b.size());
            for (std::size_t k = 0; k < b.size(); ++k) assert(tree.kth_border(i, k) == b[k]);
            if (i) assert(tree.proper_border(i) == b[1]);
            std::size_t count = 0;
            for (std::size_t j = 0; j + i <= s.size(); ++j) count += s.compare(0, i, s, j, i) == 0;
            assert(tree.occurrences(i) == count);
        }
        for (std::size_t i = 0; i <= s.size(); ++i) for (std::size_t j = 0; j <= s.size(); ++j) {
            for (auto k : borders[i]) if (std::find(borders[j].begin(), borders[j].end(), k) != borders[j].end()) {
                assert(tree.common_border(i, j) == k);
                break;
            }
        }
    }
    for (int t = 0; t < 10000; ++t) {
        const auto s = word(g, g() % 80, 5, t % 2 ? 250 : 0), p = word(g, g() % 24, 5, t % 2 ? 250 : 0);
        const auto runs = [&](std::string_view x) {
            std::vector<TextRun<char>> out;
            for (char c : x) {
                if (g() % 5 == 0) out.push_back({char(100), 0});
                if (!out.empty() && out.back().symbol == c && g() % 2 == 0) ++out.back().length;
                else out.push_back({c, 1});
            }
            return out;
        };
        const auto text = runs(s), pat = runs(p);
        std::vector<std::uint64_t> got, expected;
        for (const auto& [l, r] : run_length_occurrences<char>(text, pat))
            for (auto i = l; i <= r; ++i) got.push_back(i);
        for (std::size_t i = 0; i + p.size() <= s.size(); ++i)
            if (s.compare(i, p.size(), p) == 0) expected.push_back(i);
        assert(got == expected);
    }
    {
        constexpr auto max = std::numeric_limits<std::uint64_t>::max();
        const TextRun<int> a[]{{4, max - 3}, {7, 3}}, b[]{{4, 2}, {7, 1}};
        const auto result = run_length_occurrences<int>(a, b);
        assert(result.size() == 1 && result[0].first == max - 5 && result[0].second == max - 5);
        const auto empty = run_length_occurrences<int>(a, {});
        assert(empty.size() == 1 && empty[0].first == 0 && empty[0].second == max);
        const TextRun<int> overflow[]{{4, max}, {4, 1}};
        bool bad = false;
        try { (void)run_length_occurrences<int>(overflow, b); }
        catch (const std::length_error&) { bad = true; }
        assert(bad);
    }
    {
        const std::string s(500000, 'a');
        const PrefixBorderIndex index(s);
        assert(index.occurrences(2) == 499999 && index.common_border(400000, 499999) == 400000);
        std::vector<TextRun<int>> t(100000), p(3000);
        for (std::size_t i = 0; i < t.size(); ++i) t[i] = {int(i & 1), 5};
        std::copy_n(t.begin(), p.size(), p.begin());
        assert(run_length_occurrences<int>(t, p).size() == 48501);
    }
}
