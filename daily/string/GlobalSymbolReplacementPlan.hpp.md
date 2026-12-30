---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/daily_global_symbol_replacement.cpp
    title: tests/daily_global_symbol_replacement.cpp
  - icon: ':warning:'
    path: tests/daily_global_symbol_replacement_usaco.cpp
    title: tests/daily_global_symbol_replacement_usaco.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/string/GlobalSymbolReplacementPlan.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/string/GlobalSymbolReplacementPlan.hpp
  bundledCode: "#line 2 \"daily/string/GlobalSymbolReplacementPlan.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/string/GlobalSymbolReplacementPlan.hpp.html\n\
    #include <array>\n#include <cstddef>\n#include <limits>\n#include <optional>\n\
    #include <span>\n#include <string_view>\n#include <utility>\n#include <vector>\n\
    \nnamespace eez::daily {\nnamespace global_symbol_replacement_detail {\nusing\
    \ IdMoves = std::vector<std::pair<int, int>>;\n\n// f[x] is the unique final label\
    \ required for positions originally labeled x;\n// -1 denotes a symbol absent\
    \ from the source.\ninline std::optional<IdMoves> schedule(const std::vector<int>&\
    \ f) {\n    const int k = static_cast<int>(f.size());\n    std::vector<int> indeg(k),\
    \ pred(k), peel;\n    std::vector<unsigned char> target(k), done(k);\n    for\
    \ (int x = 0; x < k; ++x) if (f[x] >= 0) {\n        target[f[x]] = true;\n   \
    \     if (f[x] != x) ++indeg[f[x]];\n    }\n    int spare = -1;\n    for (int\
    \ x = 0; x < k; ++x) {\n        if (!target[x]) spare = x;\n        if (!indeg[x])\
    \ peel.push_back(x);\n    }\n    for (std::size_t i = 0; i < peel.size(); ++i)\
    \ {\n        const int x = peel[i], y = f[x];\n        if (y >= 0 && y != x &&\
    \ !--indeg[y]) peel.push_back(y);\n    }\n    // Exactly the vertices in nontrivial\
    \ cycles survive the peel.\n    for (int x = 0; x < k; ++x) if (indeg[x]) pred[f[x]]\
    \ = x;\n    IdMoves ops;\n    auto unwind = [&](int entry, int buffer) {\n   \
    \     int hole = pred[entry];\n        ops.emplace_back(hole, buffer);\n     \
    \   while (hole != entry) {\n            done[hole] = true;\n            ops.emplace_back(pred[hole],\
    \ hole);\n            hole = pred[hole];\n        }\n        done[entry] = true;\n\
    \        ops.emplace_back(buffer, entry);\n    };\n    // An incoming x->y is\
    \ a free buffer: x and pred[y] have the same goal.\n    for (int x : peel) {\n\
    \        const int y = f[x];\n        if (y >= 0 && indeg[y] && !done[y]) {\n\
    \            unwind(y, x);\n            done[x] = true;\n        }\n    }\n  \
    \  // Send all remaining tree vertices after their destinations are settled.\n\
    \    for (auto it = peel.rbegin(); it != peel.rend(); ++it) {\n        const int\
    \ x = *it;\n        if (!done[x] && f[x] >= 0 && f[x] != x) ops.emplace_back(x,\
    \ f[x]);\n    }\n    // A symbol missing in the target is now empty. Reuse it\
    \ for pure cycles.\n    for (int x = 0; x < k; ++x) if (indeg[x] && !done[x])\
    \ {\n        if (spare < 0) return std::nullopt;\n        unwind(x, spare);\n\
    \    }\n    return ops;\n}\n} // namespace global_symbol_replacement_detail\n\n\
    // Return a shortest sequence of global replacements x->y over labels [0,k).\n\
    inline std::optional<std::vector<std::pair<int, int>>> global_symbol_replacement_plan(\n\
    \    std::span<const int> source, std::span<const int> target, int k) {\n    if\
    \ (k < 0 || source.size() != target.size()) return std::nullopt;\n    std::vector<int>\
    \ f(k, -1);\n    for (std::size_t i = 0; i < source.size(); ++i) {\n        const\
    \ int x = source[i], y = target[i];\n        if (x < 0 || x >= k || y < 0 || y\
    \ >= k || (f[x] >= 0 && f[x] != y))\n            return std::nullopt;\n      \
    \  f[x] = y;\n    }\n    return global_symbol_replacement_detail::schedule(f);\n\
    }\n\n// Byte strings, explicit distinct allowed symbols (including any temporary\
    \ symbol).\ninline std::optional<std::vector<std::pair<char, char>>> global_symbol_replacement_plan(\n\
    \    std::string_view source, std::string_view target, std::string_view alphabet)\
    \ {\n    if (source.size() != target.size()) return std::nullopt;\n    std::array<int,\
    \ std::size_t{1} + std::numeric_limits<unsigned char>::max()> id;\n    id.fill(-1);\n\
    \    for (std::size_t j = 0; j < alphabet.size(); ++j) {\n        int& v = id[static_cast<unsigned\
    \ char>(alphabet[j])];\n        if (v >= 0) return std::nullopt;\n        v =\
    \ static_cast<int>(j);\n    }\n    std::vector<int> f(alphabet.size(), -1);\n\
    \    for (std::size_t i = 0; i < source.size(); ++i) {\n        const int x =\
    \ id[static_cast<unsigned char>(source[i])];\n        const int y = id[static_cast<unsigned\
    \ char>(target[i])];\n        if (x < 0 || y < 0 || (f[x] >= 0 && f[x] != y))\
    \ return std::nullopt;\n        f[x] = y;\n    }\n    const auto ids = global_symbol_replacement_detail::schedule(f);\n\
    \    if (!ids) return std::nullopt;\n    std::vector<std::pair<char, char>> ret;\n\
    \    ret.reserve(ids->size());\n    for (auto [x, y] : *ids) ret.emplace_back(alphabet[x],\
    \ alphabet[y]);\n    return ret;\n}\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/string/GlobalSymbolReplacementPlan.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/string/GlobalSymbolReplacementPlan.hpp.html\n\
    #include <array>\n#include <cstddef>\n#include <limits>\n#include <optional>\n\
    #include <span>\n#include <string_view>\n#include <utility>\n#include <vector>\n\
    \nnamespace eez::daily {\nnamespace global_symbol_replacement_detail {\nusing\
    \ IdMoves = std::vector<std::pair<int, int>>;\n\n// f[x] is the unique final label\
    \ required for positions originally labeled x;\n// -1 denotes a symbol absent\
    \ from the source.\ninline std::optional<IdMoves> schedule(const std::vector<int>&\
    \ f) {\n    const int k = static_cast<int>(f.size());\n    std::vector<int> indeg(k),\
    \ pred(k), peel;\n    std::vector<unsigned char> target(k), done(k);\n    for\
    \ (int x = 0; x < k; ++x) if (f[x] >= 0) {\n        target[f[x]] = true;\n   \
    \     if (f[x] != x) ++indeg[f[x]];\n    }\n    int spare = -1;\n    for (int\
    \ x = 0; x < k; ++x) {\n        if (!target[x]) spare = x;\n        if (!indeg[x])\
    \ peel.push_back(x);\n    }\n    for (std::size_t i = 0; i < peel.size(); ++i)\
    \ {\n        const int x = peel[i], y = f[x];\n        if (y >= 0 && y != x &&\
    \ !--indeg[y]) peel.push_back(y);\n    }\n    // Exactly the vertices in nontrivial\
    \ cycles survive the peel.\n    for (int x = 0; x < k; ++x) if (indeg[x]) pred[f[x]]\
    \ = x;\n    IdMoves ops;\n    auto unwind = [&](int entry, int buffer) {\n   \
    \     int hole = pred[entry];\n        ops.emplace_back(hole, buffer);\n     \
    \   while (hole != entry) {\n            done[hole] = true;\n            ops.emplace_back(pred[hole],\
    \ hole);\n            hole = pred[hole];\n        }\n        done[entry] = true;\n\
    \        ops.emplace_back(buffer, entry);\n    };\n    // An incoming x->y is\
    \ a free buffer: x and pred[y] have the same goal.\n    for (int x : peel) {\n\
    \        const int y = f[x];\n        if (y >= 0 && indeg[y] && !done[y]) {\n\
    \            unwind(y, x);\n            done[x] = true;\n        }\n    }\n  \
    \  // Send all remaining tree vertices after their destinations are settled.\n\
    \    for (auto it = peel.rbegin(); it != peel.rend(); ++it) {\n        const int\
    \ x = *it;\n        if (!done[x] && f[x] >= 0 && f[x] != x) ops.emplace_back(x,\
    \ f[x]);\n    }\n    // A symbol missing in the target is now empty. Reuse it\
    \ for pure cycles.\n    for (int x = 0; x < k; ++x) if (indeg[x] && !done[x])\
    \ {\n        if (spare < 0) return std::nullopt;\n        unwind(x, spare);\n\
    \    }\n    return ops;\n}\n} // namespace global_symbol_replacement_detail\n\n\
    // Return a shortest sequence of global replacements x->y over labels [0,k).\n\
    inline std::optional<std::vector<std::pair<int, int>>> global_symbol_replacement_plan(\n\
    \    std::span<const int> source, std::span<const int> target, int k) {\n    if\
    \ (k < 0 || source.size() != target.size()) return std::nullopt;\n    std::vector<int>\
    \ f(k, -1);\n    for (std::size_t i = 0; i < source.size(); ++i) {\n        const\
    \ int x = source[i], y = target[i];\n        if (x < 0 || x >= k || y < 0 || y\
    \ >= k || (f[x] >= 0 && f[x] != y))\n            return std::nullopt;\n      \
    \  f[x] = y;\n    }\n    return global_symbol_replacement_detail::schedule(f);\n\
    }\n\n// Byte strings, explicit distinct allowed symbols (including any temporary\
    \ symbol).\ninline std::optional<std::vector<std::pair<char, char>>> global_symbol_replacement_plan(\n\
    \    std::string_view source, std::string_view target, std::string_view alphabet)\
    \ {\n    if (source.size() != target.size()) return std::nullopt;\n    std::array<int,\
    \ std::size_t{1} + std::numeric_limits<unsigned char>::max()> id;\n    id.fill(-1);\n\
    \    for (std::size_t j = 0; j < alphabet.size(); ++j) {\n        int& v = id[static_cast<unsigned\
    \ char>(alphabet[j])];\n        if (v >= 0) return std::nullopt;\n        v =\
    \ static_cast<int>(j);\n    }\n    std::vector<int> f(alphabet.size(), -1);\n\
    \    for (std::size_t i = 0; i < source.size(); ++i) {\n        const int x =\
    \ id[static_cast<unsigned char>(source[i])];\n        const int y = id[static_cast<unsigned\
    \ char>(target[i])];\n        if (x < 0 || y < 0 || (f[x] >= 0 && f[x] != y))\
    \ return std::nullopt;\n        f[x] = y;\n    }\n    const auto ids = global_symbol_replacement_detail::schedule(f);\n\
    \    if (!ids) return std::nullopt;\n    std::vector<std::pair<char, char>> ret;\n\
    \    ret.reserve(ids->size());\n    for (auto [x, y] : *ids) ret.emplace_back(alphabet[x],\
    \ alphabet[y]);\n    return ret;\n}\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/string/GlobalSymbolReplacementPlan.hpp
  requiredBy:
  - tests/daily_global_symbol_replacement.cpp
  - tests/daily_global_symbol_replacement_usaco.cpp
  timestamp: '2026-12-24 00:53:51+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/string/GlobalSymbolReplacementPlan.hpp
