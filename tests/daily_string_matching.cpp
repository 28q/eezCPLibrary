#include "../daily/string/AhoCorasick.hpp"
#include "../daily/string/HammingMatching.hpp"
#include "../daily/string/LexicographicSubsequence.hpp"
#include "../daily/string/StringSetLCP.hpp"
#include "../daily/string/WildcardMatching.hpp"
#include <algorithm>
#include <cassert>
#include <cstddef>
#include <cstdint>
#include <functional>
#include <numeric>
#include <random>
#include <span>
#include <string>
#include <tuple>
#include <vector>

using namespace eez::daily;

struct ByteAlphabet { int operator()(char c) const { return static_cast<unsigned char>(c); } };

void check_aho(std::mt19937& rng) {
    using Match = std::tuple<std::size_t, std::size_t, std::size_t>;
    for (int t = 0; t < 4000; ++t) {
        std::vector<std::string> p(rng() % 24);
        for (auto& w : p) {
            w.resize(rng() % 8);
            for (auto& c : w) c = 'a' + rng() % 4;
        }
        std::string s(rng() % 55, 'a');
        for (auto& c : s) c = 'a' + rng() % 4;
        const AhoCorasick<> ac(p);
        std::vector<Match> expected, found;
        std::vector<std::size_t> counts(p.size());
        for (std::size_t end = 0; end <= s.size(); ++end)
            for (std::size_t id = 0; id < p.size(); ++id)
                if (end >= p[id].size() && s.compare(end - p[id].size(), p[id].size(), p[id]) == 0) {
                    expected.emplace_back(id, end - p[id].size(), end);
                    ++counts[id];
                }
        ac.for_each_match(s, [&](auto i, auto l, auto r) { found.emplace_back(i, l, r); });
        std::sort(expected.begin(), expected.end());
        std::sort(found.begin(), found.end());
        assert(found == expected && ac.occurrence_counts(s) == counts);
        for (std::size_t id = 0; id < p.size(); ++id) {
            int state = 0;
            for (char c : p[id]) state = ac.advance(state, c);
            assert(state == ac.terminal_state(id));
        }
    }
    const std::string data{"a\0\xff\0", 4};
    const AhoCorasick<256, ByteAlphabet> ac(std::vector<std::string>{data.substr(1, 1), data.substr(2, 2), ""});
    assert((ac.occurrence_counts(data) == std::vector<std::size_t>{2, 1, 5}));
    std::vector<std::string> p;
    for (std::size_t len = 0; len < 1000; ++len) p.emplace_back(len, 'a');
    const AhoCorasick<> long_ac(p);
    const auto all = long_ac.occurrence_counts(std::string(100000, 'a'));
    for (std::size_t id = 0; id < all.size(); ++id) assert(all[id] == 100001 - id);
}

void check_wildcard(std::mt19937& rng) {
    const auto marker = static_cast<char>(255);
    for (int t = 0; t < 2500; ++t) {
        const std::size_t n = rng() % 181, m = rng() % 152;
        std::string s(n, 0), p(m, 0);
        const int alphabet = t % 3 == 0 ? 256 : 6;
        for (char& c : s) c = rng() % 4 ? static_cast<char>(rng() % alphabet) : marker;
        for (char& c : p) c = rng() % 4 ? static_cast<char>(rng() % alphabet) : marker;
        if (n >= m && t % 2 == 0) {
            const auto at = rng() % (n - m + 1);
            for (std::size_t i = 0; i < m; ++i) if (p[i] != marker && rng() % 3) s[at + i] = p[i];
        }
        for (const auto side : {WildcardSide::both, WildcardSide::pattern_only}) {
            const auto got = wildcard_matches(s, p, marker, side);
            assert(got.size() == (n < m ? 0 : n - m + 1));
            for (std::size_t i = 0; i < got.size(); ++i) {
                bool ok = true;
                for (std::size_t j = 0; j < m; ++j)
                    ok &= p[j] == marker || (side == WildcardSide::both && s[i + j] == marker) || s[i + j] == p[j];
                assert(got[i] == ok);
            }
        }
    }
    // Unsplit squared-difference score is exactly the NTT modulus at position 0.
    std::string alphabet;
    for (int c = 0; c < 255; ++c) alphabet += static_cast<char>(c);
    const auto prem = 998244353U % (254U * 254U);
    const auto pquo = 998244353U / (254U * 254U);
    const std::string p = alphabet + std::string(pquo, static_cast<char>(254)) + std::string(prem, '\1');
    const std::string s = alphabet + std::string(pquo + prem, '\0') + p;
    const auto got = wildcard_matches(s, p, marker);
    assert(!got.front() && got.back());
}

