---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/rollback_mo.cpp
    title: tests/rollback_mo.cpp
  _extendedVerifiedWith:
  - icon: ':heavy_check_mark:'
    path: verify/verify-yosupo-ds/yosupo-static-range-mode-query.test.cpp
    title: verify/verify-yosupo-ds/yosupo-static-range-mode-query.test.cpp
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':heavy_check_mark:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/RollbackMo.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/RollbackMo.hpp
  bundledCode: "#line 2 \"daily/algorithm/RollbackMo.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/RollbackMo.hpp.html\n\
    \n#include <algorithm>\n#include <cassert>\n#include <cmath>\n#include <cstddef>\n\
    #include <span>\n\n#include <utility>\n#include <vector>\n\nnamespace eez::daily\
    \ {\n\n// State starts empty. answer(id) records the answer without changing the\n\
    // represented sequence; those outputs must survive rollback.\ntemplate<class\
    \ State>\nvoid rollback_mo(int n, std::span<const std::pair<int,int>> ranges,\
    \ State& state) {\n    assert(n >= 0);\n    if (ranges.empty()) return;\n    const\
    \ int width = std::max(1, int(n / std::sqrt(ranges.size())));\n    struct Query\
    \ { int l, r, block; std::size_t id; };\n    std::vector<Query> pending;\n   \
    \ pending.reserve(ranges.size());\n    const auto empty = state.snapshot();\n\
    \    for (std::size_t id = 0; id < ranges.size(); ++id) {\n        const auto\
    \ [l, r] = ranges[id];\n        assert(0 <= l && l <= r && r <= n);\n        if\
    \ (l == r || l / width == (r-1) / width) {\n            for (int i = l; i < r;\
    \ ++i) state.add_right(i);\n            state.answer(id);\n            state.rollback(empty);\n\
    \        } else {\n            pending.push_back({l, r, l / width, id});\n   \
    \     }\n    }\n    std::sort(pending.begin(), pending.end(), [](const Query&\
    \ a, const Query& b) {\n        if (a.block != b.block) return a.block < b.block;\n\
    \        if (a.r != b.r) return a.r < b.r;\n        return a.id < b.id;\n    });\n\
    \    int block = -1, boundary = 0, right = 0;\n    for (const auto& q : pending)\
    \ {\n        if (q.block != block) {\n            state.rollback(empty);\n   \
    \         block = q.block;\n            // A crossing query guarantees that boundary\
    \ <= n.\n            boundary = right = (block + 1) * width;\n        }\n    \
    \    while (right < q.r) state.add_right(right++);\n        const auto suffix\
    \ = state.snapshot();\n        for (int i = boundary; i > q.l;) state.add_left(--i);\n\
    \        state.answer(q.id);\n        state.rollback(suffix);\n    }\n    state.rollback(empty);\n\
    }\n\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/RollbackMo.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/RollbackMo.hpp.html\n\n\
    #include <algorithm>\n#include <cassert>\n#include <cmath>\n#include <cstddef>\n\
    #include <span>\n\n#include <utility>\n#include <vector>\n\nnamespace eez::daily\
    \ {\n\n// State starts empty. answer(id) records the answer without changing the\n\
    // represented sequence; those outputs must survive rollback.\ntemplate<class\
    \ State>\nvoid rollback_mo(int n, std::span<const std::pair<int,int>> ranges,\
    \ State& state) {\n    assert(n >= 0);\n    if (ranges.empty()) return;\n    const\
    \ int width = std::max(1, int(n / std::sqrt(ranges.size())));\n    struct Query\
    \ { int l, r, block; std::size_t id; };\n    std::vector<Query> pending;\n   \
    \ pending.reserve(ranges.size());\n    const auto empty = state.snapshot();\n\
    \    for (std::size_t id = 0; id < ranges.size(); ++id) {\n        const auto\
    \ [l, r] = ranges[id];\n        assert(0 <= l && l <= r && r <= n);\n        if\
    \ (l == r || l / width == (r-1) / width) {\n            for (int i = l; i < r;\
    \ ++i) state.add_right(i);\n            state.answer(id);\n            state.rollback(empty);\n\
    \        } else {\n            pending.push_back({l, r, l / width, id});\n   \
    \     }\n    }\n    std::sort(pending.begin(), pending.end(), [](const Query&\
    \ a, const Query& b) {\n        if (a.block != b.block) return a.block < b.block;\n\
    \        if (a.r != b.r) return a.r < b.r;\n        return a.id < b.id;\n    });\n\
    \    int block = -1, boundary = 0, right = 0;\n    for (const auto& q : pending)\
    \ {\n        if (q.block != block) {\n            state.rollback(empty);\n   \
    \         block = q.block;\n            // A crossing query guarantees that boundary\
    \ <= n.\n            boundary = right = (block + 1) * width;\n        }\n    \
    \    while (right < q.r) state.add_right(right++);\n        const auto suffix\
    \ = state.snapshot();\n        for (int i = boundary; i > q.l;) state.add_left(--i);\n\
    \        state.answer(q.id);\n        state.rollback(suffix);\n    }\n    state.rollback(empty);\n\
    }\n\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/RollbackMo.hpp
  requiredBy:
  - tests/rollback_mo.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_ALL_AC
  verifiedWith:
  - verify/verify-yosupo-ds/yosupo-static-range-mode-query.test.cpp
