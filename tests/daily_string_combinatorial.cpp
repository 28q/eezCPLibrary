#include "../daily/algorithm/MultisetPermutation.hpp"
#include "../daily/string/EditDistance.hpp"
#include "../daily/string/LyndonFactorization.hpp"
#include "../daily/string/PrefixTrie.hpp"
#include "../daily/string/SubsequenceIndex.hpp"
#include <algorithm>
#include <array>
#include <cassert>
#include <cstddef>
#include <cstdint>
#include <deque>
#include <limits>
#include <map>
#include <numeric>
#include <optional>
#include <random>
#include <set>
#include <string>
#include <string_view>
#include <vector>

using namespace eez::daily;
using namespace std::literals;

void words(std::vector<std::string>& out, std::size_t max, std::string_view alphabet, std::string s = {}) {
    out.push_back(s);
    if (s.size() == max) return;
    for (auto c : alphabet) words(out, max, alphabet, s + c);
}

void check_lyndon() {
    std::vector<std::string> all;
    words(all, 8, "abc"sv);
    for (const auto& s : all) {
        auto check = [&](auto less) {
            const auto n = s.size();
            auto lt = [&](std::string_view a, std::string_view b) {
                return std::lexicographical_compare(a.begin(), a.end(), b.begin(), b.end(), less);
            };
            const auto cuts = lyndon_factor_boundaries(s, less);
            assert(cuts.front() == 0 && cuts.back() == n);
            std::string_view prev;
            for (std::size_t i = 1; i < cuts.size(); ++i) {
                assert(cuts[i - 1] < cuts[i]);
                const auto w = std::string_view(s).substr(cuts[i - 1], cuts[i] - cuts[i - 1]);
                for (std::size_t p = 1; p < w.size(); ++p) assert(lt(w, w.substr(p)));
                if (i > 1) assert(!lt(prev, w));
                prev = w;
            }
            const auto got = minimal_cyclic_rotation(s, less);
            std::size_t best = 0, period = n;
            const auto doubled = s + s;
            const auto view = std::string_view(doubled);
            for (std::size_t p = 1; p < n; ++p) {
                if (lt(view.substr(p, n), view.substr(best, n))) best = p;
                if (period == n && view.substr(p, n) == view.substr(0, n)) period = p;
            }
            assert(got.start == best && got.period == period);
        };
        check(std::less<char>{});
        check(std::greater<char>{});
    }
    const std::string same(500000, 'x');
    const auto got = minimal_cyclic_rotation(same);
    assert(got.start == 0 && got.period == 1);
    assert(lyndon_factor_boundaries(same).size() == same.size() + 1);
}

void check_trie() {
    std::vector<std::string> all;
    words(all, 7, "abc"sv);
    PrefixTrie trie;
    std::multiset<std::string> ref;
    std::mt19937 rng(66341927);
    for (int t = 0; t < 18000; ++t) {
        const auto& word = all[rng() % all.size()];
        if (rng() % 3 == 0) { trie.insert(word); ref.insert(word); }
        else {
            const auto it = ref.find(word);
            assert(trie.erase(word) == (it != ref.end()));
            if (it != ref.end()) ref.erase(it);
        }
        const auto& p = all[rng() % all.size()];
        std::size_t count = 0;
        std::optional<std::size_t> longest;
        for (const auto& x : ref) {
            count += x.starts_with(p);
            if (p.starts_with(x) && (!longest || x.size() > *longest)) longest = x.size();
        }
        assert(trie.size() == ref.size() && trie.count(p) == ref.count(p));
        assert(trie.count_prefix(p) == count && trie.longest_prefix_length(p) == longest);
        assert(trie.order_of_key(p) == static_cast<std::size_t>(std::distance(ref.begin(), ref.lower_bound(p))));
        assert(!trie.kth(trie.size()));
        if (!ref.empty()) {
            const auto k = rng() % ref.size();
            const auto got = trie.kth(k);
            const auto& want = *std::next(ref.begin(), k);
            assert(got && std::string(got->begin(), got->end()) == want);
        }
    }
    PrefixTrie<int, std::greater<int>> rev;
    rev.insert(std::vector{1, 2});
    rev.insert(std::vector{1});
    rev.insert(std::vector{2});
    rev.insert(std::vector<int>{});
    assert(rev.count_prefix(std::vector{1}) == 2);
    assert((rev.kth(0) == std::vector<int>{}));
    assert((rev.kth(1) == std::vector{2}));
    assert((rev.kth(2) == std::vector{1}));
    assert((rev.kth(3) == std::vector{1, 2}));
    PrefixTrie large;
    for (char c : "ab"sv) {
        const std::string s(200000, c);
        large.insert(s);
        assert(large.kth(0)->size() == s.size() && large.erase(s));
        assert(!large.kth(0) && !large.longest_prefix_length(s));
    }
}

