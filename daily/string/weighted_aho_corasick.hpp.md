---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: daily/string/AhoCorasick.hpp
    title: "\u8907\u6570\u30D1\u30BF\u30FC\u30F3\u306E\u7167\u5408\uFF08Aho\u2013\
      Corasick\uFF09"
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/weighted_aho_corasick.cpp
    title: tests/weighted_aho_corasick.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/string/weighted_aho_corasick.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/string/weighted_aho_corasick.hpp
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
    \    }\n};\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/string/weighted_aho_corasick.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/string/weighted_aho_corasick.hpp.html\n\
    #include \"AhoCorasick.hpp\"\n#include <cstddef>\n#include <cstdint>\n#include\
    \ <stdexcept>\n#include <string>\n#include <string_view>\n#include <vector>\n\n\
    namespace eez::daily {\n// Fixed dictionary, dynamic pattern weights (initially\
    \ zero).\nclass WeightedAhoCorasick {\n    using U = std::uint64_t;\n    AhoCorasick<>\
    \ machine_;\n    std::vector<int> in_, out_;\n    std::vector<U> own_, bit_;\n\
    \n    static AhoCorasick<> make_machine(const std::vector<std::string>& patterns)\
    \ {\n        for (const auto& p : patterns) if (p.empty()) throw std::invalid_argument(\"\
    empty pattern\");\n        return AhoCorasick<>(patterns);\n    }\n\n    void\
    \ update(int pos, U delta) {\n        for (auto i = std::size_t(pos) + 1; i <\
    \ bit_.size(); i += i & (U(0) - i))\n            bit_[i] += delta;\n    }\n\n\
    \    U point(int state) const {\n        U result = 0;\n        for (auto i =\
    \ std::size_t(in_[state]) + 1; i; i &= i - 1) result += bit_[i];\n        return\
    \ result;\n    }\n\npublic:\n    using Weight = std::int64_t;\n\n    explicit\
    \ WeightedAhoCorasick(const std::vector<std::string>& patterns)\n        : machine_(make_machine(patterns)),\
    \ in_(states()), out_(states()), own_(states()),\n          bit_(std::size_t(states())\
    \ + 1) {\n        // Euler order of the failure tree, using first-child / next-sibling\
    \ links.\n        const int n = states();\n        std::vector<int> head(n, -1),\
    \ next(n, -1), stack{0};\n        for (int v = 1; v < n; ++v) {\n            const\
    \ int p = machine_.failure(v);\n            next[v] = head[p];\n            head[p]\
    \ = v;\n        }\n        int clock = 1;\n        while (!stack.empty()) {\n\
    \            const int v = stack.back();\n            const int u = head[v];\n\
    \            if (u < 0) {\n                out_[v] = clock;\n                stack.pop_back();\n\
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
    \    }\n};\n} // namespace eez::daily\n"
  dependsOn:
  - daily/string/AhoCorasick.hpp
  isVerificationFile: false
  path: daily/string/weighted_aho_corasick.hpp
  requiredBy:
  - tests/weighted_aho_corasick.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/string/weighted_aho_corasick.hpp
layout: document
title: "\u52D5\u7684\u91CD\u307F\u4ED8\u304D Aho\u2013Corasick"
---

固定辞書に対してパターンごとの重みを更新し、テキスト中の全出現の重みを合計します。
同じパターンの重なる出現も数えます。辞書内に同じ文字列が複数ある場合は、
入力順の ID ごとに独立に重みを加えます。状態別の重みは文字列 DP にも利用できます。

## API

ヘッダー: `daily/string/weighted_aho_corasick.hpp`
名前空間: `eez::daily`

- `WeightedAhoCorasick(const std::vector<std::string>& patterns)`:
  辞書を構築します。各パターンは小文字 `a`–`z` の空でない文字列、初期重みはすべて 0 です。
  空の辞書も扱えます。辞書と状態 ID は構築後に変わりません。
- `add_weight(std::size_t id, Weight delta)`:
  0 始まりのパターン ID の重みに符号付きの差分を加えます。
- `states() -> int`: 状態数。状態 ID は `[0, states())`、初期状態は 0 です。
- `advance(int state, char c) -> int`: 現在の状態で小文字を 1 文字読み込んだ次の状態を返します。
- `terminal_weight(int state) -> Weight`: 現在の重みで、この状態で末尾一致する全パターンの重みを返します。
- `score(std::string_view text) -> Weight`: 初期状態から読み、各文字位置の末尾一致重みを合計します。
  空文字列の場合は 0 です。
- `snapshot_terminal_weights() -> std::vector<Weight>`:
  全状態の末尾一致重みを状態 ID 順に返します。後続の更新は取得済みの配列に反映されません。

ストリームの途中で重みを変えても状態 ID はそのまま使えます。
更新後の問い合わせには新しい重みが反映されますが、過去に処理した位置の値は遡及して変わりません。
たとえば `ab` を読み進めている途中でパターン `ab` の重みを変え、
次の文字で一致が終了したときは新しい重みを使います。

`Weight` は `std::int64_t` です。問い合わせが返す数学的な値は符号付き 64 bit に収まるものとします。
スナップショットでは全要素にこの条件が必要です。範囲外を検出する API ではありません。
内部加減算は符号なし 64 bit で行うため、Fenwick 木の差分や途中の合計には符号付きオーバーフローが生じません。
空のパターン・範囲外の文字には `std::invalid_argument`、
不正な状態・パターン ID には `std::out_of_range` を送出します。

## 計算量

パターン総長を (M)、パターン数を (P)、状態数を (V) とします。

- 構築: 時間 `O(M+V)`、領域 `O(V+P)`
- 重みの加算・単一状態の重み取得: `O(log V)`
- 1 文字の遷移: `O(1)`
- テキスト全体のスコア: `O(|text| log V)`
- 全状態のスナップショット: `O(V)`

パターンが状態の末尾で一致する条件は、その終端状態が失敗リンク木上で祖先になることです。
したがって、パターン重みの更新は失敗リンク木の部分木への区間加算、
単一状態の重み取得は点問い合わせで実現できます。
一括取得では失敗リンクを BFS 順にたどり、親の合計を子へ伝播します。

[Codeforces 163E](https://codeforces.com/problemset/problem/163/E) は、
各パターンを重み 0 または 1 に限定した応用例です。

### 使用例

```cpp
#include "daily/string/weighted_aho_corasick.hpp"

int main() {
    eez::daily::WeightedAhoCorasick ac({"a", "a", "aa"});
    ac.add_weight(0, 2);
    ac.add_weight(1, -1);
    ac.add_weight(2, 3);
    // a が 3 回、aa が重なって 2 回出現する。
    return ac.score("aaa") == 9 ? 0 : 1;
}
```
