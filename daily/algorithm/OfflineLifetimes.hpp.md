---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: daily/graph/OfflineDynamicReachability.hpp
    title: "\u8FBA\u306E\u6709\u52B9\u671F\u9593\u4ED8\u304D\u6709\u5411\u30B0\u30E9\
      \u30D5\u306E\u5230\u9054\u53EF\u80FD\u6027 (OfflineDynamicReachability)"
  - icon: ':warning:'
    path: tests/daily_offline_dynamic_reachability.cpp
    title: tests/daily_offline_dynamic_reachability.cpp
  - icon: ':warning:'
    path: tests/offline_lifetimes.cpp
    title: tests/offline_lifetimes.cpp
  - icon: ':warning:'
    path: tests/rollback_potential_dsu.cpp
    title: tests/rollback_potential_dsu.cpp
  _extendedVerifiedWith:
  - icon: ':heavy_check_mark:'
    path: verify/verify-yosupo-graph/yosupo-dynamic-graph-vertex-add-component-sum.test.cpp
    title: verify/verify-yosupo-graph/yosupo-dynamic-graph-vertex-add-component-sum.test.cpp
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':heavy_check_mark:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/OfflineLifetimes.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/OfflineLifetimes.hpp
  bundledCode: "#line 2 \"daily/algorithm/OfflineLifetimes.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/OfflineLifetimes.hpp.html\n\
    \n#include <cassert>\n#include <cstddef>\n#include <span>\n#include <vector>\n\
    \nnamespace eez::daily {\n\nstruct Lifetime { int begin, end, id; };\n\n// At\
    \ each time t, calls answer(t) with all begin <= t < end events applied\n// to\
    \ the initial state. Overlapping occurrences of the same ID apply twice.\n// Application\
    \ order is unspecified; answers must be independent of it.\n// State supplies\
    \ snapshot(), apply(id), rollback(token), answer(t).\n// Outputs written by answer()\
    \ must survive rollback.\ntemplate<class State>\nvoid run_lifetimes(int times,\
    \ std::span<const Lifetime> events, State& state) {\n    assert(times >= 0);\n\
    \    std::size_t size = 1;\n    while (size < std::size_t(times)) size *= 2;\n\
    \    if (times == 0) return;\n    std::vector<std::vector<int>> buckets(2 * size);\n\
    \    for (auto [begin, end, id] : events) {\n        assert(0 <= begin && begin\
    \ <= end && end <= times);\n        auto l = size + begin, r = size + end;\n \
    \       for (; l < r; l /= 2, r /= 2) {\n            if (l % 2) buckets[l++].push_back(id);\n\
    \            if (r % 2) buckets[--r].push_back(id);\n        }\n    }\n    auto\
    \ visit = [&](auto&& self, std::size_t i, std::size_t l, std::size_t r) -> void\
    \ {\n        if (l >= std::size_t(times)) return;\n        const auto saved =\
    \ state.snapshot();\n        for (int id : buckets[i]) state.apply(id);\n    \
    \    if (r-l == 1) state.answer(int(l));\n        else {\n            auto m =\
    \ l+(r-l)/2;\n            self(self, 2*i, l, m);\n            self(self, 2*i+1,\
    \ m, r);\n        }\n        state.rollback(saved);\n    };\n    visit(visit,\
    \ 1, 0, size);\n}\n\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/OfflineLifetimes.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/OfflineLifetimes.hpp.html\n\
    \n#include <cassert>\n#include <cstddef>\n#include <span>\n#include <vector>\n\
    \nnamespace eez::daily {\n\nstruct Lifetime { int begin, end, id; };\n\n// At\
    \ each time t, calls answer(t) with all begin <= t < end events applied\n// to\
    \ the initial state. Overlapping occurrences of the same ID apply twice.\n// Application\
    \ order is unspecified; answers must be independent of it.\n// State supplies\
    \ snapshot(), apply(id), rollback(token), answer(t).\n// Outputs written by answer()\
    \ must survive rollback.\ntemplate<class State>\nvoid run_lifetimes(int times,\
    \ std::span<const Lifetime> events, State& state) {\n    assert(times >= 0);\n\
    \    std::size_t size = 1;\n    while (size < std::size_t(times)) size *= 2;\n\
    \    if (times == 0) return;\n    std::vector<std::vector<int>> buckets(2 * size);\n\
    \    for (auto [begin, end, id] : events) {\n        assert(0 <= begin && begin\
    \ <= end && end <= times);\n        auto l = size + begin, r = size + end;\n \
    \       for (; l < r; l /= 2, r /= 2) {\n            if (l % 2) buckets[l++].push_back(id);\n\
    \            if (r % 2) buckets[--r].push_back(id);\n        }\n    }\n    auto\
    \ visit = [&](auto&& self, std::size_t i, std::size_t l, std::size_t r) -> void\
    \ {\n        if (l >= std::size_t(times)) return;\n        const auto saved =\
    \ state.snapshot();\n        for (int id : buckets[i]) state.apply(id);\n    \
    \    if (r-l == 1) state.answer(int(l));\n        else {\n            auto m =\
    \ l+(r-l)/2;\n            self(self, 2*i, l, m);\n            self(self, 2*i+1,\
    \ m, r);\n        }\n        state.rollback(saved);\n    };\n    visit(visit,\
    \ 1, 0, size);\n}\n\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/OfflineLifetimes.hpp
  requiredBy:
  - daily/graph/OfflineDynamicReachability.hpp
  - tests/daily_offline_dynamic_reachability.cpp
  - tests/offline_lifetimes.cpp
  - tests/rollback_potential_dsu.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_ALL_AC
  verifiedWith:
  - verify/verify-yosupo-graph/yosupo-dynamic-graph-vertex-add-component-sum.test.cpp