documentation_of: daily/algorithm/RollbackMo.hpp
layout: document
title: "\u8FFD\u52A0\u30FB\u30ED\u30FC\u30EB\u30D0\u30C3\u30AF\u3067\u533A\u9593\u30AF\
  \u30A8\u30EA\u3092\u51E6\u7406\u3059\u308B (Rollback Mo)"
---

更新のない数列と区間の一覧に対し、窓の左右への追加と巻き戻しだけで、各区間の集計結果を求める。
左右を区別できるため、区間内で値の並ぶ順序が結果に影響する場合にも使えます。
区間最頻値など、任意の削除よりも追加と巻き戻しのほうが簡単な集計が対象です。

## API

```cpp
template<class State>
void rollback_mo(int n,
                 std::span<const std::pair<int, int>> ranges,
                 State& state);
```

名前空間は `eez::daily` です。各クエリは半開区間 `[l,r)` で、
`0 <= l <= r <= n` と `n >= 0` が前提。空区間も可。入力範囲を例外で検査する API ではない。

`state` は空の状態で渡してください。次のメソッドを定義します。

| メソッド | 意味 |
| --- | --- |
| `snapshot()` | 現在の状態を識別する印を値で返す |
| `rollback(mark)` | 指定の印まで巻き戻す。既に同じ状態なら何もしない |
| `add_left(int i)` | 位置 i の要素を列の左端に追加 |
| `add_right(int i)` | 位置 i の要素を列の右端に追加 |
| `answer(std::size_t id)` | 入力順で 0 始まりの id の答えを記録 |

スナップショットは、その状態が履歴に残っている限り繰り返し使えます。
追加の履歴長を印として返し、巻き戻すたびに最後の変更を逆順で取り消すのが一例です。

`answer` は列や履歴を変更せず、巻き戻しの対象外に答えを保存してください。
各答えは 1 回だけ記録されますが、呼び出し順はクエリの入力順ではありません。
正常終了時、状態と履歴は初期の空の状態に戻ります。空のクエリ列では何も呼び出しません。
コールバックで例外が出た場合の復元は保証しません。

状態の実装例は[区間最頻値の verify コード](https://github.com/28q/eezCPLibrary/blob/main/verify/verify-yosupo-ds/yosupo-static-range-mode-query.test.cpp)にあります。

## 仕組みと計算量

左端が属するブロックごとに、ブロックより右に伸びるクエリを右端の昇順に処理します。
ブロック末尾から右端までは右に追加するだけで済みます。
左端までの残りは左に追加し、答えを記録したらその分だけ巻き戻します。
空区間と同じブロック内に収まるクエリは、入力順に空の状態から先に処理する。空区間の答えを記録するときは要素を一度も追加しない。

長さ $N$、照会数 $Q>0$ のとき、ブロック幅はおおむね $\max(1,\lfloor N/\sqrt Q\rfloor)$。
追加と巻き戻し 1 件あたりを $O(1)$ とし、その他の状態操作も各 $O(1)$ なら、全体で $O(Q\log Q+N\sqrt Q)$。$Q=1$ なら時間は高々線形（空列は定数時間）。実際にソートするのはブロックをまたぐクエリだけで、すべて空なら $O(Q)$。
スケジューラ自体の追加領域は $O(Q)$。状態や答えのための領域は呼び出し側に依存します。
C++20 で動作し、AVX2 は不要です。
