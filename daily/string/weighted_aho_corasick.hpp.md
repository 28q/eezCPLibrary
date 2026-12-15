---
data:
  _extendedDependsOn: []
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
    - https://github.com/28q/eezCPLibrary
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
    \    }\n};\n} // namespace eez::daily\n"
  code: "#pragma once\n// eez CP Library: https://github.com/28q/eezCPLibrary\n#include\
    \ <array>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n#include\
    \ <stdexcept>\n#include <string>\n#include <string_view>\n#include <vector>\n\n\
    namespace eez::daily {\n// Fixed dictionary, dynamic pattern weights (initially\
    \ zero).\nclass WeightedAhoCorasick {\n    using U = std::uint64_t;\n    struct\
    \ Node {\n        std::array<int, 26> next{};\n        int failure = 0, in = 0,\
    \ out = 0;\n        U own = 0;\n    };\n    std::vector<Node> trie_{1};\n    std::vector<int>\
    \ terminal_, bfs_;\n    std::vector<U> bit_;\n\n    static int letter(char c)\
    \ {\n        if (c < 'a' || c > 'z') throw std::invalid_argument(\"expected lowercase\
    \ Latin letter\");\n        return c - 'a';\n    }\n\n    void check_state(int\
    \ state) const {\n        if (state < 0 || static_cast<std::size_t>(state) >=\
    \ trie_.size())\n            throw std::out_of_range(\"automaton state\");\n \
    \   }\n\n    void update(int pos, U delta) {\n        for (auto i = std::size_t(pos)\
    \ + 1; i < bit_.size(); i += i & (U(0) - i))\n            bit_[i] += delta;\n\
    \    }\n\n    U point(int state) const {\n        U result = 0;\n        for (auto\
    \ i = std::size_t(trie_[state].in) + 1; i; i &= i - 1) result += bit_[i];\n  \
    \      return result;\n    }\n\npublic:\n    using Weight = std::int64_t;\n\n\
    \    explicit WeightedAhoCorasick(const std::vector<std::string>& patterns) {\n\
    \        terminal_.reserve(patterns.size());\n        for (const auto& p : patterns)\
    \ {\n            if (p.empty()) throw std::invalid_argument(\"empty pattern\"\
    );\n            int v = 0;\n            for (char c : p) {\n                const\
    \ int x = letter(c);\n                if (!trie_[v].next[x]) {\n             \
    \       if (trie_.size() >= std::size_t(std::numeric_limits<int>::max()))\n  \
    \                      throw std::length_error(\"too many automaton states\");\n\
    \                    const int u = static_cast<int>(trie_.size());\n         \
    \           trie_.emplace_back();\n                    trie_[v].next[x] = u;\n\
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
    \    }\n};\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/string/weighted_aho_corasick.hpp
  requiredBy:
  - tests/weighted_aho_corasick.cpp
  timestamp: '2026-12-15 22:55:11+09:00'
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

- 構築: 時間 `O(M + 26V)`、領域 `O(26V + P)`
- 重みの加算・単一状態の重み取得: `O(log(V+1))`
- 1 文字の遷移: `O(1)`
- テキスト全体のスコア: `O(|text| log(V+1))`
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
