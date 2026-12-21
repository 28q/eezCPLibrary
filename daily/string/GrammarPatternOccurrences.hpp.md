---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/string/PrefixFunction.hpp
    title: "\u63A5\u982D\u8F9E\u95A2\u6570\u3068 KMP \u6587\u5B57\u5217\u691C\u7D22"
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/daily_text_grammar_and_packing.cpp
    title: tests/daily_text_grammar_and_packing.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/string/GrammarPatternOccurrences.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/string/GrammarPatternOccurrences.hpp
  bundledCode: "#line 2 \"daily/string/GrammarPatternOccurrences.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/string/GrammarPatternOccurrences.hpp.html\n\
    #line 2 \"daily/string/PrefixFunction.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/string/PrefixFunction.hpp.html\n\
    #include <cstddef>\n#include <numeric>\n#include <vector>\n\nnamespace eez::daily\
    \ {\n\ntemplate<class Seq>\nstd::vector<std::size_t> prefix_function(const Seq&\
    \ s) {\n    const std::size_t n = s.size();\n    std::vector<std::size_t> pi(n);\n\
    \    for (std::size_t i = 1; i < n; ++i) {\n        auto k = pi[i - 1];\n    \
    \    while (k && !(s[i] == s[k])) k = pi[k - 1];\n        if (s[i] == s[k]) ++k;\n\
    \        pi[i] = k;\n    }\n    return pi;\n}\n\ntemplate<class Text, class Pattern>\n\
    std::vector<std::size_t> kmp_occurrences(const Text& text, const Pattern& pattern)\
    \ {\n    const std::size_t n = text.size(), m = pattern.size();\n    if (!m) {\n\
    \        std::vector<std::size_t> out(n + 1);\n        std::iota(out.begin(),\
    \ out.end(), std::size_t{0});\n        return out;\n    }\n    if (m > n) return\
    \ {};\n    const auto pi = eez::daily::prefix_function(pattern);\n    std::vector<std::size_t>\
    \ out;\n    for (std::size_t i = 0, k = 0; i < n; ++i) {\n        while (k &&\
    \ !(text[i] == pattern[k])) k = pi[k - 1];\n        if (text[i] == pattern[k])\
    \ ++k;\n        if (k == m) {\n            out.push_back(i + 1 - m);\n       \
    \     k = pi[k - 1];\n        }\n    }\n    return out;\n}\n\n} // namespace eez::daily\n\
    #line 4 \"daily/string/GrammarPatternOccurrences.hpp\"\n#include <algorithm>\n\
    #include <array>\n#line 7 \"daily/string/GrammarPatternOccurrences.hpp\"\n#include\
    \ <cstdint>\n#include <limits>\n#include <string_view>\n#include <utility>\n#line\
    \ 12 \"daily/string/GrammarPatternOccurrences.hpp\"\n\nnamespace eez::daily {\n\
    \nclass GrammarPatternOccurrences {\npublic:\n    using NodeId = std::size_t;\n\
    \    struct Count {\n        std::uint64_t value = 0;\n        bool overflow =\
    \ false;\n        friend bool operator==(Count, Count) = default;\n    };\n  \
    \  struct StateResult { std::size_t state; Count matches; };\nprivate:\n    struct\
    \ Edge { std::size_t next; bool emits; };\n    using Effect = std::vector<StateResult>;\n\
    \    std::vector<std::array<Edge, 256>> step_;\n    std::vector<Effect> nodes_;\n\
    \    bool empty_pattern_;\n    static Count add(Count a, Count b) {\n        constexpr\
    \ auto max = std::numeric_limits<std::uint64_t>::max();\n        if (a.overflow\
    \ || b.overflow || b.value > max - a.value) return {max, true};\n        return\
    \ {a.value + b.value, false};\n    }\n    Effect identity() const {\n        Effect\
    \ out(step_.size());\n        for (std::size_t i = 0; i < out.size(); ++i) out[i]\
    \ = {i, {}};\n        return out;\n    }\n    static Effect compose(const Effect&\
    \ a, const Effect& b) {\n        Effect out(a.size());\n        for (std::size_t\
    \ i = 0; i < a.size(); ++i) {\n            const auto x = a[i], y = b[x.state];\n\
    \            out[i] = {y.state, add(x.matches, y.matches)};\n        }\n     \
    \   return out;\n    }\n    NodeId add_node(Effect effect) {\n        nodes_.push_back(std::move(effect));\n\
    \        return nodes_.size() - 1;\n    }\npublic:\n    explicit GrammarPatternOccurrences(std::string_view\
    \ p)\n        : step_(std::max<std::size_t>(p.size(), 1)), empty_pattern_(p.empty())\
    \ {\n        if (p.empty()) {\n            step_[0].fill({0, true});\n       \
    \     return;\n        }\n        const auto pi = prefix_function(p);\n      \
    \  for (std::size_t k = 0; k < p.size(); ++k)\n            for (unsigned c = 0;\
    \ c < 256; ++c) {\n                if (static_cast<unsigned char>(p[k]) == c)\n\
    \                    step_[k][c] = k + 1 == p.size() ? Edge{pi.back(), true} :\
    \ Edge{k + 1, false};\n                else step_[k][c] = k ? step_[pi[k - 1]][c]\
    \ : Edge{0, false};\n            }\n    }\n    std::size_t states() const { return\
    \ step_.size(); }\n    NodeId literal(std::string_view s) {\n        auto out\
    \ = identity();\n        for (auto& x : out) for (unsigned char c : s) {\n   \
    \         const auto edge = step_[x.state][c];\n            x.state = edge.next;\n\
    \            if (edge.emits) x.matches = add(x.matches, {1, false});\n       \
    \ }\n        return add_node(std::move(out));\n    }\n    NodeId concat(NodeId\
    \ left, NodeId right) {\n        return add_node(compose(nodes_.at(left), nodes_.at(right)));\n\
    \    }\n    NodeId repeat(NodeId node, std::uint64_t copies) {\n        auto x\
    \ = nodes_.at(node);\n        auto out = identity();\n        for (; copies; copies\
    \ >>= 1) {\n            if (copies & 1) out = compose(out, x);\n            if\
    \ (copies > 1) x = compose(x, x);\n        }\n        return add_node(std::move(out));\n\
    \    }\n    StateResult apply(NodeId node, std::size_t state) const {\n      \
    \  return nodes_.at(node).at(state);\n    }\n    Count occurrences(NodeId node)\
    \ const {\n        return add(apply(node, 0).matches, {empty_pattern_ ? std::uint64_t{1}\
    \ : std::uint64_t{0}, false});\n    }\n};\n\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/string/GrammarPatternOccurrences.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/string/GrammarPatternOccurrences.hpp.html\n\
    #include \"PrefixFunction.hpp\"\n#include <algorithm>\n#include <array>\n#include\
    \ <cstddef>\n#include <cstdint>\n#include <limits>\n#include <string_view>\n#include\
    \ <utility>\n#include <vector>\n\nnamespace eez::daily {\n\nclass GrammarPatternOccurrences\
    \ {\npublic:\n    using NodeId = std::size_t;\n    struct Count {\n        std::uint64_t\
    \ value = 0;\n        bool overflow = false;\n        friend bool operator==(Count,\
    \ Count) = default;\n    };\n    struct StateResult { std::size_t state; Count\
    \ matches; };\nprivate:\n    struct Edge { std::size_t next; bool emits; };\n\
    \    using Effect = std::vector<StateResult>;\n    std::vector<std::array<Edge,\
    \ 256>> step_;\n    std::vector<Effect> nodes_;\n    bool empty_pattern_;\n  \
    \  static Count add(Count a, Count b) {\n        constexpr auto max = std::numeric_limits<std::uint64_t>::max();\n\
    \        if (a.overflow || b.overflow || b.value > max - a.value) return {max,\
    \ true};\n        return {a.value + b.value, false};\n    }\n    Effect identity()\
    \ const {\n        Effect out(step_.size());\n        for (std::size_t i = 0;\
    \ i < out.size(); ++i) out[i] = {i, {}};\n        return out;\n    }\n    static\
    \ Effect compose(const Effect& a, const Effect& b) {\n        Effect out(a.size());\n\
    \        for (std::size_t i = 0; i < a.size(); ++i) {\n            const auto\
    \ x = a[i], y = b[x.state];\n            out[i] = {y.state, add(x.matches, y.matches)};\n\
    \        }\n        return out;\n    }\n    NodeId add_node(Effect effect) {\n\
    \        nodes_.push_back(std::move(effect));\n        return nodes_.size() -\
    \ 1;\n    }\npublic:\n    explicit GrammarPatternOccurrences(std::string_view\
    \ p)\n        : step_(std::max<std::size_t>(p.size(), 1)), empty_pattern_(p.empty())\
    \ {\n        if (p.empty()) {\n            step_[0].fill({0, true});\n       \
    \     return;\n        }\n        const auto pi = prefix_function(p);\n      \
    \  for (std::size_t k = 0; k < p.size(); ++k)\n            for (unsigned c = 0;\
    \ c < 256; ++c) {\n                if (static_cast<unsigned char>(p[k]) == c)\n\
    \                    step_[k][c] = k + 1 == p.size() ? Edge{pi.back(), true} :\
    \ Edge{k + 1, false};\n                else step_[k][c] = k ? step_[pi[k - 1]][c]\
    \ : Edge{0, false};\n            }\n    }\n    std::size_t states() const { return\
    \ step_.size(); }\n    NodeId literal(std::string_view s) {\n        auto out\
    \ = identity();\n        for (auto& x : out) for (unsigned char c : s) {\n   \
    \         const auto edge = step_[x.state][c];\n            x.state = edge.next;\n\
    \            if (edge.emits) x.matches = add(x.matches, {1, false});\n       \
    \ }\n        return add_node(std::move(out));\n    }\n    NodeId concat(NodeId\
    \ left, NodeId right) {\n        return add_node(compose(nodes_.at(left), nodes_.at(right)));\n\
    \    }\n    NodeId repeat(NodeId node, std::uint64_t copies) {\n        auto x\
    \ = nodes_.at(node);\n        auto out = identity();\n        for (; copies; copies\
    \ >>= 1) {\n            if (copies & 1) out = compose(out, x);\n            if\
    \ (copies > 1) x = compose(x, x);\n        }\n        return add_node(std::move(out));\n\
    \    }\n    StateResult apply(NodeId node, std::size_t state) const {\n      \
    \  return nodes_.at(node).at(state);\n    }\n    Count occurrences(NodeId node)\
    \ const {\n        return add(apply(node, 0).matches, {empty_pattern_ ? std::uint64_t{1}\
    \ : std::uint64_t{0}, false});\n    }\n};\n\n} // namespace eez::daily\n"
  dependsOn:
  - daily/string/PrefixFunction.hpp
  isVerificationFile: false
  path: daily/string/GrammarPatternOccurrences.hpp
  requiredBy:
  - tests/daily_text_grammar_and_packing.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/string/GrammarPatternOccurrences.hpp