documentation_of: daily/algorithm/OfflineLifetimes.hpp
layout: document
title: "\u6709\u52B9\u671F\u9593\u4ED8\u304D\u306E\u8FFD\u52A0\u30FB\u524A\u9664\u3092\
  \u30AA\u30D5\u30E9\u30A4\u30F3\u51E6\u7406\u3059\u308B (OfflineLifetimes)"
---

<!-- eez:problem-statement -->

## 問題

### 与えられるもの

- イベントの一覧と、各イベントが有効な時刻の半開区間が与えられます。

### 求めるもの

- 各時刻で、その時点の有効イベントだけを適用した状態から答えを求めます。
  たとえば、巻き戻し付き Union-Find を組み合わせて 2 頂点の連結性を答えます。

## 制約（適用条件）

- オフライン処理です。状態はイベントの適用と巻き戻しに対応している必要があります。
- ライブラリは時間分割を担当し、連結性・成分和などの状態は利用側で定義します。

## API

名前空間は `eez::daily` です。

- `Lifetime{int begin, int end, int id}`: イベント ID と半開の有効期間 `[begin,end)`。
  空の期間は無視し、同じ ID の期間が重なれば発生ごとに 1 回適用します。
- `run_lifetimes(int times, std::span<const Lifetime> events, State& state)`:
  開始時の状態を基準にして、各時刻 0 以上 `times` 未満で 1 回ずつ答えを記録します。
  `times >= 0` および `0 <= begin <= end <= times` が前提。入力範囲は例外で検査しない。`times=0` では期間の走査やコールバックの呼び出しを行わない。

| メソッド | 意味 |
| --- | --- |
| `snapshot()` | 現在の状態へ戻るための印を値で返す |
| `apply(int id)` | イベント ID を 1 回適用 |
| `rollback(mark)` | 印の状態まで巻き戻す |
| `answer(int t)` | 現在の状態から時刻 t の答えを記録 |

答えは有効イベントの適用順に依存しない必要があります。
適用順は入力順でもイベントの開始時刻順でもありません。
`answer` は状態や復元用の履歴を変更せず、出力を巻き戻しの対象外に残します。
正常終了時には開始時の状態へ戻り、記録済みの答えは残ります。
コールバックが例外を送出した場合、状態の復元は保証されません。

## 仕組みと計算量

イベントの有効期間を時間軸のセグメント木の節に分けて保持します。
節を訪れたらその節のイベントを適用し、子をすべて処理してから巻き戻します。
時刻に対応する葉では、その時刻を含む各イベントが根から葉までの経路上に
ちょうど 1 回現れます。葉を左から処理するので `answer` は時刻順に呼ばれます。

時刻数を $T$、入力の期間数を $I$、期間を木の基本区間に分解して登録した件数を $A$ とする。
$T>0$ で状態操作を除いた時間は $O(T+I+A)$、追加領域は $O(T+A)$。
`apply` は $A$ 回、`answer` は $T$ 回、`snapshot`・`rollback` はそれぞれ $O(T)$ 回。コールバック内部の費用は別。$T\ge2$ なら $A=O(I\log T)$。$T=1$ では $A\le I$。
再帰の深さは $O(\log T)$（$T\ge2$）。$T=1$ では1段、$T=0$ なら定数時間。

## 使用例

重なる有効期間の個数を時刻ごとに数えます。同じ ID でも、別々に登録した有効期間はそれぞれ数えます。

```cpp
#include "daily/algorithm/OfflineLifetimes.hpp"

struct State {
    int count = 5;
    std::vector<int> out;
    int snapshot() const { return count; }
    void apply(int) { ++count; }
    void rollback(int mark) { count = mark; }
    void answer(int) { out.push_back(count); }
};

int main() {
    std::vector<eez::daily::Lifetime> events;
    events.push_back({0, 2, 11});
    events.push_back({1, 3, 11}); // 同じ ID でも別の発生として数える
    State s;
    eez::daily::run_lifetimes(3, events, s);
    return s.count != 5 || s.out != std::vector<int>{6, 7, 6};
}
```

## 適用例：成分和

Library Checker の成分和問題では、Union-Find に成分ごとの値を持たせます。
`run_lifetimes` 自体が成分和や連結性を計算するわけではありません。
