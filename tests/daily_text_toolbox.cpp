#include "../daily/string/AffineGapAlignment.hpp"
#include "../daily/string/BurrowsWheelerTransform.hpp"
#include "../daily/string/ParameterizedMatching.hpp"
#include "../daily/string/ShortestCommonSuperstring.hpp"
#include "../daily/string/SubstringConcatenation.hpp"
#include <algorithm>
#include <cassert>
#include <cstdint>
#include <limits>
#include <random>
#include <span>
#include <string>
#include <string_view>
#include <vector>
using namespace eez::daily;

static std::string word(std::mt19937& g, unsigned n, unsigned alphabet, bool high = false) {
    std::string s(n, '\0');
    for (char& c : s) c = char((high ? 250 : 0) + g() % alphabet);
    return s;
}

static std::uint64_t alignment_oracle(std::string_view a, std::string_view b, AffineGapCosts c,
                                      AlignmentColumn prev = AlignmentColumn::pair) {
    using C = AlignmentColumn;
    if (a.empty() && b.empty()) return 0;
    std::uint64_t result = std::numeric_limits<std::uint64_t>::max();
    if (!a.empty() && !b.empty()) result = std::min(result,
        (a.front() == b.front() ? 0 : c.mismatch) + alignment_oracle(a.substr(1), b.substr(1), c, C::pair));
    if (!a.empty()) result = std::min(result, (prev == C::first_only ? c.extend : c.open) +
        alignment_oracle(a.substr(1), b, c, C::first_only));
    if (!b.empty()) result = std::min(result, (prev == C::second_only ? c.extend : c.open) +
        alignment_oracle(a, b.substr(1), c, C::second_only));
    return result;
}

static BurrowsWheelerTransform bwt_oracle(std::string_view s) {
    std::vector<std::vector<int>> rotations;
    std::vector<int> v;
    for (unsigned char c : s) v.push_back(c + 1);
    v.push_back(0);
    for (std::size_t i = 0; i < v.size(); ++i) {
        rotations.push_back(v);
        std::rotate(v.begin(), v.begin() + 1, v.end());
    }
    std::sort(rotations.begin(), rotations.end());
    BurrowsWheelerTransform result{{}, 0};
    for (std::size_t i = 0; i < rotations.size(); ++i)
        if (int p = rotations[i].back()) result.last.push_back(char(p - 1));
        else result.primary = i;
    return result;
}

static std::vector<std::size_t> match_oracle(std::string_view t, std::string_view p) {
    std::vector<std::size_t> out;
    if (p.size() > t.size()) return out;
    for (std::size_t k = 0; k <= t.size() - p.size(); ++k) {
        bool ok = true;
        for (std::size_t i = 0; i < p.size(); ++i)
            for (std::size_t j = 0; j < i; ++j)
                if ((p[i] == p[j]) != (t[k + i] == t[k + j])) ok = false;
        if (ok) out.push_back(k);
    }
    return out;
}

static bool contains_all(std::string_view s, std::span<const std::string_view> w) {
    return std::all_of(w.begin(), w.end(), [&](auto t) { return s.find(t) != s.npos; });
}

static std::size_t superstring_oracle(std::span<const std::string_view> w) {
    for (unsigned n = 0; n <= 12; ++n)
        for (unsigned mask = 0; mask < (1u << n); ++mask) {
            std::string s(n, '\0');
            for (unsigned i = 0; i < n; ++i) s[i] = (mask >> i) & 1;
            if (contains_all(s, w)) return n;
        }
    assert(false);
    return 0;
}