void check_subsequence() {
    std::vector<std::string> texts, patterns;
    words(texts, 7, "ab"sv);
    words(patterns, 4, "abc"sv);
    for (const auto& s : texts) {
        const SubsequenceIndex index(s);
        for (std::size_t d = 0; d <= s.size(); ++d) {
            for (char c : "abc"sv) {
                const auto p = s.find(c, d);
                const auto q = d ? s.rfind(c, d - 1) : std::string::npos;
                assert(index.next(d, c) == (p == std::string::npos ? std::nullopt : std::optional{p}));
                assert(index.prev(d, c) == (q == std::string::npos ? std::nullopt : std::optional{q}));
            }
        }
        for (std::size_t l = 0; l <= s.size(); ++l) {
            for (std::size_t r = l; r <= s.size(); ++r) {
                using V = std::vector<std::size_t>;
                std::map<std::string, std::pair<V, V>> extrema;
                for (std::size_t mask = 0; mask < (1U << (r - l)); ++mask) {
                    V pos;
                    std::string sub;
                    for (std::size_t i = l; i < r; ++i) if ((mask >> (i - l)) & 1U) {
                        pos.push_back(i);
                        sub += s[i];
                    }
                    auto [it, inserted] = extrema.try_emplace(sub, pos, pos);
                    if (!inserted) {
                        it->second.first = std::min(it->second.first, pos);
                        it->second.second = std::max(it->second.second, pos);
                    }
                }
                for (const auto& p : patterns) {
                    const auto it = extrema.find(p);
                    const auto a = index.earliest(p, l, r), b = index.latest(p, l, r);
                    if (it == extrema.end()) assert(!a && !b);
                    else assert(a == it->second.first && b == it->second.second);
                }
            }
        }
    }
    const SubsequenceIndex i(std::vector{-10, 20, -10, 20}, std::greater<int>{});
    assert((i.latest(std::vector{-10, 20}, 1, 4) == std::vector<std::size_t>{2,3}));
}

void check_edit() {
    std::vector<std::string> all;
    words(all, 5, "ab"sv);
    for (const auto& a : all) {
        // BFS in the explicit graph of short words, one edge per single edit.
        std::map<std::string, std::size_t> d{{a, 0}};
        std::deque<std::string> q{a};
        while (!q.empty()) {
            const auto x = q.front();
            q.pop_front();
            const auto push = [&](std::string y) {
                if (d.emplace(y, d.at(x) + 1).second) q.push_back(std::move(y));
            };
            for (std::size_t i = 0; i < x.size(); ++i) {
                auto y = x;
                y[i] = y[i] == 'a' ? 'b' : 'a';
                push(std::move(y));
                push(x.substr(0, i) + x.substr(i + 1));
            }
            if (x.size() < 5) {
                for (std::size_t i = 0; i <= x.size(); ++i)
                    for (char c : "ab"sv) push(x.substr(0, i) + c + x.substr(i));
            }
        }
        for (const auto& b : all) {
            const auto expected = d.at(b);
            assert(edit_distance(a, b) == expected);
            for (std::size_t k = 0; k < 7; ++k) {
                assert(edit_distance_at_most(a, b, k) ==
                       (expected > k ? std::nullopt : std::optional{expected}));
            }
            const auto actual = edit_alignment(a, b);
            assert(actual.distance == expected);
            std::size_t i = 0, j = 0, cost = 0;
            for (const auto op : actual.operations) {
                if (op == EditOp::Match || op == EditOp::Replace) {
                    assert(i < a.size() && j < b.size() && (a[i] == b[j]) == (op == EditOp::Match));
                    cost += op == EditOp::Replace;
                    ++i;
                    ++j;
                } else if (op == EditOp::Erase) {
                    assert(i < a.size());
                    ++i;
                    ++cost;
                } else {
                    assert(j < b.size());
                    ++j;
                    ++cost;
                }
            }
            assert(i == a.size() && j == b.size() && cost == expected);
        }
    }
    const std::string s(200000, 'a');
    auto b = s;
    b[100001] = 'b';
    assert(!edit_distance_at_most(s, b, 0));
    assert(edit_distance_at_most(s, b, 1) == 1);
    assert(edit_distance_at_most(s, b + "c", 2) == 2);
}

