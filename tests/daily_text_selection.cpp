#include "../daily/string/DictionarySegmentation.hpp"
#include "../daily/string/DynamicParentheses.hpp"
#include "../daily/string/LexicographicQuotaSubsequence.hpp"
#include "../daily/string/MinimumSubsequenceWindow.hpp"
#include <algorithm>
#include <array>
#include <cassert>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <optional>
#include <random>
#include <set>
#include <string>
#include <string_view>
#include <utility>
#include <vector>
using namespace eez::daily;

static std::string word(std::mt19937& rng, unsigned n, unsigned alphabet, unsigned offset = 0) {
    std::string out(n, char(offset));
    for (auto& c : out) c = char(offset + rng() % alphabet);
    return out;
}

static std::optional<std::pair<std::size_t, std::size_t>> min_window_oracle(std::string_view text,
                                                                           std::string_view pat) {
    for (std::size_t len = pat.size(); len <= text.size(); ++len)
        for (std::size_t l = 0; l + len <= text.size(); ++l) {
            std::size_t m = 0;
            for (std::size_t i = l; i < l + len && m < pat.size(); ++i) m += text[i] == pat[m];
            if (m == pat.size()) return std::pair{l, l + len};
        }
    return std::nullopt;
}

static std::uint64_t add_mod_oracle(std::uint64_t a, std::uint64_t b, std::uint64_t mod) {
    const auto x = a + b;
    if (x < a) { // one carry; evaluate 2^64 + x - mod without a wide type.
        return x + (std::numeric_limits<std::uint64_t>::max() - mod) + 1;
    }
    return x % mod;
}

