#include "../daily/string/weighted_aho_corasick.hpp"
#include <cassert>
#include <random>

using eez::daily::WeightedAhoCorasick;
using W = WeightedAhoCorasick::Weight;

namespace {
W last_weight(std::string_view s, const std::vector<std::string>& p, const std::vector<W>& w) {
    W sum = 0;
    for (std::size_t i = 0; i < p.size(); ++i) if (s.ends_with(p[i])) sum += w[i];
    return sum;
}

W total_weight(std::string_view s, const std::vector<std::string>& p, const std::vector<W>& w) {
    W sum = 0;
    for (std::size_t i = 1; i <= s.size(); ++i) sum += last_weight(s.substr(0, i), p, w);
    return sum;
}
} // namespace

int main() {
    WeightedAhoCorasick empty({});
    assert(empty.states() == 1 && empty.advance(0, 'z') == 0);
    assert(empty.score("") == 0 && empty.score("xyz") == 0);
    assert(empty.snapshot_terminal_weights() == std::vector<W>{0});

    WeightedAhoCorasick dict({"a", "aa", "a", "baa"});
    dict.add_weight(0, 2);
    dict.add_weight(1, 5);
    dict.add_weight(2, -1);
    dict.add_weight(3, 8);
    const auto old = dict.snapshot_terminal_weights();
    int state = dict.advance(dict.advance(0, 'b'), 'a');
    assert(dict.terminal_weight(state) == 1);
    dict.add_weight(1, -5);
    state = dict.advance(state, 'a');
    assert(old[state] == 14 && dict.terminal_weight(state) == 9);
    assert(dict.score("baaa") == 11);

    // Codeforces 163E official sample. Active patterns have weight 1.
    WeightedAhoCorasick cf({"a", "aa", "ab"});
    for (int i = 0; i < 3; ++i) cf.add_weight(i, 1);
    assert(cf.score("aaab") == 6);
    cf.add_weight(1, -1);
    assert(cf.score("aaab") == 4);
    cf.add_weight(2, -1);
    assert(cf.score("aaab") == 3);
    cf.add_weight(1, 1);
    assert(cf.score("aabbaa") == 6);

    // Signed extremal updates can overflow the internal Fenwick difference if
    // implemented with signed arithmetic, even when all reported values fit.
    WeightedAhoCorasick extreme({"a", "ab", "b"});
    const W min = std::numeric_limits<W>::min(), max = std::numeric_limits<W>::max();
    extreme.add_weight(0, min);
    extreme.add_weight(1, max);
    assert(extreme.score("ab") == -1);
    extreme.add_weight(0, max);
    extreme.add_weight(0, 1);
    assert(extreme.score("a") == 0 && extreme.score("ab") == max);

    std::mt19937 rng(163);
    for (int t = 0; t < 1500; ++t) {
        std::vector<std::string> p(rng() % 20);
        for (auto& s : p) {
            s.resize(1 + rng() % 8);
            for (char& c : s) c = 'a' + rng() % 4;
        }
        if (p.size() > 2 && t % 3 == 0) p[0] = p[2];
        WeightedAhoCorasick ac(p);
        std::vector<W> w(p.size());
        std::vector<std::string> representatives(ac.states());
        for (const auto& word : p) {
            int state = 0;
            for (std::size_t i = 0; i < word.size(); ++i) {
                state = ac.advance(state, word[i]);
                representatives[state] = word.substr(0, i + 1);
            }
        }
        int at = 0;
        std::string prefix;
        for (int i = 0; i < 60; ++i) {
            if (!p.empty() && (rng() & 1)) {
                std::size_t id = rng() % p.size();
                W d = int(rng() % 23) - 11;
                ac.add_weight(id, d);
                w[id] += d;
            } else {
                const char c = 'a' + rng() % 4;
                prefix.push_back(c);
                at = ac.advance(at, c);
            }
            assert(ac.terminal_weight(at) == last_weight(prefix, p, w));
            if (i % 10 == 0) {
                assert(ac.score(prefix) == total_weight(prefix, p, w));
                const auto snap = ac.snapshot_terminal_weights();
                assert(static_cast<int>(snap.size()) == ac.states());
                for (int v = 0; v < ac.states(); ++v) {
                    assert(v == 0 || !representatives[v].empty());
                    assert(snap[v] == last_weight(representatives[v], p, w));
                    assert(snap[v] == ac.terminal_weight(v));
                }
            }
        }
    }

    WeightedAhoCorasick deep({std::string(115000, 'x')});
    deep.add_weight(0, 2);
    assert(deep.states() == 115001 && deep.score(std::string(115003, 'x')) == 8);

    auto rejects = [](auto f) {
        try { f(); } catch (const std::logic_error&) { return; }
        assert(false);
    };
    rejects([] { WeightedAhoCorasick invalid({""}); });
    rejects([] { WeightedAhoCorasick invalid({"ab!"}); });
    rejects([&] { empty.add_weight(0, 1); });
    rejects([&] { empty.advance(0, 'A'); });
    rejects([&] { empty.advance(1, 'a'); });
    rejects([&] { empty.terminal_weight(-1); });
    rejects([&] { empty.score("a b"); });
}
