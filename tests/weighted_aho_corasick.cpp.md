---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: daily/string/AhoCorasick.hpp
    title: "\u8907\u6570\u30D1\u30BF\u30FC\u30F3\u306E\u7167\u5408\uFF08Aho\u2013\
      Corasick\uFF09"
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
  bundledCode: "#line 2 \"daily/string/weighted_aho_corasick.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/string/weighted_aho_corasick.hpp.html\n\
    #line 2 \"daily/string/AhoCorasick.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/string/AhoCorasick.hpp.html\n\
    #include <array>\n#include <cstddef>\n#include <limits>\n#include <stdexcept>\n\
    #include <string_view>\n#include <utility>\n#include <vector>\n\nnamespace eez::daily\
    \ {\n\nstruct LowercaseAlphabet {\n    int operator()(char c) const { return c\
    \ >= 'a' && c <= 'z' ? c - 'a' : -1; }\n};\n\ntemplate<std::size_t Sigma = 26,\
    \ class Alphabet = LowercaseAlphabet>\nclass AhoCorasick {\n    static_assert(Sigma\
    \ > 0);\n    using Size = std::size_t;\n    static constexpr auto none = std::numeric_limits<Size>::max();\n\
    \    struct Node {\n        std::array<int, Sigma> next{};\n        int parent\
    \ = 0, failure = 0, output = -1;\n        Size ids = none;\n    };\n    Alphabet\
    \ alphabet_;\n    std::vector<Node> nodes_{1};\n    std::vector<int> terminals_,\
    \ bfs_{0};\n    std::vector<Size> lengths_, next_id_;\n\n    void check(int v)\
    \ const {\n        if (v < 0 || v >= states()) throw std::out_of_range(\"automaton\
    \ state\");\n    }\n    Size letter(char c) const {\n        auto x = static_cast<Size>(alphabet_(c));\n\
    \        if (x >= Sigma) throw std::invalid_argument(\"character outside alphabet\"\
    );\n        return x;\n    }\n\npublic:\n    template<class Dict>\n    explicit\
    \ AhoCorasick(const Dict& patterns, Alphabet alphabet = {}) : alphabet_(std::move(alphabet))\
    \ {\n        for (const std::string_view p : patterns) {\n            int v =\
    \ 0;\n            for (char c : p) {\n                const auto x = letter(c);\n\
    \                if (!nodes_[v].next[x]) {\n                    if (nodes_.size()\
    \ >= Size(std::numeric_limits<int>::max()))\n                        throw std::length_error(\"\
    too many automaton states\");\n                    nodes_[v].next[x] = states();\n\
    \                    nodes_.emplace_back();\n                    nodes_.back().parent\
    \ = v;\n                }\n                v = nodes_[v].next[x];\n          \
    \  }\n            next_id_.push_back(nodes_[v].ids);\n            nodes_[v].ids\
    \ = terminals_.size();\n            terminals_.push_back(v);\n            lengths_.push_back(p.size());\n\
    \        }\n        for (int u : nodes_[0].next) if (u) bfs_.push_back(u);\n \
    \       for (Size i = 1; i < bfs_.size(); ++i) {\n            const auto v = bfs_[i],\
    \ f = nodes_[v].failure;\n            nodes_[v].output = nodes_[f].ids == none\
    \ ? nodes_[f].output : f;\n            for (Size x = 0; x < Sigma; ++x) {\n  \
    \              const int u = nodes_[v].next[x], w = nodes_[f].next[x];\n     \
    \           if (!u) nodes_[v].next[x] = w;\n                else {\n         \
    \           nodes_[u].failure = w;\n                    bfs_.push_back(u);\n \
    \               }\n            }\n        }\n    }\n\n    int states() const {\
    \ return static_cast<int>(nodes_.size()); }\n    int advance(int v, char c) const\
    \ { check(v); return nodes_[v].next[letter(c)]; }\n    int parent(int v) const\
    \ { check(v); return nodes_[v].parent; }\n    int failure(int v) const { check(v);\
    \ return nodes_[v].failure; }\n    int terminal_state(Size id) const { return\
    \ terminals_.at(id); }\n    const std::vector<int>& bfs_order() const { return\
    \ bfs_; }\n\n    template<class Visit>\n    void for_each_output(int v, Visit&&\
    \ visit) const {\n        check(v);\n        for (; v >= 0; v = nodes_[v].output)\n\
    \            for (auto id = nodes_[v].ids; id != none; id = next_id_[id]) visit(id);\n\
    \    }\n\n    template<class Visit>\n    void for_each_match(std::string_view\
    \ text, Visit&& visit) const {\n        int v = 0;\n        Size r = 0;\n    \
    \    auto output = [&](Size id) { visit(id, r - lengths_[id], r); };\n       \
    \ for_each_output(v, output);\n        for (char c : text) {\n            ++r;\n\
    \            v = advance(v, c);\n            for_each_output(v, output);\n   \
    \     }\n    }\n\n    std::vector<Size> occurrence_counts(std::string_view text)\
    \ const {\n        std::vector<Size> sum(nodes_.size());\n        int v = 0;\n\
    \        ++sum[0];\n        for (char c : text) {\n            v = advance(v,\
    \ c);\n            ++sum[v];\n        }\n        for (Size i = bfs_.size(); i\
    \ > 1; --i) {\n            const auto u = bfs_[i - 1];\n            sum[nodes_[u].failure]\
    \ += sum[u];\n        }\n        std::vector<Size> out;\n        out.reserve(terminals_.size());\n\
    \        for (int u : terminals_) out.push_back(sum[u]);\n        return out;\n\
    \    }\n};\n\n} // namespace eez::daily\n#line 5 \"daily/string/weighted_aho_corasick.hpp\"\
    \n#include <cstdint>\n#line 7 \"daily/string/weighted_aho_corasick.hpp\"\n#include\
    \ <string>\n#line 10 \"daily/string/weighted_aho_corasick.hpp\"\n\nnamespace eez::daily\
    \ {\n// Fixed dictionary, dynamic pattern weights (initially zero).\nclass WeightedAhoCorasick\
    \ {\n    using U = std::uint64_t;\n    AhoCorasick<> machine_;\n    std::vector<int>\
    \ in_, out_;\n    std::vector<U> own_, bit_;\n\n    static AhoCorasick<> make_machine(const\
    \ std::vector<std::string>& patterns) {\n        for (const auto& p : patterns)\
    \ if (p.empty()) throw std::invalid_argument(\"empty pattern\");\n        return\
    \ AhoCorasick<>(patterns);\n    }\n\n    void update(int pos, U delta) {\n   \
    \     for (auto i = std::size_t(pos) + 1; i < bit_.size(); i += i & (U(0) - i))\n\
    \            bit_[i] += delta;\n    }\n\n    U point(int state) const {\n    \
    \    U result = 0;\n        for (auto i = std::size_t(in_[state]) + 1; i; i &=\
    \ i - 1) result += bit_[i];\n        return result;\n    }\n\npublic:\n    using\
    \ Weight = std::int64_t;\n\n    explicit WeightedAhoCorasick(const std::vector<std::string>&\
    \ patterns)\n        : machine_(make_machine(patterns)), in_(states()), out_(states()),\
    \ own_(states()),\n          bit_(std::size_t(states()) + 1) {\n        // Euler\
    \ order of the failure tree, using first-child / next-sibling links.\n       \
    \ const int n = states();\n        std::vector<int> head(n, -1), next(n, -1),\
    \ stack{0};\n        for (int v = 1; v < n; ++v) {\n            const int p =\
    \ machine_.failure(v);\n            next[v] = head[p];\n            head[p] =\
    \ v;\n        }\n        int clock = 1;\n        while (!stack.empty()) {\n  \
    \          const int v = stack.back();\n            const int u = head[v];\n \
    \           if (u < 0) {\n                out_[v] = clock;\n                stack.pop_back();\n\
    \            } else {\n                head[v] = next[u];\n                in_[u]\
    \ = clock++;\n                stack.push_back(u);\n            }\n        }\n\
    \    }\n\n    int states() const { return machine_.states(); }\n    int advance(int\
    \ state, char c) const { return machine_.advance(state, c); }\n\n    // Outputs\
    \ must be representable by Weight. Internal arithmetic is modulo\n    // 2^64,\
    \ so e.g. adding INT64_MIN and subtracting it from a Fenwick cell is safe.\n \
    \   void add_weight(std::size_t id, Weight delta) {\n        const auto v = machine_.terminal_state(id);\n\
    \        const U d = static_cast<U>(delta);\n        own_[v] += d;\n        update(in_[v],\
    \ d);\n        update(out_[v], U(0) - d);\n    }\n\n    Weight terminal_weight(int\
    \ state) const {\n        if (state < 0 || state >= states()) throw std::out_of_range(\"\
    automaton state\");\n        return static_cast<Weight>(point(state));\n    }\n\
    \n    Weight score(std::string_view text) const {\n        int state = 0;\n  \
    \      U result = 0;\n        for (char c : text) {\n            state = advance(state,\
    \ c);\n            result += point(state);\n        }\n        return static_cast<Weight>(result);\n\
    \    }\n\n    // State IDs agree with advance(). A snapshot is not altered by\
    \ later updates.\n    std::vector<Weight> snapshot_terminal_weights() const {\n\
    \        std::vector<U> total(states());\n        const auto& bfs = machine_.bfs_order();\n\
    \        for (std::size_t i = 1; i < bfs.size(); ++i) {\n            const int\
    \ v = bfs[i];\n            total[v] = own_[v] + total[machine_.failure(v)];\n\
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
  - daily/string/AhoCorasick.hpp
  isVerificationFile: false
  path: tests/weighted_aho_corasick.cpp
  requiredBy: []
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/weighted_aho_corasick.cpp
layout: document
redirect_from:
- /library/tests/weighted_aho_corasick.cpp
- /library/tests/weighted_aho_corasick.cpp.html
title: tests/weighted_aho_corasick.cpp
---
