---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/string/EditDistanceToAutomaton.hpp
    title: "\u30AA\u30FC\u30C8\u30DE\u30C8\u30F3\u304C\u53D7\u7406\u3059\u308B\u8A9E\
      \u3078\u306E\u6700\u5C0F\u7DE8\u96C6"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
  bundledCode: "#line 2 \"daily/string/EditDistanceToAutomaton.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/string/EditDistanceToAutomaton.hpp.html\n\
    #include <algorithm>\n#include <array>\n#include <cstddef>\n#include <deque>\n\
    #include <limits>\n#include <optional>\n#include <span>\n#include <stdexcept>\n\
    #include <string>\n#include <string_view>\n#include <utility>\n#include <vector>\n\
    \nnamespace eez::daily {\n\nclass EditDistanceToAutomaton {\npublic:\n    enum\
    \ class Operation { keep, replace, erase, insert };\n    struct Edit { Operation\
    \ operation; unsigned char byte; };\n    struct Result { std::size_t cost; std::string\
    \ accepted; std::vector<Edit> edits; };\nprivate:\n    using I = std::size_t;\n\
    \    static constexpr auto none = std::numeric_limits<I>::max();\n    struct Edge\
    \ { I to; unsigned char byte; };\n    std::vector<std::vector<Edge>> edges_;\n\
    \    std::vector<bool> accept_;\n    I start_;\npublic:\n    EditDistanceToAutomaton(std::string_view\
    \ alphabet, const std::vector<std::vector<int>>& transition,\n               \
    \             I start, std::span<const I> accepting)\n        : edges_(transition.size()),\
    \ accept_(transition.size()), start_(start) {\n        const I n = transition.size();\n\
    \        if (start >= n) throw std::invalid_argument(\"automaton start out of\
    \ range\");\n        std::array<bool, 256> seen{};\n        for (unsigned char\
    \ c : alphabet) {\n            if (seen[c]) throw std::invalid_argument(\"repeated\
    \ automaton symbol\");\n            seen[c] = true;\n        }\n        for (auto\
    \ v : accepting) {\n            if (v >= n) throw std::invalid_argument(\"accepting\
    \ state out of range\");\n            accept_[v] = true;\n        }\n        for\
    \ (I v = 0; v < n; ++v) {\n            if (transition[v].size() != alphabet.size())\
    \ throw std::invalid_argument(\"transition shape\");\n            for (I k = 0;\
    \ k < alphabet.size(); ++k) {\n                const auto w = transition[v][k];\n\
    \                if (w == -1) continue;\n                if (w < 0 || I(w) >=\
    \ n) throw std::invalid_argument(\"transition out of range\");\n             \
    \   edges_[v].push_back({I(w), static_cast<unsigned char>(alphabet[k])});\n  \
    \          }\n        }\n    }\n\n    std::optional<Result> query(std::string_view\
    \ text, bool traceback = true) const {\n        struct Previous { I from; Edit\
    \ edit; };\n        const auto n = text.size(), states = edges_.size();\n    \
    \    std::vector<I> distance;\n        if (n == none || n + 1 > distance.max_size()\
    \ / states)\n            throw std::length_error(\"automaton edit product too\
    \ large\");\n        const auto size = (n + 1) * states;\n        distance.assign(size,\
    \ none);\n        std::vector<Previous> parent;\n        if (traceback) parent.resize(size);\n\
    \        std::deque<std::pair<I, I>> pending;\n        distance[start_] = 0;\n\
    \        pending.emplace_back(start_, 0);\n        while (!pending.empty()) {\n\
    \            const auto [u, d] = pending.front();\n            pending.pop_front();\n\
    \            if (distance[u] != d) continue;\n            const I i = u / states,\
    \ q = u % states;\n            if (i == n && accept_[q]) {\n                Result\
    \ answer{d, {}, {}};\n                if (!traceback) return answer;\n       \
    \         for (I x = u; x != start_; x = parent[x].from) {\n                 \
    \   const auto a = parent[x].edit;\n                    answer.edits.push_back(a);\n\
    \                    if (a.operation != Operation::erase) answer.accepted.push_back(static_cast<char>(a.byte));\n\
    \                }\n                std::reverse(answer.accepted.begin(), answer.accepted.end());\n\
    \                std::reverse(answer.edits.begin(), answer.edits.end());\n   \
    \             return answer;\n            }\n            const auto relax = [&](I\
    \ to, bool cost, Edit op) {\n                if (d + cost >= distance[to]) return;\n\
    \                distance[to] = d + cost;\n                if (traceback) parent[to]\
    \ = {u, op};\n                if (cost) pending.emplace_back(to, d + 1);\n   \
    \             else pending.emplace_front(to, d);\n            };\n           \
    \ if (i < n) relax(u + states, true, {Operation::erase, static_cast<unsigned char>(text[i])});\n\
    \            for (const auto& [to, c] : edges_[q]) {\n                relax(i\
    \ * states + to, true, {Operation::insert, c});\n                if (i < n) {\n\
    \                    const bool match = static_cast<unsigned char>(text[i]) ==\
    \ c;\n                    relax((i + 1) * states + to, !match, {match ? Operation::keep\
    \ : Operation::replace, c});\n                }\n            }\n        }\n  \
    \      return std::nullopt;\n    }\n};\n\n} // namespace eez::daily\n#line 3 \"\
    tests/daily_edit_distance_to_automaton.cpp\"\n#include <cassert>\n#line 7 \"tests/daily_edit_distance_to_automaton.cpp\"\
    \n#include <random>\n#line 11 \"tests/daily_edit_distance_to_automaton.cpp\"\n\
    \nstatic std::size_t edit(std::string_view a, std::string_view b) {\n    std::vector<std::vector<std::size_t>>\
    \ d(a.size() + 1, std::vector<std::size_t>(b.size() + 1));\n    for (std::size_t\
    \ i = 0; i <= a.size(); ++i) d[i][0] = i;\n    for (std::size_t j = 0; j <= b.size();\
    \ ++j) d[0][j] = j;\n    for (std::size_t i = 1; i <= a.size(); ++i)\n       \
    \ for (std::size_t j = 1; j <= b.size(); ++j)\n            d[i][j] = std::min({d[i\
    \ - 1][j] + 1, d[i][j - 1] + 1, d[i - 1][j - 1] + (a[i-1] != b[j-1])});\n    return\
    \ d.back().back();\n}\n\nint main() {\n    using Solver = eez::daily::EditDistanceToAutomaton;\n\
    \    using Op = Solver::Operation;\n    std::mt19937 g(97402);\n    for (int t\
    \ = 0; t < 4900; ++t) {\n        const unsigned n = 1 + g() % 4, start = g() %\
    \ n;\n        const unsigned base = t % 2 ? 250 : 0;\n        std::string alphabet{char(base),\
    \ char(base + 1)};\n        if (t % 10 == 0) alphabet.clear();\n        std::string\
    \ text;\n        for (unsigned i = 0, m = g() % 4; i < m; ++i) text.push_back(char(base\
    \ + g() % 3));\n        std::vector<std::vector<int>> control(n, std::vector<int>(alphabet.size()));\n\
    \        for (auto& row : control) for (auto& x : row) x = int(g() % (n + 1))\
    \ - 1;\n        std::vector<std::size_t> accepts;\n        std::vector<bool> final(n);\n\
    \        for (unsigned i = 0; i < n; ++i) if (g() % 2) { accepts.push_back(i);\
    \ final[i] = true; }\n        // Any nonempty language has a word of length <=\
    \ n-1. Any optimum has length <= 2*|text|+n-1.\n        const auto cap = 2 * text.size()\
    \ + n - 1;\n        std::optional<std::size_t> expected;\n        std::string\
    \ current;\n        const auto gen = [&](auto&& self, int v) -> void {\n     \
    \       if (final[v]) {\n                const auto d = edit(text, current);\n\
    \                if (!expected || d < *expected) expected = d;\n            }\n\
    \            if (current.size() == cap) return;\n            for (std::size_t\
    \ i = 0; i < alphabet.size(); ++i) if (control[v][i] >= 0) {\n               \
    \ current.push_back(alphabet[i]);\n                self(self, control[v][i]);\n\
    \                current.pop_back();\n            }\n        };\n        gen(gen,\
    \ start);\n        const Solver automaton(alphabet, control, start, accepts);\n\
    \        const auto got = automaton.query(text), cost = automaton.query(text,\
    \ false);\n        assert(got.has_value() == expected.has_value() && cost.has_value()\
    \ == expected.has_value());\n        if (got) {\n            assert(got->cost\
    \ == *expected && cost->cost == *expected);\n            assert(cost->accepted.empty()\
    \ && cost->edits.empty());\n            std::size_t read = 0, changes = 0;\n \
    \           std::string answer;\n            for (auto [operation, c] : got->edits)\
    \ {\n                if (operation != Op::insert) {\n                    assert(read\
    \ < text.size());\n                    if (operation == Op::keep || operation\
    \ == Op::erase)\n                        assert(c == static_cast<unsigned char>(text[read]));\n\
    \                    ++read;\n                }\n                if (operation\
    \ != Op::keep) ++changes;\n                if (operation != Op::erase) answer.push_back(char(c));\n\
    \            }\n            assert(read == text.size() && changes == got->cost\
    \ && answer == got->accepted);\n            auto a = static_cast<int>(start);\n\
    \            for (char c : answer) {\n                const auto j = alphabet.find(c);\n\
    \                assert(j < alphabet.size());\n                a = control[a][j];\n\
    \                assert(a >= 0);\n            }\n            assert(final[a]);\n\
    \        }\n    }\n    {\n        const std::size_t end[]{0};\n        const Solver\
    \ cycle(\"ab\", {{1, -1}, {-1, 0}}, 0, end);\n        const auto answer = cycle.query(std::string(200000,\
    \ 'a'));\n        assert(answer && answer->cost == 100000);\n        assert(cycle.query(\"\
    \")->accepted.empty());\n    }\n}\n"
  code: "#include \"../daily/string/EditDistanceToAutomaton.hpp\"\n#include <algorithm>\n\
    #include <cassert>\n#include <cstddef>\n#include <limits>\n#include <optional>\n\
    #include <random>\n#include <string>\n#include <string_view>\n#include <vector>\n\
    \nstatic std::size_t edit(std::string_view a, std::string_view b) {\n    std::vector<std::vector<std::size_t>>\
    \ d(a.size() + 1, std::vector<std::size_t>(b.size() + 1));\n    for (std::size_t\
    \ i = 0; i <= a.size(); ++i) d[i][0] = i;\n    for (std::size_t j = 0; j <= b.size();\
    \ ++j) d[0][j] = j;\n    for (std::size_t i = 1; i <= a.size(); ++i)\n       \
    \ for (std::size_t j = 1; j <= b.size(); ++j)\n            d[i][j] = std::min({d[i\
    \ - 1][j] + 1, d[i][j - 1] + 1, d[i - 1][j - 1] + (a[i-1] != b[j-1])});\n    return\
    \ d.back().back();\n}\n\nint main() {\n    using Solver = eez::daily::EditDistanceToAutomaton;\n\
    \    using Op = Solver::Operation;\n    std::mt19937 g(97402);\n    for (int t\
    \ = 0; t < 4900; ++t) {\n        const unsigned n = 1 + g() % 4, start = g() %\
    \ n;\n        const unsigned base = t % 2 ? 250 : 0;\n        std::string alphabet{char(base),\
    \ char(base + 1)};\n        if (t % 10 == 0) alphabet.clear();\n        std::string\
    \ text;\n        for (unsigned i = 0, m = g() % 4; i < m; ++i) text.push_back(char(base\
    \ + g() % 3));\n        std::vector<std::vector<int>> control(n, std::vector<int>(alphabet.size()));\n\
    \        for (auto& row : control) for (auto& x : row) x = int(g() % (n + 1))\
    \ - 1;\n        std::vector<std::size_t> accepts;\n        std::vector<bool> final(n);\n\
    \        for (unsigned i = 0; i < n; ++i) if (g() % 2) { accepts.push_back(i);\
    \ final[i] = true; }\n        // Any nonempty language has a word of length <=\
    \ n-1. Any optimum has length <= 2*|text|+n-1.\n        const auto cap = 2 * text.size()\
    \ + n - 1;\n        std::optional<std::size_t> expected;\n        std::string\
    \ current;\n        const auto gen = [&](auto&& self, int v) -> void {\n     \
    \       if (final[v]) {\n                const auto d = edit(text, current);\n\
    \                if (!expected || d < *expected) expected = d;\n            }\n\
    \            if (current.size() == cap) return;\n            for (std::size_t\
    \ i = 0; i < alphabet.size(); ++i) if (control[v][i] >= 0) {\n               \
    \ current.push_back(alphabet[i]);\n                self(self, control[v][i]);\n\
    \                current.pop_back();\n            }\n        };\n        gen(gen,\
    \ start);\n        const Solver automaton(alphabet, control, start, accepts);\n\
    \        const auto got = automaton.query(text), cost = automaton.query(text,\
    \ false);\n        assert(got.has_value() == expected.has_value() && cost.has_value()\
    \ == expected.has_value());\n        if (got) {\n            assert(got->cost\
    \ == *expected && cost->cost == *expected);\n            assert(cost->accepted.empty()\
    \ && cost->edits.empty());\n            std::size_t read = 0, changes = 0;\n \
    \           std::string answer;\n            for (auto [operation, c] : got->edits)\
    \ {\n                if (operation != Op::insert) {\n                    assert(read\
    \ < text.size());\n                    if (operation == Op::keep || operation\
    \ == Op::erase)\n                        assert(c == static_cast<unsigned char>(text[read]));\n\
    \                    ++read;\n                }\n                if (operation\
    \ != Op::keep) ++changes;\n                if (operation != Op::erase) answer.push_back(char(c));\n\
    \            }\n            assert(read == text.size() && changes == got->cost\
    \ && answer == got->accepted);\n            auto a = static_cast<int>(start);\n\
    \            for (char c : answer) {\n                const auto j = alphabet.find(c);\n\
    \                assert(j < alphabet.size());\n                a = control[a][j];\n\
    \                assert(a >= 0);\n            }\n            assert(final[a]);\n\
    \        }\n    }\n    {\n        const std::size_t end[]{0};\n        const Solver\
    \ cycle(\"ab\", {{1, -1}, {-1, 0}}, 0, end);\n        const auto answer = cycle.query(std::string(200000,\
    \ 'a'));\n        assert(answer && answer->cost == 100000);\n        assert(cycle.query(\"\
    \")->accepted.empty());\n    }\n}\n"
  dependsOn:
  - daily/string/EditDistanceToAutomaton.hpp
  isVerificationFile: false
  path: tests/daily_edit_distance_to_automaton.cpp
  requiredBy: []
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/daily_edit_distance_to_automaton.cpp
layout: document
redirect_from:
- /library/tests/daily_edit_distance_to_automaton.cpp
- /library/tests/daily_edit_distance_to_automaton.cpp.html
title: tests/daily_edit_distance_to_automaton.cpp
---