layout: document
title: "\u540C\u4E00\u8A18\u53F7\u306E\u5168\u51FA\u73FE\u3092\u4E00\u62EC\u7F6E\u63DB\
  \u3059\u308B\u6700\u5C0F\u5217\u5909\u63DB\u56DE\u6570"
---

## 問題

列 $P,Q$ と使用可能な記号集合が与えられる。1 手で記号 $x,y$ を選び、現在 $x$ である**すべての位置**を同時に $y$ にする。$P$ を $Q$ に変えられるかを判定し、可能なら最短の置換手順を求める。

使える記号が `a,b` しかない場合、`ab` を `ba` にはできない。一方、控えの記号 `c` があれば `a→c, b→a, c→b` の 3 手で入れ替えられる。

## API

- `global_symbol_replacement_plan(P, Q, k)`：整数列を `span<const int>` として渡す。使用可能な記号は $0,\ldots,k-1$。結果は `optional<vector<pair<int,int>>>`。
- `global_symbol_replacement_plan(P, Q, alphabet)`：3 引数を `string_view` として渡す。アルファベットは使えるバイト値を**重複なく**並べたもの。結果は `optional<vector<pair<char,char>>>`。文字列中に出現しない予備記号も指定できる。

返り値の `(x,y)` を先頭から順に実行する。要素数が最小手数。長さ不一致、範囲外の記号、不正なアルファベット、変換不能は `nullopt`。同じ有効な列同士は空の手順になる。