layout: document
title: "\u9023\u7D50\u6587\u6CD5\u3067\u5727\u7E2E\u3055\u308C\u305F\u5217\u306E\u30D1\
  \u30BF\u30FC\u30F3\u51FA\u73FE\u6570"
---

## 問題

固定パターンに対して、リテラル・連結・反復の組合せで表した長いバイト列に含まれる出現を、圧縮を解かずに数える。
連結の境界をまたぐ出現や、位置の重なった出現も数える。

## API

- `eez::daily::GrammarPatternOccurrences(p)`：照合器を作る。 `literal(s)`、`concat(left,right)`、`repeat(node,copies)`：登録済みの列を使って次の列を作り、IDを返す。 `copies` は64ビット符号なし。
- `occurrences(node)`：列全体の出現回数。空パターンの場合は、先頭を含めた全境界を数える。
- `apply(node,state)`：KMP状態から列を読んだ後の状態と、読み取り中に終わった出現の個数。空パターンでは開始時点の境界を含めない。
- 回数が `UINT64_MAX` を厳密に超えた場合にだけ `overflow` が真となり、`value` は飽和する。展開長自体に64ビット上限はない。

~~~cpp
#include "daily/string/GrammarPatternOccurrences.hpp"
#include <cassert>
int main() {
    eez::daily::GrammarPatternOccurrences index("aba");
    const auto root = index.repeat(index.literal("ab"), 1000000000);
    assert(index.occurrences(root).value == 999999999);
}
~~~

## 計算量

$M=\max(1,|P|)$ とする。初期構築は時間・空間 $O(256M)$。
長さ $L$ のリテラルは $O(M(L+1))$、連結は $O(M)$、回数 $C$ の反復は $O(M(1+\log(C+1)))$。
各登録列は $O(M)$ 領域、出現数と状態の照会は $O(1)$。
