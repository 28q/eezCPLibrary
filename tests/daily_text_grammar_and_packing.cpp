#include "../daily/string/GappedPattern.hpp"
#include "../daily/string/GrammarPatternOccurrences.hpp"
#include "../daily/string/PeriodicWordComparison.hpp"
#include "../daily/string/WeightedPatternPacking.hpp"
#include <algorithm>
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

static std::string word(std::mt19937& g, unsigned n, unsigned d, unsigned offset = 0) {
    std::string s(n, '\0');
    for (auto& c : s) c = char(offset + g() % d);
    return s;
}
static std::size_t count(std::string_view text, std::string_view p) {
    std::size_t n = 0;
    for (std::size_t i = 0; i + p.size() <= text.size(); ++i) n += text.substr(i).starts_with(p);
    return n;
}
static std::size_t state(std::string_view text, std::string_view p) {
    for (std::size_t k = p.size(); k > 0; --k) if (text.ends_with(p.substr(0, k - 1))) return k - 1;
    return 0;
}
static std::set<std::size_t> all_ends(std::string_view text, std::span<const std::string_view> blocks,
                                     std::span<const ByteGappedPattern::Gap> gaps) {
    std::set<std::size_t> ends;
    const auto dfs = [&](auto&& self, std::size_t id, std::size_t last) -> void {
        if (id == blocks.size()) { ends.insert(last); return; }
        for (std::size_t i = last; i + blocks[id].size() <= text.size(); ++i) {
            if (id && (i - last < gaps[id - 1].min || i - last > gaps[id - 1].max)) continue;
            if (text.substr(i).starts_with(blocks[id])) self(self, id + 1, i + blocks[id].size());
        }
    };
    dfs(dfs, 0, 0);
    return ends;
}
static std::uint64_t packing_oracle(std::string_view text, std::span<const std::string_view> words,
                                     std::span<const std::uint64_t> weights, std::size_t gap) {
    std::vector<std::uint64_t> best(text.size() + 1);
    for (std::size_t i = text.size(); i-- > 0;) {
        best[i] = best[i + 1];
        for (std::size_t j = 0; j < words.size(); ++j) if (text.substr(i).starts_with(words[j])) {
            const auto r = i + words[j].size();
            const auto k = r + std::min(text.size() - r, gap);
            best[i] = std::max(best[i], weights[j] + best[k]);
        }
    }
    return best[0];
}

