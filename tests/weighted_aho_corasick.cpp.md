---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/string/weighted_aho_corasick.hpp
    title: "\u52D5\u7684\u91CD\u307F\u4ED8\u304D Aho\u2013Corasick"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
  bundledCode: "#line 2 \"daily/string/weighted_aho_corasick.hpp\"\n// eez CP Library:\
    \ https://github.com/28q/eezCPLibrary\n#include <array>\n#include <cstddef>\n\
    #include <cstdint>\n#include <limits>\n#include <stdexcept>\n#include <string>\n\
    #include <string_view>\n#include <vector>\n\nnamespace eez::daily {\n// Fixed\
    \ dictionary, dynamic pattern weights (initially zero).\nclass WeightedAhoCorasick\
    \ {\n    using U = std::uint64_t;\n    struct Node {\n        std::array<int,\
    \ 26> next{};\n        int failure = 0, in = 0, out = 0;\n        U own = 0;\n\
    \    };\n    std::vector<Node> trie_{1};\n    std::vector<int> terminal_, bfs_;\n\
    \    std::vector<U> bit_;\n\n    static int letter(char c) {\n        if (c <\
    \ 'a' || c > 'z') throw std::invalid_argument(\"expected lowercase Latin letter\"\
    );\n        return c - 'a';\n    }\n\n    void check_state(int state) const {\n\
    \        if (state < 0 || static_cast<std::size_t>(state) >= trie_.size())\n \
    \           throw std::out_of_range(\"automaton state\");\n    }\n\n    void update(int\
    \ pos, U delta) {\n        for (auto i = std::size_t(pos) + 1; i < bit_.size();\
    \ i += i & (U(0) - i))\n            bit_[i] += delta;\n    }\n\n    U point(int\
    \ state) const {\n        U result = 0;\n        for (auto i = std::size_t(trie_[state].in)\
    \ + 1; i; i &= i - 1) result += bit_[i];\n        return result;\n    }\n\npublic:\n\
    \    using Weight = std::int64_t;\n\n    explicit WeightedAhoCorasick(const std::vector<std::string>&\
    \ patterns) {\n        terminal_.reserve(patterns.size());\n        for (const\
    \ auto& p : patterns) {\n            if (p.empty()) throw std::invalid_argument(\"\
    empty pattern\");\n            int v = 0;\n            for (char c : p) {\n  \
    \              const int x = letter(c);\n                if (!trie_[v].next[x])\
    \ {\n                    if (trie_.size() >= std::size_t(std::numeric_limits<int>::max()))\n\
    \                        throw std::length_error(\"too many automaton states\"\
    );\n                    const int u = static_cast<int>(trie_.size());\n      \
    \              trie_.emplace_back();\n                    trie_[v].next[x] = u;\n\
    \                }\n                v = trie_[v].next[x];\n            }\n   \
    \         terminal_.push_back(v);\n        }\n\n        bfs_.reserve(trie_.size());\n\
    \        bfs_.push_back(0);\n        for (int u : trie_[0].next) if (u) bfs_.push_back(u);\n\
    \        for (std::size_t i = 1; i < bfs_.size(); ++i) {\n            const int\
    \ v = bfs_[i], link = trie_[v].failure;\n            for (int x = 0; x < 26; ++x)\
    \ {\n                const int u = trie_[v].next[x], fallback = trie_[link].next[x];\n\
    \                if (!u) trie_[v].next[x] = fallback;\n                else {\n\
    \                    trie_[u].failure = fallback;\n                    bfs_.push_back(u);\n\
    \                }\n            }\n        }\n\n        // Euler order of the\
    \ failure tree, using first-child / next-sibling links.\n        const int n =\
    \ states();\n        std::vector<int> head(n, -1), next(n, -1), stack{0};\n  \
    \      for (int v = 1; v < n; ++v) {\n            const int p = trie_[v].failure;\n\
    \            next[v] = head[p];\n            head[p] = v;\n        }\n       \
    \ int clock = 1;\n        while (!stack.empty()) {\n            const int v =\
    \ stack.back();\n            const int u = head[v];\n            if (u < 0) {\n\
    \                trie_[v].out = clock;\n                stack.pop_back();\n  \
    \          } else {\n                head[v] = next[u];\n                trie_[u].in\
    \ = clock++;\n                stack.push_back(u);\n            }\n        }\n\
    \        bit_.resize(std::size_t(n) + 1);\n    }\n\n    int states() const { return\
    \ static_cast<int>(trie_.size()); }\n\n    int advance(int state, char c) const\
    \ {\n        check_state(state);\n        return trie_[state].next[letter(c)];\n\
    \    }\n\n    // Outputs must be representable by Weight. Internal arithmetic\
    \ is modulo\n    // 2^64, so e.g. adding INT64_MIN and subtracting it from a Fenwick\
    \ cell is safe.\n    void add_weight(std::size_t id, Weight delta) {\n       \
    \ if (id >= terminal_.size()) throw std::out_of_range(\"pattern ID\");\n     \
    \   auto& v = trie_[terminal_[id]];\n        const U d = static_cast<U>(delta);\n\
    \        v.own += d;\n        update(v.in, d);\n        update(v.out, U(0) - d);\n\
    \    }\n\n    Weight terminal_weight(int state) const {\n        check_state(state);\n\
    \        return static_cast<Weight>(point(state));\n    }\n\n    Weight score(std::string_view\
    \ text) const {\n        int state = 0;\n        U result = 0;\n        for (char\
    \ c : text) {\n            state = advance(state, c);\n            result += point(state);\n\
    \        }\n        return static_cast<Weight>(result);\n    }\n\n    // State\
    \ IDs agree with advance(). A snapshot is not altered by later updates.\n    std::vector<Weight>\
    \ snapshot_terminal_weights() const {\n        std::vector<U> total(trie_.size());\n\
    \        for (std::size_t i = 1; i < bfs_.size(); ++i) {\n            const int\
    \ v = bfs_[i];\n            total[v] = trie_[v].own + total[trie_[v].failure];\n\
    \        }\n        return std::vector<Weight>(total.begin(), total.end());\n\
    \    }\n};\n} // namespace eez::daily\n#line 2 \"tests/weighted_aho_corasick.cpp\"\
    \n#include <cassert>\n#include <random>\n\nusing eez::daily::WeightedAhoCorasick;\n\
    using W = WeightedAhoCorasick::Weight;\n\nnamespace {\nW last_weight(std::string_view\
    \ s, const std::vector<std::string>& p, const std::vector<W>& w) {\n    W sum\
    \ = 0;\n    for (std::size_t i = 0; i < p.size(); ++i) if (s.ends_with(p[i]))\
    \ sum += w[i];\n    return sum;\n}\n\nW total_weight(std::string_view s, const\
    \ std::vector<std::string>& p, const std::vector<W>& w) {\n    W sum = 0;\n  \
    \  for (std::size_t i = 1; i <= s.size(); ++i) sum += last_weight(s.substr(0,\
    \ i), p, w);\n    return sum;\n}\n} // namespace\n\nint main() {\n    WeightedAhoCorasick\
    \ empty({});\n    assert(empty.states() == 1 && empty.advance(0, 'z') == 0);\n\
    \    assert(empty.score(\"\") == 0 && empty.score(\"xyz\") == 0);\n    assert(empty.snapshot_terminal_weights()\
    \ == std::vector<W>{0});\n\n    WeightedAhoCorasick dict({\"a\", \"aa\", \"a\"\
    , \"baa\"});\n    dict.add_weight(0, 2);\n    dict.add_weight(1, 5);\n    dict.add_weight(2,\
    \ -1);\n    dict.add_weight(3, 8);\n    const auto old = dict.snapshot_terminal_weights();\n\
    \    int state = dict.advance(dict.advance(0, 'b'), 'a');\n    assert(dict.terminal_weight(state)\
    \ == 1);\n    dict.add_weight(1, -5);\n    state = dict.advance(state, 'a');\n\
    \    assert(old[state] == 14 && dict.terminal_weight(state) == 9);\n    assert(dict.score(\"\
    baaa\") == 11);\n\n    // Codeforces 163E official sample. Active patterns have\
    \ weight 1.\n    WeightedAhoCorasick cf({\"a\", \"aa\", \"ab\"});\n    for (int\
    \ i = 0; i < 3; ++i) cf.add_weight(i, 1);\n    assert(cf.score(\"aaab\") == 6);\n\
    \    cf.add_weight(1, -1);\n    assert(cf.score(\"aaab\") == 4);\n    cf.add_weight(2,\
    \ -1);\n    assert(cf.score(\"aaab\") == 3);\n    cf.add_weight(1, 1);\n    assert(cf.score(\"\
    aabbaa\") == 6);\n\n    // Signed extremal updates can overflow the internal Fenwick\
    \ difference if\n    // implemented with signed arithmetic, even when all reported\
    \ values fit.\n    WeightedAhoCorasick extreme({\"a\", \"ab\", \"b\"});\n    const\
    \ W min = std::numeric_limits<W>::min(), max = std::numeric_limits<W>::max();\n\
    \    extreme.add_weight(0, min);\n    extreme.add_weight(1, max);\n    assert(extreme.score(\"\
    ab\") == -1);\n    extreme.add_weight(0, max);\n    extreme.add_weight(0, 1);\n\
    \    assert(extreme.score(\"a\") == 0 && extreme.score(\"ab\") == max);\n\n  \
    \  std::mt19937 rng(163);\n    for (int t = 0; t < 1500; ++t) {\n        std::vector<std::string>\
    \ p(rng() % 20);\n        for (auto& s : p) {\n            s.resize(1 + rng()\
    \ % 8);\n            for (char& c : s) c = 'a' + rng() % 4;\n        }\n     \
    \   if (p.size() > 2 && t % 3 == 0) p[0] = p[2];\n        WeightedAhoCorasick\
    \ ac(p);\n        std::vector<W> w(p.size());\n        std::vector<std::string>\
    \ representatives(ac.states());\n        for (const auto& word : p) {\n      \
    \      int state = 0;\n            for (std::size_t i = 0; i < word.size(); ++i)\
    \ {\n                state = ac.advance(state, word[i]);\n                representatives[state]\
    \ = word.substr(0, i + 1);\n            }\n        }\n        int at = 0;\n  \
    \      std::string prefix;\n        for (int i = 0; i < 60; ++i) {\n         \
    \   if (!p.empty() && (rng() & 1)) {\n                std::size_t id = rng() %\
    \ p.size();\n                W d = int(rng() % 23) - 11;\n                ac.add_weight(id,\
    \ d);\n                w[id] += d;\n            } else {\n                const\
    \ char c = 'a' + rng() % 4;\n                prefix.push_back(c);\n          \
    \      at = ac.advance(at, c);\n            }\n            assert(ac.terminal_weight(at)\
    \ == last_weight(prefix, p, w));\n            if (i % 10 == 0) {\n           \
    \     assert(ac.score(prefix) == total_weight(prefix, p, w));\n              \
    \  const auto snap = ac.snapshot_terminal_weights();\n                assert(static_cast<int>(snap.size())\
    \ == ac.states());\n                for (int v = 0; v < ac.states(); ++v) {\n\
    \                    assert(v == 0 || !representatives[v].empty());\n        \
    \            assert(snap[v] == last_weight(representatives[v], p, w));\n     \
    \               assert(snap[v] == ac.terminal_weight(v));\n                }\n\
    \            }\n        }\n    }\n\n    WeightedAhoCorasick deep({std::string(115000,\
    \ 'x')});\n    deep.add_weight(0, 2);\n    assert(deep.states() == 115001 && deep.score(std::string(115003,\
    \ 'x')) == 8);\n\n    auto rejects = [](auto f) {\n        try { f(); } catch\
    \ (const std::logic_error&) { return; }\n        assert(false);\n    };\n    rejects([]\
    \ { WeightedAhoCorasick invalid({\"\"}); });\n    rejects([] { WeightedAhoCorasick\
    \ invalid({\"ab!\"}); });\n    rejects([&] { empty.add_weight(0, 1); });\n   \
    \ rejects([&] { empty.advance(0, 'A'); });\n    rejects([&] { empty.advance(1,\
    \ 'a'); });\n    rejects([&] { empty.terminal_weight(-1); });\n    rejects([&]\
    \ { empty.score(\"a b\"); });\n}\n"
  code: "#include \"../daily/string/weighted_aho_corasick.hpp\"\n#include <cassert>\n\
    #include <random>\n\nusing eez::daily::WeightedAhoCorasick;\nusing W = WeightedAhoCorasick::Weight;\n\
    \nnamespace {\nW last_weight(std::string_view s, const std::vector<std::string>&\
    \ p, const std::vector<W>& w) {\n    W sum = 0;\n    for (std::size_t i = 0; i\
    \ < p.size(); ++i) if (s.ends_with(p[i])) sum += w[i];\n    return sum;\n}\n\n\
    W total_weight(std::string_view s, const std::vector<std::string>& p, const std::vector<W>&\
    \ w) {\n    W sum = 0;\n    for (std::size_t i = 1; i <= s.size(); ++i) sum +=\
    \ last_weight(s.substr(0, i), p, w);\n    return sum;\n}\n} // namespace\n\nint\
    \ main() {\n    WeightedAhoCorasick empty({});\n    assert(empty.states() == 1\
    \ && empty.advance(0, 'z') == 0);\n    assert(empty.score(\"\") == 0 && empty.score(\"\
    xyz\") == 0);\n    assert(empty.snapshot_terminal_weights() == std::vector<W>{0});\n\
    \n    WeightedAhoCorasick dict({\"a\", \"aa\", \"a\", \"baa\"});\n    dict.add_weight(0,\
    \ 2);\n    dict.add_weight(1, 5);\n    dict.add_weight(2, -1);\n    dict.add_weight(3,\
    \ 8);\n    const auto old = dict.snapshot_terminal_weights();\n    int state =\
    \ dict.advance(dict.advance(0, 'b'), 'a');\n    assert(dict.terminal_weight(state)\
    \ == 1);\n    dict.add_weight(1, -5);\n    state = dict.advance(state, 'a');\n\
    \    assert(old[state] == 14 && dict.terminal_weight(state) == 9);\n    assert(dict.score(\"\
    baaa\") == 11);\n\n    // Codeforces 163E official sample. Active patterns have\
    \ weight 1.\n    WeightedAhoCorasick cf({\"a\", \"aa\", \"ab\"});\n    for (int\
    \ i = 0; i < 3; ++i) cf.add_weight(i, 1);\n    assert(cf.score(\"aaab\") == 6);\n\
    \    cf.add_weight(1, -1);\n    assert(cf.score(\"aaab\") == 4);\n    cf.add_weight(2,\
    \ -1);\n    assert(cf.score(\"aaab\") == 3);\n    cf.add_weight(1, 1);\n    assert(cf.score(\"\
    aabbaa\") == 6);\n\n    // Signed extremal updates can overflow the internal Fenwick\
    \ difference if\n    // implemented with signed arithmetic, even when all reported\
    \ values fit.\n    WeightedAhoCorasick extreme({\"a\", \"ab\", \"b\"});\n    const\
    \ W min = std::numeric_limits<W>::min(), max = std::numeric_limits<W>::max();\n\
    \    extreme.add_weight(0, min);\n    extreme.add_weight(1, max);\n    assert(extreme.score(\"\
    ab\") == -1);\n    extreme.add_weight(0, max);\n    extreme.add_weight(0, 1);\n\
    \    assert(extreme.score(\"a\") == 0 && extreme.score(\"ab\") == max);\n\n  \
    \  std::mt19937 rng(163);\n    for (int t = 0; t < 1500; ++t) {\n        std::vector<std::string>\
    \ p(rng() % 20);\n        for (auto& s : p) {\n            s.resize(1 + rng()\
    \ % 8);\n            for (char& c : s) c = 'a' + rng() % 4;\n        }\n     \
    \   if (p.size() > 2 && t % 3 == 0) p[0] = p[2];\n        WeightedAhoCorasick\
    \ ac(p);\n        std::vector<W> w(p.size());\n        std::vector<std::string>\
    \ representatives(ac.states());\n        for (const auto& word : p) {\n      \
    \      int state = 0;\n            for (std::size_t i = 0; i < word.size(); ++i)\
    \ {\n                state = ac.advance(state, word[i]);\n                representatives[state]\
    \ = word.substr(0, i + 1);\n            }\n        }\n        int at = 0;\n  \
    \      std::string prefix;\n        for (int i = 0; i < 60; ++i) {\n         \
    \   if (!p.empty() && (rng() & 1)) {\n                std::size_t id = rng() %\
    \ p.size();\n                W d = int(rng() % 23) - 11;\n                ac.add_weight(id,\
    \ d);\n                w[id] += d;\n            } else {\n                const\
    \ char c = 'a' + rng() % 4;\n                prefix.push_back(c);\n          \
    \      at = ac.advance(at, c);\n            }\n            assert(ac.terminal_weight(at)\
    \ == last_weight(prefix, p, w));\n            if (i % 10 == 0) {\n           \
    \     assert(ac.score(prefix) == total_weight(prefix, p, w));\n              \
    \  const auto snap = ac.snapshot_terminal_weights();\n                assert(static_cast<int>(snap.size())\
    \ == ac.states());\n                for (int v = 0; v < ac.states(); ++v) {\n\
    \                    assert(v == 0 || !representatives[v].empty());\n        \
    \            assert(snap[v] == last_weight(representatives[v], p, w));\n     \
    \               assert(snap[v] == ac.terminal_weight(v));\n                }\n\
    \            }\n        }\n    }\n\n    WeightedAhoCorasick deep({std::string(115000,\
    \ 'x')});\n    deep.add_weight(0, 2);\n    assert(deep.states() == 115001 && deep.score(std::string(115003,\
    \ 'x')) == 8);\n\n    auto rejects = [](auto f) {\n        try { f(); } catch\
    \ (const std::logic_error&) { return; }\n        assert(false);\n    };\n    rejects([]\
    \ { WeightedAhoCorasick invalid({\"\"}); });\n    rejects([] { WeightedAhoCorasick\
    \ invalid({\"ab!\"}); });\n    rejects([&] { empty.add_weight(0, 1); });\n   \
    \ rejects([&] { empty.advance(0, 'A'); });\n    rejects([&] { empty.advance(1,\
    \ 'a'); });\n    rejects([&] { empty.terminal_weight(-1); });\n    rejects([&]\
    \ { empty.score(\"a b\"); });\n}\n"
  dependsOn:
  - daily/string/weighted_aho_corasick.hpp
  isVerificationFile: false
  path: tests/weighted_aho_corasick.cpp
  requiredBy: []
  timestamp: '2026-12-15 22:55:11+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/weighted_aho_corasick.cpp
layout: document
redirect_from:
- /library/tests/weighted_aho_corasick.cpp
- /library/tests/weighted_aho_corasick.cpp.html
title: tests/weighted_aho_corasick.cpp
---
