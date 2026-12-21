---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/daily_interval_majority_mo.cpp
    title: tests/daily_interval_majority_mo.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/data-structure/IntervalAssignMap.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/data-structure/IntervalAssignMap.hpp
  bundledCode: "#line 2 \"daily/data-structure/IntervalAssignMap.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/data-structure/IntervalAssignMap.hpp.html\n\
    #include <cassert>\n#include <concepts>\n#include <functional>\n#include <iterator>\n\
    #include <map>\n#include <utility>\n\nnamespace eez::daily {\n\n// Store only\
    \ points where the value changes.\ntemplate<std::integral Int, class T, class\
    \ Equal = std::equal_to<T>>\nclass IntervalAssignMap {\n    T initial_;\n    std::map<Int,\
    \ T> changes_;\n    [[no_unique_address]] Equal equal_;\n\n    T before(typename\
    \ std::map<Int, T>::const_iterator it) const {\n        return it == changes_.begin()\
    \ ? initial_ : std::prev(it)->second;\n    }\n\npublic:\n    explicit IntervalAssignMap(T\
    \ initial, Equal eq = Equal{})\n        : initial_(std::move(initial)), equal_(std::move(eq))\
    \ {}\n\n    T get(Int x) const { return before(changes_.upper_bound(x)); }\n \
    \   const std::map<Int, T>& changes() const { return changes_; }\n\n    void assign(Int\
    \ l, Int r, T value) {\n        assert(l <= r);\n        if (l == r) return;\n\
    \        auto first = changes_.lower_bound(l), last = changes_.upper_bound(r);\n\
    \        const T left = before(first), right = before(last);\n        auto hint\
    \ = changes_.erase(first, last);\n        if (!equal_(value, right)) hint = changes_.emplace_hint(hint,\
    \ r, right);\n        if (!equal_(left, value)) changes_.emplace_hint(hint, l,\
    \ std::move(value));\n    }\n};\n\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/data-structure/IntervalAssignMap.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/data-structure/IntervalAssignMap.hpp.html\n\
    #include <cassert>\n#include <concepts>\n#include <functional>\n#include <iterator>\n\
    #include <map>\n#include <utility>\n\nnamespace eez::daily {\n\n// Store only\
    \ points where the value changes.\ntemplate<std::integral Int, class T, class\
    \ Equal = std::equal_to<T>>\nclass IntervalAssignMap {\n    T initial_;\n    std::map<Int,\
    \ T> changes_;\n    [[no_unique_address]] Equal equal_;\n\n    T before(typename\
    \ std::map<Int, T>::const_iterator it) const {\n        return it == changes_.begin()\
    \ ? initial_ : std::prev(it)->second;\n    }\n\npublic:\n    explicit IntervalAssignMap(T\
    \ initial, Equal eq = Equal{})\n        : initial_(std::move(initial)), equal_(std::move(eq))\
    \ {}\n\n    T get(Int x) const { return before(changes_.upper_bound(x)); }\n \
    \   const std::map<Int, T>& changes() const { return changes_; }\n\n    void assign(Int\
    \ l, Int r, T value) {\n        assert(l <= r);\n        if (l == r) return;\n\
    \        auto first = changes_.lower_bound(l), last = changes_.upper_bound(r);\n\
    \        const T left = before(first), right = before(last);\n        auto hint\
    \ = changes_.erase(first, last);\n        if (!equal_(value, right)) hint = changes_.emplace_hint(hint,\
    \ r, right);\n        if (!equal_(left, value)) changes_.emplace_hint(hint, l,\
    \ std::move(value));\n    }\n};\n\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/data-structure/IntervalAssignMap.hpp
  requiredBy:
  - tests/daily_interval_majority_mo.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/data-structure/IntervalAssignMap.hpp
layout: document
title: "\u533A\u9593\u4EE3\u5165\u3068\u5024\u306E\u5909\u5316\u70B9"
---

整数座標上の初期値と区間への代入が与えられる。指定点の現在値と、値が変わる座標を求める。

## API

- `IntervalAssignMap<Int,T>(initial)`：全座標で同じ初期値。
- `assign(l,r,value)`：半開区間を上書き。$l\le r$ が必要で、空区間には効果がありません。逆順は `assert` の対象で、例外から回復できる入力ではありません。
- `get(x)`：点の現在値。`changes()`：変化点と、その点から次の変化点の直前までの値を保持するマップへの定数参照。
  先頭の変化点より前は初期値。参照はスナップショットではありません。
- 第 3 テンプレート引数とコンストラクタの第 2 引数で、値の同値判定 `Equal` を指定できます。反射律・対称律・推移律を満たす同値関係を渡します。
  同値な隣接区間は統合するため、`get` は最後に代入した値そのものではなく、同値な代表値を返すことがあります。

座標の加減算は行いません。右端を含まないため、座標型の最大値にも代入するには、より広い型を選びます。

## 計算量

変化点数を $M$、更新で除く変化点数を $K$ として、照会 $O(\log M)$、更新 $O(\log M+K)$、領域 $O(M)$（変化点がないときは初期値だけの定数領域）。$M\le1$ の操作は定数時間。値のコピー・同値判定を定数時間とする。
