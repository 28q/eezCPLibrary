#include "../daily/string/DistinctSubstringIndex.hpp"
#include "../daily/string/LZFactorization.hpp"
#include "../daily/string/MultiStringCommonSubstring.hpp"
#include "../daily/string/PalindromeRangeIndex.hpp"
#include "../daily/string/UniqueSubstringIndex.hpp"
#include <algorithm>
#include <cassert>
#include <bit>
#include <functional>
#include <cstddef>
#include <cstdint>
#include <map>
#include <random>
#include <span>
#include <string>
#include <string_view>
#include <utility>
#include <vector>

using namespace eez::daily;
using namespace std::literals;

void check_lz(const std::string& s) {
    const int n = static_cast<int>(s.size());
    const LZFactorization index(s);
    for (bool overlap : {false, true}) {
        std::vector<int> expect(n);
        for (int i = 0; i < n; ++i) {
            for (int j = 0; j < i; ++j) {
                int k = 0;
                while (i + k < n && (overlap || j + k < i) && s[i + k] == s[j + k]) ++k;
                expect[i] = std::max(expect[i], k);
            }
            const auto [j, d] = index.previous(i, overlap);
            assert(d == expect[i]);
            if (!d) assert(j == -1);
            else {
                assert(0 <= j && j < i && (overlap || j + d <= i));
                assert(s.compare(i, d, s, j, d) == 0);
            }
        }
        std::string decoded;
        for (const auto [start, len, q] : index.phrases(overlap)) {
            assert(start == static_cast<int>(decoded.size()));
            if (q < 0) {
                assert(len == 1 && expect[start] == 0);
                decoded.push_back(s[start]);
            } else {
                assert(q < start && (overlap || q + len <= start) && len == expect[start]);
                for (int k = 0; k < len; ++k) decoded.push_back(decoded.at(q + k));
            }
        }
        assert(decoded == s);
    }
}

void check_unique_and_distinct(const std::string& s) {
    const int n = static_cast<int>(s.size());
    std::map<std::string, int> counts;
    for (int l = 0; l < n; ++l)
        for (int r = l + 1; r <= n; ++r) ++counts[s.substr(l, r - l)];
    const DistinctSubstringIndex asc(s), desc(s, true);
    assert(asc.count() == counts.size() && desc.count() == counts.size());
    assert(!asc.kth(counts.size()) && !desc.kth(counts.size()));
    std::vector<std::uint64_t> by_length(n + 1);
    std::vector<std::string> sorted;
    for (const auto& [word, f] : counts) {
        (void)f;
        ++by_length[word.size()];
        sorted.push_back(word);
    }
    assert(asc.counts_by_length() == by_length && desc.counts_by_length() == by_length);
    auto check_index = [&](const auto& index, const auto& cmp) {
        std::sort(sorted.begin(), sorted.end(), cmp);
        for (std::size_t i = 0; i < sorted.size(); ++i) {
            const auto [l, r] = *index.kth(i);
            assert(s.substr(l, r - l) == sorted[i]);
        }
        for (int l = 0; l < n; ++l) {
            for (int r = l + 1; r <= n; ++r) {
                const auto word = s.substr(l, r - l);
                const auto want = std::lower_bound(sorted.begin(), sorted.end(), word, cmp) - sorted.begin();
                assert(index.rank(l, r) == static_cast<std::uint64_t>(want));
            }
        }
    };
    check_index(asc, std::less<std::string>{});
    check_index(desc, [](const auto& a, const auto& b) {
        return std::lexicographical_compare(a.begin(), a.end(), b.begin(), b.end(), std::greater<char>{});
    });

    const UniqueSubstringIndex uniq(s);
    for (int l = 0; l < n; ++l) {
        int len = 0;
        for (int size = 1; size <= n - l; ++size)
            if (counts.at(s.substr(l, size)) == 1) { len = size; break; }
        assert(uniq.shortest_length_at(l).value_or(0) == len);
        for (int r = l + 1; r <= n; ++r) {
            std::pair<int, int> best{0, n};
            for (int a = 0; a <= l; ++a) {
                for (int b = r; b <= n; ++b) {
                    if (counts.at(s.substr(a, b - a)) == 1 &&
                        (b - a < best.second - best.first || (b - a == best.second - best.first && a < best.first)))
                        best = {a, b};
                }
            }
            assert(uniq.shortest_cover(l, r) == best);
        }
    }
}