int main() {
    std::mt19937 g(713679);
    for (int t = 0; t < 2600; ++t) {
        const unsigned base = t % 2 ? 250 : 0;
        const auto p = word(g, g() % 8, 4, base);
        GrammarPatternOccurrences compressed(p);
        std::vector<std::pair<GrammarPatternOccurrences::NodeId, std::string>> nodes;
        for (int i = 0; i < 55; ++i) {
            const auto literal = [&] {
                const auto s = word(g, g() % 14, 4, base);
                nodes.emplace_back(compressed.literal(s), s);
            };
            if (nodes.empty() || g() % 4 == 0) literal();
            else if (g() % 2 == 0) {
                const auto& [a, s] = nodes[g() % nodes.size()];
                const auto& [b, q] = nodes[g() % nodes.size()];
                if (s.size() + q.size() <= 510) {
                    const auto joined = s + q;
                    nodes.emplace_back(compressed.concat(a, b), joined);
                } else literal();
            } else {
                const auto& [a, s] = nodes[g() % nodes.size()];
                const unsigned times = g() % 8;
                if (s.size() * times <= 510) {
                    std::string u;
                    for (unsigned k = 0; k < times; ++k) u += s;
                    nodes.emplace_back(compressed.repeat(a, times), std::move(u));
                } else literal();
            }
            const auto& [id, expanded] = nodes.back();
            assert(compressed.occurrences(id) == (GrammarPatternOccurrences::Count{count(expanded, p), false}));
            const auto k = g() % compressed.states();
            const auto pref = p.substr(0, k);
            const auto act = compressed.apply(id, k);
            assert(act.matches == (GrammarPatternOccurrences::Count{count(pref + expanded, p) - (p.empty() ? 1 : 0), false}));
            assert(act.state == state(pref + expanded, p));
        }
    }
    {
        constexpr auto max = std::numeric_limits<std::uint64_t>::max();
        for (std::string_view p : {"aa", "", "b"}) {
            GrammarPatternOccurrences index(p);
            const auto x = index.literal("a"), huge = index.repeat(x, max);
            const auto r = index.occurrences(huge);
            if (p == "aa") assert(r == (GrammarPatternOccurrences::Count{max - 1, false}));
            if (p == "") {
                assert(r == (GrammarPatternOccurrences::Count{max, true}));
                assert(index.apply(huge, 0).matches == (GrammarPatternOccurrences::Count{max, false}));
            }
            if (p == "b") assert(r == (GrammarPatternOccurrences::Count{0, false}));
        }
        GrammarPatternOccurrences yes("a");
        const auto x = yes.literal("a"), y = yes.repeat(x, max);
        assert(yes.occurrences(y) == (GrammarPatternOccurrences::Count{max, false}));
        assert(yes.occurrences(yes.concat(y, x)).overflow);
    }
    for (int t = 0; t < 9300; ++t) {
        const unsigned base = t % 2 ? 250 : 0;
        const auto s = word(g, g() % 26, 1 + g() % 4, base);
        std::vector<std::string> words(1 + g() % 7);
        std::vector<std::string_view> view;
        for (auto& w : words) { w = word(g, 1 + g() % 5, 4, base); view.push_back(w); }
        std::vector<ByteGappedPattern::Gap> gaps(view.size() - 1);
        for (auto& gap : gaps) {
            gap.min = g() % 5;
            gap.max = gap.min + g() % 6;
            if (g() % 7 == 0) gap.max = std::numeric_limits<std::size_t>::max();
        }
        const ByteGappedPattern pattern(view, gaps);
        const auto result = pattern.analyze(s);
        const auto expected = all_ends(s, view, gaps);
        assert(std::equal(result.ends.begin(), result.ends.end(), expected.begin(), expected.end()));
        assert(result.earliest_ending.has_value() == !expected.empty());
        if (result.earliest_ending) {
            const auto& v = *result.earliest_ending;
            assert(v.size() == view.size() && v.back().second == *expected.begin());
            for (std::size_t i = 0; i < v.size(); ++i) {
                const auto [l, r] = v[i];
                assert(r <= s.size() && l <= r && s.substr(l, r - l) == view[i]);
                if (i) assert(l >= v[i - 1].second && l - v[i - 1].second >= gaps[i - 1].min &&
                              l - v[i - 1].second <= gaps[i - 1].max);
            }
        }
        std::vector<std::uint64_t> weights(view.size());
        for (auto& v : weights) v = g() % 51;
        const auto gap = t % 11 ? g() % 8 : std::numeric_limits<std::size_t>::max();
        const auto packed = ByteWeightedPatternPacking(view, weights).maximize(s, gap);
        assert(packed.weight == packing_oracle(s, view, weights, gap));
        std::uint64_t total = 0;
        std::size_t last = 0;
        for (std::size_t j = 0; j < packed.matches.size(); ++j) {
            const auto [id, l, r] = packed.matches[j];
            assert(r <= s.size() && l <= r && s.substr(l, r - l) == view[id]);
            assert(!j || (l >= last && l - last >= gap));
            last = r;
            total += weights[id];
        }
        assert(total == packed.weight);
    }
    {
        const std::string_view words[]{"a"};
        const std::uint64_t costs[]{std::numeric_limits<std::uint64_t>::max()};
        const WeightedPatternPacking pack(words, costs);
        assert(pack.maximize("aa", 1).weight == costs[0]);
        bool bad = false;
        try { (void)pack.maximize("aa"); }
        catch (const std::overflow_error&) { bad = true; }
        assert(bad);
        const std::string s(200000, 'a');
        const std::string_view target[]{"aaa", "aa", "aaa"};
        const GappedPattern<>::Gap gaps[] = {{1, 3}, {0, 2}};
        const auto r = GappedPattern(target, gaps).analyze(s);
        assert(r.ends.front() == 9 && r.ends.back() == s.size() && r.ends.size() == s.size() - 8);
    }
    for (int t = 0; t < 16000; ++t) {
        const auto a = word(g, g() % 15, 1 + g() % 4, t % 2 ? 250 : 0);
        const auto b = word(g, g() % 20, 1 + g() % 5, t % 2 ? 250 : 0);
        const auto i = g() % 15, j = g() % 15;
        std::string x, y;
        for (std::size_t k = 0; k < i; ++k) x += a;
        for (std::size_t k = 0; k < j; ++k) y += b;
        const auto same = std::mismatch(x.begin(), x.end(), y.begin(), y.end());
        const auto got = compare_periodic_words(a, i, b, j);
        assert(got.lcp == std::size_t(same.first - x.begin()) && got.order == (x > y) - (x < y));
    }
    {
        constexpr auto max = std::numeric_limits<std::uint64_t>::max();
        const auto c = compare_periodic_words("ab", max / 2, "abab", max / 4);
        assert(c.lcp == (max / 4) * 4 && c.order == 1);
        const auto z = compare_periodic_words("a", max, "aa", max / 2);
        assert(z.lcp == max - 1 && z.order == 1);
        bool bad = false;
        try { (void)compare_periodic_words("ab", max, "", 0); }
        catch (const std::length_error&) { bad = true; }
        assert(bad);
    }
}