int main() {
    std::mt19937 g(118250);
    for (int t = 0; t < 1000; ++t) {
        const auto a = word(g, g() % 6, 4), b = word(g, g() % 6, 4);
        const AffineGapCosts c{g() % 11, g() % 11, g() % 11};
        const auto result = affine_gap_alignment(a, b, c);
        assert(result.cost == alignment_oracle(a, b, c));
        const auto score = affine_gap_alignment(a, b, c, false);
        assert(score.cost == result.cost && score.columns.empty());
        std::size_t i = 0, j = 0;
        std::uint64_t cost = 0;
        auto prev = AlignmentColumn::pair;
        for (auto col : result.columns) {
            if (col == AlignmentColumn::pair) {
                assert(i < a.size() && j < b.size());
                if (a[i++] != b[j++]) cost += c.mismatch;
            } else {
                if (col == AlignmentColumn::first_only) assert(i++ < a.size());
                else assert(j++ < b.size());
                cost += col == prev ? c.extend : c.open;
            }
            prev = col;
        }
        assert(i == a.size() && j == b.size() && cost == result.cost);
    }
    for (int t = 0; t < 2500; ++t) {
        const auto s = word(g, g() % 32, 6, t % 2 != 0);
        const auto a = burrows_wheeler_transform(s), b = bwt_oracle(s);
        assert(a.primary == b.primary && a.last == b.last);
        assert(inverse_burrows_wheeler(a) == s);
    }
    for (unsigned n = 0; n <= 9; ++n) {
        for (unsigned mask = 0; mask < (1u << n); ++mask) {
            std::string last(n, '\0');
            for (unsigned i = 0; i < n; ++i) last[i] = char(mask >> i & 1);
            for (unsigned row = 0; row <= n; ++row) {
                try {
                    const auto inv = inverse_burrows_wheeler({last, row});
                    const auto r = burrows_wheeler_transform(inv);
                    assert(r.primary == row && r.last == last);
                } catch (const std::invalid_argument&) {}
            }
        }
    }
    for (int size = 0; size <= 9; ++size)
        for (unsigned mask = 0; mask < (1u << size); ++mask) {
            std::string s(size, '\0');
            for (int i = 0; i < size; ++i) s[i] = char(mask >> i & 1);
            for (unsigned n = 0; n <= 5; ++n) for (unsigned m = 0; m < (1u << n); ++m) {
                std::string p(n, '\0');
                for (unsigned i = 0; i < n; ++i) p[i] = char(254 + (m >> i & 1));
                assert(parameterized_occurrences(s, p) == match_oracle(s, p));
            }
        }
    for (int t = 0; t < 6500; ++t) {
        const auto s = word(g, g() % 51, 5, t % 2 != 0), p = word(g, g() % 15, 5, t % 2 == 0);
        const auto expected = match_oracle(s, p);
        assert(parameterized_occurrences(s, p) == expected);
        std::vector<int> v(s.begin(), s.end());
        std::vector<long long> z(p.begin(), p.end());
        assert(parameterized_occurrences(std::span(v), std::span(z)) == expected);
    }
    for (int t = 0; t < 800; ++t) {
        std::vector<std::string> words(g() % 5);
        std::vector<std::string_view> views;
        for (auto& s : words) s = word(g, g() % 4, 2);
        for (const auto& s : words) views.push_back(s);
        const auto answer = shortest_common_superstring(views);
        assert(contains_all(answer, views) && answer.size() == superstring_oracle(views));
    }
    for (int t = 0; t < 3000; ++t) {
        const auto s = word(g, g() % 75, 4, t % 2 != 0);
        const auto pieces = [&](std::vector<SubstringConcatenation::Interval>& xs) {
            std::string out;
            for (auto& [l, r] : xs) {
                l = int(g() % (s.size() + 1)); r = int(g() % (s.size() + 1));
                if (l > r) std::swap(l, r);
                out.append(s, l, r - l);
            }
            return out;
        };
        std::vector<SubstringConcatenation::Interval> l(g() % 12), r(g() % 12);
        const auto a = pieces(l), b = pieces(r);
        const auto same = std::mismatch(a.begin(), a.end(), b.begin(), b.end());
        const auto lcp = std::size_t(same.first - a.begin());
        for (bool descending : {false, true}) {
            const SubstringConcatenation index(s, descending);
            const int expected = (same.first != a.end() && same.second != b.end())
                ? ((static_cast<unsigned char>(*same.first) > static_cast<unsigned char>(*same.second)) ? 1 : -1)
                    * (descending ? -1 : 1)
                : (a.size() > b.size()) - (a.size() < b.size());
            const auto answer = index.compare(l, r);
            assert(answer.lcp == lcp && answer.order == expected);
        }
    }
    {
        const std::string s(300000, char(255));
        const auto result = burrows_wheeler_transform(s);
        assert(result.primary == s.size() && result.last == s);
        assert(inverse_burrows_wheeler(result) == s);
        assert(parameterized_occurrences(s, std::string(1000, char(0))).size() == 299001);
        const SubstringConcatenation index(s);
        std::vector<SubstringConcatenation::Interval> long_list(10000, {0, int(s.size())});
        const auto long_output = index.compare(long_list, long_list);
        assert(long_output.lcp == 10000 * s.size() && long_output.order == 0);
    }
    {
        bool bad = false;
        try { (void)inverse_burrows_wheeler({"aaa", 0}); }
        catch (const std::invalid_argument&) { bad = true; }
        assert(bad);
        bad = false;
        try { (void)affine_gap_alignment("a", "b", {0, std::numeric_limits<std::uint64_t>::max(), 0}); }
        catch (const std::length_error&) { bad = true; }
        assert(bad);
    }
}
