---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/daily_edit_distance_to_automaton.cpp
    title: tests/daily_edit_distance_to_automaton.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/string/EditDistanceToAutomaton.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/string/EditDistanceToAutomaton.hpp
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
    \      return std::nullopt;\n    }\n};\n\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/string/EditDistanceToAutomaton.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/string/EditDistanceToAutomaton.hpp.html\n\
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
    \      return std::nullopt;\n    }\n};\n\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/string/EditDistanceToAutomaton.hpp
  requiredBy:
  - tests/daily_edit_distance_to_automaton.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/string/EditDistanceToAutomaton.hpp
layout: document
title: "\u30AA\u30FC\u30C8\u30DE\u30C8\u30F3\u304C\u53D7\u7406\u3059\u308B\u8A9E\u3078\
  \u306E\u6700\u5C0F\u7DE8\u96C6"
---

## 問題

入力バイト列と決定性有限オートマトンに対して、挿入・削除・置換を各1回とし、受理されるいずれかの語への最小編集回数を求める。受理語と編集手順も復元する。

## API

- `eez::daily::EditDistanceToAutomaton(alphabet,transition,start,accepting)`：遷移表の列は重複のない `alphabet` の順。 行は状態、列はバイト。 `-1` は遷移なし。受理状態は0始まりIDの列で渡す。
  初期・受理・遷移先の状態番号が不正な場合、いずれかの行の長さが文字集合の長さと異なる、または文字集合の重複は `std::invalid_argument`。
- `query(text,traceback=true)`：述語ではなく最小 `cost` を返す。受理語がない場合は `nullopt`。復元を有効にすると `accepted` と `edits` を持つ。
- 操作は `keep`、`replace`、`erase`、`insert`。 `erase` の `byte` は消すバイト、それ以外は出力するバイト。復元を無効にすると両方の出力列は空。同じ最小費用の受理語や手順の中で、辞書順最小は保証しない。
  本文に文字集合外のバイトがあってもよい。削除するか、許された遷移のバイトへ置換する。

~~~cpp
#include "daily/string/EditDistanceToAutomaton.hpp"
#include <cassert>
#include <vector>
int main() {
    const std::size_t accepting[]{0};
    const eez::daily::EditDistanceToAutomaton index("ab", { {1, -1}, {-1, 0} }, 0, accepting);
    const auto r = index.query("aa");
    assert(r && r->cost == 1 && r->accepted == "ab");
}
~~~

## 計算量

入力長 $N$、状態数 $S$、文字数 $A$ として、受理状態列の長さを $F$ として構築時間 $O(S(A+1)+F)$。1照会は時間 $O((N+1)S(A+1))$、空間 $O((N+1)S)$。
入力位置と状態の直積で、編集コスト0・1の辺を最短路探索する。