~~~cpp
#include "daily/string/GlobalSymbolReplacementPlan.hpp"
#include <algorithm>
#include <cassert>
#include <string>
int main() {
    std::string s = "abc";
    const auto p = eez::daily::global_symbol_replacement_plan(s, "baa", "abc");
    assert(p && p->size() == 3);
    for (auto [x,y] : *p) std::replace(s.begin(), s.end(), x, y);
    assert(s == "baa");
}
~~~

## 判定・最小手数

元の同じ記号は一度も分離できない。そのため「$P$ の記号 $x$ は $Q$ のどの記号になるか」が一意でなければ不可能。対応を $x\to f(x)$ の有向辺とし、自己ループを除く。

このグラフで、非自明な辺数を $E$、外から辺が入らない長さ 2 以上の閉路の個数を $C$ とする。可能なとき最小手数は $E+C$。

- 木状の部分は、行き先の処理を済ませてから一斉置換すれば各辺に 1 手で足りる。
- 閉路の頂点 $a$ に外から $w\to a$ が入るなら、閉路上の直前の記号 $z$ と $w$ は同じ目標を持つ。最初に $z\to w$ とまとめ、空いた $z$ から閉路を逆順に埋め、最後に $w\to a$ とする。余分な 1 手は不要。
- 純粋な閉路は空の記号を経由して処理する。前の二種類を処理した後なら、$Q$ にない記号は空で、何個の閉路にも使い回せる。そのような記号がなく非自明な純粋閉路が残れば、全記号を使った非恒等な置換となり、最初の変更で種類数が減るので不可能。

下界として、各非自明な辺の元記号は少なくとも 1 回、自分が最初にいた位置のラベルから動く必要がある。純粋閉路の各目標は他の元記号と共有されないため、閉路の中身を初めて動かす 1 手では、どの占有済み記号ともまとめられず、空き記号に退避するしかない。そのグループを改めて動かす 1 手は他の元記号の初回移動と兼ねられない。上の手順はこの下界を達成する。

## 計算量・関連問題

列長 $N$、使用可能な記号数 $K$ に対し、時間 $O(N+K)$、入力以外の領域 $O(K)$。入次数 0 の記号を取り除くと閉路だけが残り、再帰は不要。
[USACO 2023 January Silver: Find and Replace](https://usaco.org/index.php?cpid=1278&page=viewproblem2) は英字 52 種類で最小手数を求める場合。[公式解説](https://usaco.org/current/data/sol_prob1_silver_jan23.html)も参照。