void check_perm() {
    std::mt19937 rng(781237);
    for (int t = 0; t < 200; ++t) {
        std::vector<int> a(rng() % 9);
        for (auto& x : a) x = static_cast<int>(rng() % 4) - 2;
        auto check = [&](auto cmp) {
            const MultisetPermutation perm(a, cmp);
            auto s = a;
            std::sort(s.begin(), s.end(), cmp);
            std::uint64_t k = 0;
            do {
                const auto rank = perm.rank(s);
                assert(rank && rank->value == k && !rank->exceeds && perm.kth(k) == s);
                const auto cap = k / 2;
                const auto small = perm.rank(s, cap);
                assert(small && small->value == cap && small->exceeds == (k != 0));
                ++k;
            } while (std::next_permutation(s.begin(), s.end(), cmp));
            assert(!perm.kth(k));
            assert(!perm.count(k).exceeds && perm.count(k).value == k);
            assert(perm.count(k - 1).exceeds && perm.count(k - 1).value == k - 1);
            assert(perm.count(0).exceeds && perm.count(0).value == 0);
            auto bad = a;
            bad.push_back(100);
            assert(!perm.rank(bad));
            if (!a.empty()) { bad.pop_back(); bad[0] = 100; assert(!perm.rank(bad, 0)); }
        };
        check(std::less<int>{});
        check(std::greater<int>{});
    }

    using Big = __uint128_t;
    constexpr auto max = std::numeric_limits<std::uint64_t>::max();
    std::array<Big, 35> fac;
    fac[0] = 1;
    for (std::size_t i = 1; i < fac.size(); ++i) fac[i] = fac[i - 1] * i;
    for (int t = 0; t < 500; ++t) {
        std::vector<int> s(20 + rng() % 15);
        for (auto& x : s) x = static_cast<int>(rng() % 18);
        std::array<std::size_t, 18> counts{};
        for (int x : s) ++counts[x];
        auto exact = [&]() {
            Big ans = fac[std::accumulate(counts.begin(), counts.end(), std::size_t{0})];
            for (auto v : counts) ans /= fac[v];
            return ans;
        };
        const MultisetPermutation p(s);
        const auto total = exact();
        const auto count = p.count();
        assert(count.exceeds == (total > max) && count.value == std::min(total, Big(max)));
        std::uint64_t k = t % 2 == 0 ? max : (static_cast<std::uint64_t>(rng()) << 32) | rng();
        const auto answer = p.kth(k);
        if (Big(k) >= total) { assert(!answer); continue; }
        assert(answer && answer->size() == s.size());
        Big want_rank = 0;
        for (int x : *answer) {
            assert(counts[x]);
            for (int j = 0; j < x; ++j) if (counts[j]) {
                --counts[j];
                want_rank += exact();
                ++counts[j];
            }
            --counts[x];
        }
        assert(want_rank == k);
        const auto rank = p.rank(*answer);
        assert(rank && !rank->exceeds && rank->value == k);
    }
}

int main() {
    check_lyndon();
    check_trie();
    check_subsequence();
    check_edit();
    check_perm();
}
