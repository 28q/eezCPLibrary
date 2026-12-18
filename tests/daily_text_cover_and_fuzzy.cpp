#include "../daily/string/ApproximateDictionary.hpp"
#include "../daily/string/PackedBinaryHamming.hpp"
#include "../daily/string/PrefixCoverIndex.hpp"
#include "../daily/string/PrefixSuffixPairs.hpp"
#include "../daily/string/RepeatedSubstringProfile.hpp"
#include <algorithm>
#include <cassert>
#include <cstddef>
#include <limits>
#include <map>
#include <numeric>
#include <optional>
#include <random>
#include <span>
#include <string>
#include <string_view>
#include <utility>
#include <vector>
using namespace eez::daily;

static std::string word(std::mt19937& g, unsigned n, unsigned k, unsigned base = 0) {
    std::string s(n, '\0');
    for (char& c : s) c = char(base + g() % k);
    return s;
}

static void covers(std::string_view s) {
    const PrefixCoverIndex index(s);
    std::vector<std::size_t> lengths;
    if (s.empty()) lengths.push_back(0);
    for (std::size_t k = 1; k <= s.size(); ++k) {
        std::vector<bool> used(s.size());
        std::vector<std::size_t> where;
        for (std::size_t i = 0; i + k <= s.size(); ++i) if (s.substr(i, k) == s.substr(0, k)) {
            where.push_back(i);
            for (std::size_t p = i; p < i + k; ++p) used[p] = true;
        }
        const bool good = std::all_of(used.begin(), used.end(), [](bool x) { return x; });
        if (good) lengths.push_back(k);
        assert(good == index.is_cover(k));
        assert(where == index.occurrences(k));
    }
    assert(std::equal(lengths.begin(), lengths.end(), index.cover_lengths().begin(), index.cover_lengths().end()));
    assert(index.shortest_cover() == lengths.front());
}

static std::size_t distance(std::string_view a, std::string_view b) {
    std::vector<std::vector<std::size_t>> dp(a.size() + 1, std::vector<std::size_t>(b.size() + 1));
    std::iota(dp[0].begin(), dp[0].end(), std::size_t{0});
    for (std::size_t i = 1; i <= a.size(); ++i) {
        dp[i][0] = i;
        for (std::size_t j = 1; j <= b.size(); ++j)
            dp[i][j] = std::min({dp[i - 1][j] + 1, dp[i][j - 1] + 1, dp[i - 1][j - 1] + (a[i-1] != b[j-1])});
    }
    return dp.back().back();
}

int main() {
    std::mt19937 g(6902328);
    for (unsigned n = 0; n <= 12; ++n)
        for (unsigned mask = 0; mask < (1u << n); ++mask) {
            std::string s(n, '\0');
            for (unsigned j = 0; j < n; ++j) s[j] = char(mask >> j & 1);
            covers(s);
        }
    for (int t = 0; t < 2300; ++t) {
        const auto s = word(g, g() % 44, g() % 6 + 1, t % 2 ? 247 : 0);
        covers(s);
        const RepeatedSubstringProfile index(s);
        std::map<std::string_view, std::size_t> freq;
        const std::string_view v(s);
        for (std::size_t i = 0; i < s.size(); ++i)
            for (std::size_t j = i + 1; j <= s.size(); ++j) ++freq[v.substr(i, j - i)];
        for (std::size_t k = 1; k <= s.size() + 1; ++k) {
            std::optional<std::string_view> chosen;
            for (const auto& [key, count] : freq)
                if (count >= k && (!chosen || key.size() > chosen->size())) chosen = key;
            const auto got = index.query(k);
            assert(got.has_value() == chosen.has_value());
            if (got) assert(v.substr(got->first, got->second - got->first) == *chosen);
        }
    }
    for (int t = 0; t < 3500; ++t) {
        std::vector<std::string> words(g() % 40);
        std::vector<std::string_view> view;
        const unsigned base = t % 2 ? 250 : 0;
        for (auto& w : words) { w = word(g, g() % 11, 4, base); view.emplace_back(w); }
        const auto got = prefix_suffix_pairs(view);
        for (std::size_t i = 0; i < words.size(); ++i) {
            std::size_t n = 0;
            std::optional<std::size_t> first;
            for (std::size_t j = 0; j < i; ++j)
                if (view[i].starts_with(view[j]) && view[i].ends_with(view[j])) {
                    if (!n) first = j;
                    ++n;
                }
            assert(got[i].count == n && got[i].earliest == first);
        }
        const ApproximateDictionary dict(view);
        const auto p = word(g, g() % 17, 4, base);
        for (auto cap : {std::size_t(g() % 8), std::size_t(g() % 3), std::numeric_limits<std::size_t>::max()}) {
            auto got = dict.within(p, cap);
            std::vector<std::pair<std::size_t, std::size_t>> expected, actual;
            for (std::size_t i = 0; i < words.size(); ++i) {
                const auto d = distance(view[i], p);
                if (d <= cap) expected.emplace_back(i, d);
            }
            std::sort(expected.begin(), expected.end(), [&](const auto& a, const auto& b) {
                return view[a.first] == view[b.first] ? a.first < b.first : view[a.first] < view[b.first];
            });
            for (auto [id, d] : got) actual.emplace_back(id, d);
            assert(actual == expected);
        }
    }
    for (int t = 0; t < 800; ++t) {
        auto a = word(g, g() % 400, 2, '0'), b = word(g, g() % 400, 2, '0');
        PackedBinaryHamming pa(a), pb(b);
        for (int rep = 0; rep < 109; ++rep) {
            auto& s = rep % 2 ? a : b;
            auto& x = rep % 2 ? pa : pb;
            if (!s.empty() && rep % 3 != 0) {
                const auto i = g() % s.size();
                if (rep % 11) { x.flip(i); s[i] = s[i] == '0' ? '1' : '0'; }
                else { s[i] = char('0' + g() % 2); x.set(i, s[i] == '1'); }
                assert(x.get(i) == (s[i] == '1'));
            }
            const auto& other = rep % 7 ? b : a;
            const auto& y = rep % 7 ? pb : pa;
            const auto l = g() % (a.size() + 1), r = g() % (other.size() + 1);
            const auto n = g() % (1 + std::min(a.size() - l, other.size() - r));
            std::vector<std::size_t> mismatch;
            for (std::size_t k = 0; k < n; ++k) if (a[l + k] != other[r + k]) mismatch.push_back(k);
            assert(pa.distance(l, y, r, n) == mismatch.size());
            assert(pa.mismatches(l, y, r, n) == mismatch);
            const auto first = pa.first_mismatch(l, y, r, n);
            assert(first.has_value() == !mismatch.empty());
            if (first) assert(*first == mismatch.front());
        }
    }
    {
        const std::string text(240000, 'a');
        const auto view = std::string_view(text);
        const PrefixCoverIndex covers(view);
        assert(covers.cover_lengths().size() == text.size() && covers.shortest_cover() == 1);
        const RepeatedSubstringProfile repeated(view);
        const auto answer = repeated.query(text.size() - 1);
        assert(answer && answer->second - answer->first == 2);
        const std::string_view words[]{view, view, view.substr(1)};
        const ApproximateDictionary dict(words);
        const auto got = dict.within(view, 1);
        assert(got.size() == 3 && got[0].id == 2 && got[0].distance == 1 && got[2].distance == 0);
        PackedBinaryHamming x(3000000, true), y(3000050);
        assert(x.distance(17, y, 37, 2999983) == 2999983);
        assert(x.first_mismatch(17, y, 37, 2999983) == 0);
    }
}