int main() {
    std::mt19937 g(5663742);
    for (int t = 0; t < 730; ++t) {
        auto s = word(g, g() % 83, 2, '(');
        DynamicParentheses index(s);
        for (int k = 0; k < 170; ++k) {
            if (!s.empty() && g() % 3 == 0) {
                const auto pos = g() % s.size();
                if (g() % 2) {
                    index.flip(pos);
                    s[pos] = s[pos] == '(' ? ')' : '(';
                } else {
                    s[pos] = char('(' + g() % 2);
                    index.set(pos, s[pos]);
                }
                assert(index.get(pos) == s[pos]);
            }
            auto l = g() % (s.size() + 1), r = g() % (s.size() + 1);
            if (l > r) std::swap(l, r);
            std::size_t open = 0, close = 0;
            std::optional<std::size_t> first;
            for (auto i = l; i < r; ++i)
                if (s[i] == '(') ++open;
                else if (open) --open;
                else { ++close; if (!first) first = i; }
            const auto got = index.query(l, r);
            assert(got.unmatched_open == open && got.unmatched_close == close);
            assert(got.balanced() == (!open && !close));
            assert(index.first_unmatched_close(l, r) == first);
            if (s.empty()) continue;
            const auto i = g() % s.size();
            std::vector<std::size_t> stack;
            std::optional<std::size_t> match;
            for (std::size_t j = 0; j < s.size(); ++j)
                if (s[j] == '(') stack.push_back(j);
                else if (!stack.empty()) {
                    if (j == i) match = stack.back();
                    if (stack.back() == i) match = j;
                    stack.pop_back();
                }
            assert(index.match(i) == match);
        }
    }
    for (int t = 0; t < 4800; ++t) {
        const auto s = word(g, g() % 13, 5);
        std::vector<std::pair<char, std::size_t>> q;
        std::array<std::size_t, 5> need{};
        for (int j = 0; j < 7; ++j) {
            const char c = char(g() % 5);
            const auto k = g() % 3;
            q.emplace_back(c, k);
            need[static_cast<unsigned char>(c)] += k;
        }
        for (bool descending : {false, true}) {
            const auto cmp = [=](char x, char y) { return descending ? x > y : x < y; };
            std::optional<std::string> best;
            for (unsigned mask = 0; mask < (1u << s.size()); ++mask) {
                std::string word;
                std::array<std::size_t, 5> used{};
                for (std::size_t k = 0; k < s.size(); ++k) if (mask >> k & 1) {
                    ++used[static_cast<unsigned char>(s[k])];
                    word.push_back(s[k]);
                }
                if (used == need && (!best || std::lexicographical_compare(word.begin(), word.end(),
                                                                          best->begin(), best->end(), cmp)))
                    best = word;
            }
            const auto got = lexicographic_quota_subsequence<char>(s, q, cmp);
            assert(got.has_value() == best.has_value());
            if (got) {
                std::string w;
                for (auto j : *got) { assert(j < s.size()); w.push_back(s[j]); }
                assert(w == *best && std::is_sorted(got->begin(), got->end()));
            }
        }
    }
    for (int t = 0; t < 16000; ++t) {
        const unsigned offset = t % 2 ? 250 : 0;
        const auto s = word(g, g() % 44, 4, offset);
        const auto p = word(g, g() % 15, 4, offset);
        assert(MinimumSubsequenceWindow(p).query(s) == min_window_oracle(s, p));
    }
    for (int t = 0; t < 2500; ++t) {
        std::vector<std::string> words(g() % 15);
        std::vector<std::string_view> view;
        for (auto& w : words) { w = word(g, 1 + g() % 5, 4, 250); view.emplace_back(w); }
        const auto s = word(g, g() % 65, 4, 250);
        const auto mod = t % 5 == 0 ? std::numeric_limits<std::uint64_t>::max() : 1 + g() % 8;
        const ByteDictionarySegmentation dict(view);
        const auto got = dict.analyze(s, mod);
        constexpr auto inf = ByteDictionarySegmentation::unreachable;
        std::vector<std::size_t> best(s.size() + 1, inf);
        std::vector<std::uint64_t> ways(s.size() + 1);
        best[0] = 0;
        ways[0] = 1 % mod;
        std::set<std::string_view> distinct(view.begin(), view.end());
        for (std::size_t r = 1; r <= s.size(); ++r)
            for (auto w : distinct) if (r >= w.size() && s.substr(r - w.size(), w.size()) == w) {
                const auto l = r - w.size();
                if (best[l] == inf) continue;
                best[r] = std::min(best[r], best[l] + 1);
                ways[r] = add_mod_oracle(ways[r], ways[l], mod);
            }
        assert(got.min_words == best && got.ways == ways);
        for (std::size_t r = 0; r <= s.size(); ++r) {
            const auto w = got.decomposition(r);
            assert(w.has_value() == (best[r] != inf));
            if (w) {
                std::size_t at = 0;
                assert(w->size() == best[r]);
                for (const auto& piece : *w) {
                    assert(piece.begin == at && piece.word < words.size());
                    assert(s.substr(at, piece.end - at) == words[piece.word]);
                    at = piece.end;
                }
                assert(at == r);
            }
        }
    }
    {
        const std::string_view words[] = {"a", "aa", "a"};
        const DictionarySegmentation dict(words);
        constexpr auto mod = std::numeric_limits<std::uint64_t>::max() - 42;
        constexpr std::size_t n = 300000;
        const std::string s(n, 'a');
        const auto out = dict.analyze(s, mod);
        std::uint64_t a = 1, b = 1;
        for (std::size_t i = 2; i <= n; ++i) { auto c = add_mod_oracle(a, b, mod); a = b; b = c; }
        assert(out.ways.back() == b && out.min_words.back() == n / 2);
        const auto match = MinimumSubsequenceWindow(std::string(9000, 'a')).query(s);
        assert(match && match->first == 0 && match->second == 9000);
        const DynamicParentheses ix(std::string(n / 2, '(') + std::string(n / 2, ')'));
        assert(ix.query(0, n).balanced() && ix.match(0) == n - 1 && ix.match(n - 1) == 0);
    }
}