void check_lcp(std::mt19937& rng) {
    for (int t = 0; t < 1200; ++t) {
        std::vector<std::vector<int>> s(rng() % 32);
        for (auto& w : s) {
            w.resize(rng() % 13);
            for (auto& x : w) x = static_cast<int>(rng() % 5) - 2;
        }
        if (s.size() >= 4) { s[1] = s[0]; s[3] = s[2]; }
        const auto cmp = std::greater<int>{};
        const StringSetLCP index(s, cmp);
        std::vector<int> order(s.size());
        std::iota(order.begin(), order.end(), 0);
        std::stable_sort(order.begin(), order.end(), [&](int a, int b) {
            return std::lexicographical_compare(s[a].begin(), s[a].end(), s[b].begin(), s[b].end(), cmp);
        });
        assert(index.size() == static_cast<int>(s.size()) && index.order() == order);
        for (int a = 0; a < index.size(); ++a) {
            assert(order[index.rank(a)] == a);
            for (int b = 0; b < index.size(); ++b) {
                const auto it = std::mismatch(s[a].begin(), s[a].end(), s[b].begin(), s[b].end());
                assert(index.lcp(a, b) == static_cast<std::size_t>(it.first - s[a].begin()));
            }
            for (std::size_t k = 0; k <= s[a].size(); ++k) {
                const auto [l, r] = index.prefix_rank_range(a, k);
                for (int x = 0; x < index.size(); ++x) {
                    const auto& w = s[order[x]];
                    const bool expected = w.size() >= k && std::equal(s[a].begin(), s[a].begin() + k, w.begin());
                    assert((l <= x && x < r) == expected);
                }
            }
        }
    }
}

void check_lex() {
    for (std::size_t n = 0, nwords = 1; n <= 6; ++n, nwords *= 3) {
        for (std::size_t code = 0; code < nwords; ++code) {
            std::vector<int> s(n);
            auto x = code;
            for (auto& v : s) { v = static_cast<int>(x % 3); x /= 3; }
            const auto check = [&](auto less) {
                const LexicographicSubsequenceIndex index(s, less);
                const auto value_less = [&](const auto& a, const auto& b) {
                    return std::lexicographical_compare(a.begin(), a.end(), b.begin(), b.end(), less);
                };
                for (std::size_t l = 0; l <= n; ++l) {
                    for (std::size_t r = l; r <= n; ++r) {
                        std::vector<std::vector<int>> best_positions(r - l + 1), best_values(r - l + 1);
                        for (std::size_t mask = 1; mask < (1U << (r - l)); ++mask) {
                            std::vector<int> pos, values;
                            for (std::size_t i = l; i < r; ++i) if ((mask >> (i - l)) & 1U) {
                                pos.push_back(static_cast<int>(i));
                                values.push_back(s[i]);
                            }
                            const auto k = pos.size();
                            if (best_positions[k].empty() || value_less(values, best_values[k]) ||
                                (values == best_values[k] && pos < best_positions[k])) {
                                best_positions[k] = std::move(pos);
                                best_values[k] = std::move(values);
                            }
                        }
                        for (std::size_t k = 0; k <= r - l; ++k) {
                            assert(index.choose(l, r, k) == best_positions[k]);
                            if (l == 0 && r == n) {
                                const std::vector<std::size_t> want(best_positions[k].begin(), best_positions[k].end());
                                assert(lexicographic_subsequence_indices(s, k, less) == want);
                            }
                        }
                        assert(!index.choose(l, r, r - l + 1));
                    }
                }
            };
            check(std::less<int>{}); check(std::greater<int>{});
        }
    }
}

void check_hamming(std::mt19937& rng) {
    for (int t = 0; t < 2000; ++t) {
        std::string s(rng() % 50, 'a'), p(rng() % 35, 'a');
        for (char& c : s) c = static_cast<char>(rng() % 3);
        for (char& c : p) c = static_cast<char>(rng() % 3);
        const HammingIndex index(s);
        for (int q = 0; q < 30; ++q) {
            const auto a = rng() % (s.size() + 1), b = rng() % (s.size() + 1);
            const auto len = rng() % (s.size() + 1 - std::max(a, b));
            const auto cap = rng() % (len + 1);
            std::vector<int> want;
            for (std::size_t k = 0; k < len; ++k) if (s[a + k] != s[b + k]) want.push_back(k);
            const auto positions = index.mismatch_positions(a, b, len, cap);
            const auto distance = index.distance_at_most(a, b, len, cap);
            if (want.size() > cap) assert(!positions && !distance);
            else assert(positions == want && distance == static_cast<int>(want.size()));
        }
        const auto limit = rng() % (p.size() + 1);
        std::vector<int> want;
        for (std::size_t i = 0; i + p.size() <= s.size(); ++i) {
            std::size_t diff = 0;
            for (std::size_t j = 0; j < p.size(); ++j) diff += s[i + j] != p[j];
            if (diff <= limit) want.push_back(i);
        }
        assert(hamming_matches(s, p, limit) == want);
    }
    const std::vector<int> s(100001, -7);
    const HammingIndex index{std::span(s)};
    assert(index.distance_at_most(0, 1, 100000, 0) == 0);
}

int main() {
    std::mt19937 rng(0x57482164);
    check_aho(rng);
    check_wildcard(rng);
    check_lcp(rng);
    check_lex();
    check_hamming(rng);
}