void check_palindrome(const std::string& s) {
    const PalindromeRangeIndex index(s);
    const int n = static_cast<int>(s.size());
    for (int l = 0; l <= n; ++l) {
        for (int r = l; r <= n; ++r) {
            std::pair<int, int> best[2]{{l, l}, {l, l}};
            for (int a = l; a < r; ++a) {
                for (int b = a + 1; b <= r; ++b) {
                    const auto v = std::string_view(s).substr(a, b - a);
                    if (!std::equal(v.begin(), v.end(), v.rbegin())) continue;
                    auto& x = best[(b - a) % 2];
                    if (b - a > x.second - x.first) x = {a, b};
                }
            }
            assert(index.longest_even(l, r) == best[0] && index.longest_odd(l, r) == best[1]);
            const auto win = best[0].second - best[0].first > best[1].second - best[1].first ? best[0] : best[1];
            assert(index.longest(l, r) == win);
        }
    }
}

void check_multi() {
    std::mt19937 rng(16374958);
    for (int t = 0; t < 3000; ++t) {
        const int q = 1 + rng() % 7;
        std::vector<std::string> words(q);
        std::map<std::string, unsigned> mask;
        for (int id = 0; id < q; ++id) {
            auto& s = words[id];
            s.resize(rng() % 11);
            for (auto& c : s) c = static_cast<char>(rng() % 4 == 0 ? 255 : rng() % 3);
            if (id && t % 4 == 0) s = words[0];
            for (std::size_t i = 0; i < s.size(); ++i)
                for (std::size_t j = i + 1; j <= s.size(); ++j) mask[s.substr(i, j - i)] |= 1U << id;
        }
        for (int k = 1; k <= q; ++k) {
            int len = 0;
            for (const auto& [w, m] : mask) if (std::popcount(m) >= k) len = std::max(len, static_cast<int>(w.size()));
            const auto [id, start, got] = longest_shared_substring(words, k);
            assert(got == len && id >= 0 && id < q && start >= 0 && start + got <= static_cast<int>(words[id].size()));
            if (got) assert(std::popcount(mask.at(words[id].substr(start, got))) >= k);
        }
    }
    const std::vector<std::string> long_words{std::string(30000, 'x'), std::string(40000, 'x'), std::string(50000, 'y')};
    assert(longest_shared_substring(long_words, 2).length == 30000);
    assert(longest_shared_substring(long_words, 3).length == 0);
}

int main() {
    for (int n = 0, nwords = 1; n <= 7; ++n, nwords *= 3) {
        for (int x = 0; x < nwords; ++x) {
            std::string s(n, 'a');
            int t = x;
            for (auto& c : s) { c += t % 3; t /= 3; }
            check_lz(s);
            check_unique_and_distinct(s);
            check_palindrome(s);
        }
    }
    check_multi();
    const std::vector<int> s{9, -3, 9, -3, 9};
    const LZFactorization lz{std::span(s)};
    const DistinctSubstringIndex index{std::span(s)};
    const UniqueSubstringIndex uniq{std::span(s)};
    const PalindromeRangeIndex pal(s);
    assert(lz.previous(2).length == 3 && lz.previous(2, false).length == 2);
    assert(index.count() == 9 && uniq.shortest_cover(2, 3).second - uniq.shortest_cover(2, 3).first == 3);
    assert((pal.longest(1, 5) == std::pair{1, 4}));

    constexpr int n = 200000;
    const std::string same(n, 'x');
    const LZFactorization copies(same);
    const UniqueSubstringIndex one(same);
    const DistinctSubstringIndex distinct(same);
    const PalindromeRangeIndex ranges(same);
    assert(distinct.count() == n && copies.previous(1).length == n - 1);
    for (int i = 1; i < n; i += 1001) {
        assert(copies.previous(i, false).length == std::min(i, n - i));
        assert((one.shortest_cover(i, i + 1) == std::pair{0, n}));
        assert((ranges.longest(i, n) == std::pair{i, n}));
    }
}
