#include "../daily/string/EditDistanceToAutomaton.hpp"
#include <algorithm>
#include <cassert>
#include <cstddef>
#include <limits>
#include <optional>
#include <random>
#include <string>
#include <string_view>
#include <vector>

static std::size_t edit(std::string_view a, std::string_view b) {
    std::vector<std::vector<std::size_t>> d(a.size() + 1, std::vector<std::size_t>(b.size() + 1));
    for (std::size_t i = 0; i <= a.size(); ++i) d[i][0] = i;
    for (std::size_t j = 0; j <= b.size(); ++j) d[0][j] = j;
    for (std::size_t i = 1; i <= a.size(); ++i)
        for (std::size_t j = 1; j <= b.size(); ++j)
            d[i][j] = std::min({d[i - 1][j] + 1, d[i][j - 1] + 1, d[i - 1][j - 1] + (a[i-1] != b[j-1])});
    return d.back().back();
}

int main() {
    using Solver = eez::daily::EditDistanceToAutomaton;
    using Op = Solver::Operation;
    std::mt19937 g(97402);
    for (int t = 0; t < 4900; ++t) {
        const unsigned n = 1 + g() % 4, start = g() % n;
        const unsigned base = t % 2 ? 250 : 0;
        std::string alphabet{char(base), char(base + 1)};
        if (t % 10 == 0) alphabet.clear();
        std::string text;
        for (unsigned i = 0, m = g() % 4; i < m; ++i) text.push_back(char(base + g() % 3));
        std::vector<std::vector<int>> control(n, std::vector<int>(alphabet.size()));
        for (auto& row : control) for (auto& x : row) x = int(g() % (n + 1)) - 1;
        std::vector<std::size_t> accepts;
        std::vector<bool> final(n);
        for (unsigned i = 0; i < n; ++i) if (g() % 2) { accepts.push_back(i); final[i] = true; }
        // Any nonempty language has a word of length <= n-1. Any optimum has length <= 2*|text|+n-1.
        const auto cap = 2 * text.size() + n - 1;
        std::optional<std::size_t> expected;
        std::string current;
        const auto gen = [&](auto&& self, int v) -> void {
            if (final[v]) {
                const auto d = edit(text, current);
                if (!expected || d < *expected) expected = d;
            }
            if (current.size() == cap) return;
            for (std::size_t i = 0; i < alphabet.size(); ++i) if (control[v][i] >= 0) {
                current.push_back(alphabet[i]);
                self(self, control[v][i]);
                current.pop_back();
            }
        };
        gen(gen, start);
        const Solver automaton(alphabet, control, start, accepts);
        const auto got = automaton.query(text), cost = automaton.query(text, false);
        assert(got.has_value() == expected.has_value() && cost.has_value() == expected.has_value());
        if (got) {
            assert(got->cost == *expected && cost->cost == *expected);
            assert(cost->accepted.empty() && cost->edits.empty());
            std::size_t read = 0, changes = 0;
            std::string answer;
            for (auto [operation, c] : got->edits) {
                if (operation != Op::insert) {
                    assert(read < text.size());
                    if (operation == Op::keep || operation == Op::erase)
                        assert(c == static_cast<unsigned char>(text[read]));
                    ++read;
                }
                if (operation != Op::keep) ++changes;
                if (operation != Op::erase) answer.push_back(char(c));
            }
            assert(read == text.size() && changes == got->cost && answer == got->accepted);
            auto a = static_cast<int>(start);
            for (char c : answer) {
                const auto j = alphabet.find(c);
                assert(j < alphabet.size());
                a = control[a][j];
                assert(a >= 0);
            }
            assert(final[a]);
        }
    }
    {
        const std::size_t end[]{0};
        const Solver cycle("ab", {{1, -1}, {-1, 0}}, 0, end);
        const auto answer = cycle.query(std::string(200000, 'a'));
        assert(answer && answer->cost == 100000);
        assert(cycle.query("")->accepted.empty());
    }
}
