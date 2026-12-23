---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/daily_interval_extremum_overwrite.cpp
    title: tests/daily_interval_extremum_overwrite.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/IntervalExtremumOverwrite.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/IntervalExtremumOverwrite.hpp
  bundledCode: "#line 2 \"daily/algorithm/IntervalExtremumOverwrite.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/IntervalExtremumOverwrite.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <functional>\n#include <iterator>\n\
    #include <numeric>\n#include <optional>\n#include <set>\n#include <utility>\n\
    #include <vector>\n\nnamespace eez::daily {\nnamespace interval_extremum_overwrite_detail\
    \ {\nusing Plan = std::vector<std::pair<std::size_t, std::size_t>>;\ntemplate<class\
    \ Sequence, class Before>\ninline std::optional<Plan> solve(const Sequence& p,\
    \ const Sequence& q, Before before) {\n    const std::size_t n = p.size();\n \
    \   if (n != q.size()) return std::nullopt;\n    for (std::size_t i = 0; i < n;\
    \ ++i) if (before(q[i], p[i])) return std::nullopt;\n    std::vector<std::size_t>\
    \ src(n), dst(n);\n    std::iota(src.begin(), src.end(), std::size_t{0});\n  \
    \  std::iota(dst.begin(), dst.end(), std::size_t{0});\n    auto sort_by = [&](auto&\
    \ order, const auto& values) {\n        std::sort(order.begin(), order.end(),\
    \ [&](std::size_t i, std::size_t j) {\n            if (before(values[i], values[j]))\
    \ return true;\n            if (before(values[j], values[i])) return false;\n\
    \            return i < j;\n        });\n    };\n    sort_by(src, p);\n    sort_by(dst,\
    \ q);\n    // At value x, the cells between successive walls satisfy p[i] <= x\
    \ <= q[i]\n    // (all inequalities reversed for set-to-min). n is the permanent\
    \ right wall.\n    std::set<std::size_t> wall;\n    for (auto i : src) wall.insert(i);\n\
    \    wall.insert(n);\n    Plan answer;\n    std::size_t a = 0, b = 0;\n    while\
    \ (b < n) {\n        const auto& x = q[dst[b]];\n        while (a < n && before(p[src[a]],\
    \ x)) wall.erase(src[a++]);\n        const auto src_first = src.begin() + a;\n\
    \        while (a < n && !before(x, p[src[a]])) wall.erase(src[a++]);\n      \
    \  const auto src_last = src.begin() + a;  // positions of the original x, sorted\n\
    \        auto end = b;\n        while (end < n && !before(x, q[dst[end]])) ++end;\n\
    \        std::size_t last_wall = 0;\n        for (auto j = b; j < end; ++j) {\n\
    \            const auto i = dst[j];\n            if (!before(p[i], x)) continue;\
    \  // already equal\n            const auto hi = wall.lower_bound(i);  // i itself\
    \ is not a wall\n            if (*hi != last_wall) {\n                const auto\
    \ lo = hi == wall.begin() ? 0 : *std::prev(hi) + 1;\n                const auto\
    \ seed = std::lower_bound(src_first, src_last, lo);\n                if (seed\
    \ == src_last || *seed >= *hi) return std::nullopt;\n                answer.emplace_back(std::min(i,\
    \ *seed), std::max(i, *seed) + 1);\n                last_wall = *hi;\n       \
    \     } else {\n                answer.back().second = std::max(answer.back().second,\
    \ i + 1);\n            }\n        }\n        while (b < end) wall.insert(dst[b++]);\n\
    \    }\n    return answer;\n}\n} // namespace interval_extremum_overwrite_detail\n\
    \n// Each [l,r) is overwritten by its CURRENT maximum. The number of intervals\
    \ is minimal.\ntemplate<class Sequence>\ninline auto interval_set_to_max_plan(const\
    \ Sequence& p, const Sequence& q) {\n    return interval_extremum_overwrite_detail::solve(p,\
    \ q, std::less<>{});\n}\n// The dual uses one comparison direction; no negation\
    \ or numeric sentinel is needed.\ntemplate<class Sequence>\ninline auto interval_set_to_min_plan(const\
    \ Sequence& p, const Sequence& q) {\n    return interval_extremum_overwrite_detail::solve(p,\
    \ q, std::greater<>{});\n}\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/IntervalExtremumOverwrite.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/IntervalExtremumOverwrite.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <functional>\n#include <iterator>\n\
    #include <numeric>\n#include <optional>\n#include <set>\n#include <utility>\n\
    #include <vector>\n\nnamespace eez::daily {\nnamespace interval_extremum_overwrite_detail\
    \ {\nusing Plan = std::vector<std::pair<std::size_t, std::size_t>>;\ntemplate<class\
    \ Sequence, class Before>\ninline std::optional<Plan> solve(const Sequence& p,\
    \ const Sequence& q, Before before) {\n    const std::size_t n = p.size();\n \
    \   if (n != q.size()) return std::nullopt;\n    for (std::size_t i = 0; i < n;\
    \ ++i) if (before(q[i], p[i])) return std::nullopt;\n    std::vector<std::size_t>\
    \ src(n), dst(n);\n    std::iota(src.begin(), src.end(), std::size_t{0});\n  \
    \  std::iota(dst.begin(), dst.end(), std::size_t{0});\n    auto sort_by = [&](auto&\
    \ order, const auto& values) {\n        std::sort(order.begin(), order.end(),\
    \ [&](std::size_t i, std::size_t j) {\n            if (before(values[i], values[j]))\
    \ return true;\n            if (before(values[j], values[i])) return false;\n\
    \            return i < j;\n        });\n    };\n    sort_by(src, p);\n    sort_by(dst,\
    \ q);\n    // At value x, the cells between successive walls satisfy p[i] <= x\
    \ <= q[i]\n    // (all inequalities reversed for set-to-min). n is the permanent\
    \ right wall.\n    std::set<std::size_t> wall;\n    for (auto i : src) wall.insert(i);\n\
    \    wall.insert(n);\n    Plan answer;\n    std::size_t a = 0, b = 0;\n    while\
    \ (b < n) {\n        const auto& x = q[dst[b]];\n        while (a < n && before(p[src[a]],\
    \ x)) wall.erase(src[a++]);\n        const auto src_first = src.begin() + a;\n\
    \        while (a < n && !before(x, p[src[a]])) wall.erase(src[a++]);\n      \
    \  const auto src_last = src.begin() + a;  // positions of the original x, sorted\n\
    \        auto end = b;\n        while (end < n && !before(x, q[dst[end]])) ++end;\n\
    \        std::size_t last_wall = 0;\n        for (auto j = b; j < end; ++j) {\n\
    \            const auto i = dst[j];\n            if (!before(p[i], x)) continue;\
    \  // already equal\n            const auto hi = wall.lower_bound(i);  // i itself\
    \ is not a wall\n            if (*hi != last_wall) {\n                const auto\
    \ lo = hi == wall.begin() ? 0 : *std::prev(hi) + 1;\n                const auto\
    \ seed = std::lower_bound(src_first, src_last, lo);\n                if (seed\
    \ == src_last || *seed >= *hi) return std::nullopt;\n                answer.emplace_back(std::min(i,\
    \ *seed), std::max(i, *seed) + 1);\n                last_wall = *hi;\n       \
    \     } else {\n                answer.back().second = std::max(answer.back().second,\
    \ i + 1);\n            }\n        }\n        while (b < end) wall.insert(dst[b++]);\n\
    \    }\n    return answer;\n}\n} // namespace interval_extremum_overwrite_detail\n\
    \n// Each [l,r) is overwritten by its CURRENT maximum. The number of intervals\
    \ is minimal.\ntemplate<class Sequence>\ninline auto interval_set_to_max_plan(const\
    \ Sequence& p, const Sequence& q) {\n    return interval_extremum_overwrite_detail::solve(p,\
    \ q, std::less<>{});\n}\n// The dual uses one comparison direction; no negation\
    \ or numeric sentinel is needed.\ntemplate<class Sequence>\ninline auto interval_set_to_min_plan(const\
    \ Sequence& p, const Sequence& q) {\n    return interval_extremum_overwrite_detail::solve(p,\
    \ q, std::greater<>{});\n}\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/IntervalExtremumOverwrite.hpp
  requiredBy:
  - tests/daily_interval_extremum_overwrite.cpp
  timestamp: '2026-12-24 01:06:29+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/IntervalExtremumOverwrite.hpp
layout: document
title: "\u533A\u9593\u3092\u73FE\u5728\u306E\u6700\u5927\u5024\u30FB\u6700\u5C0F\u5024\
  \u3067\u4E0A\u66F8\u304D\u3059\u308B\u6700\u77ED\u624B\u9806"
---

## 問題

全順序をもつ要素の列 $P,Q$ が与えられる。1 手で区間を一つ選び、その区間の**現在の最大値**ですべての要素を上書きする。$P$ を $Q$ にできるかを判定し、できるなら最小手数の区間列を返す。すべての操作で最大値の代わりに最小値を使う版もある。

例えば $[3,2,1,1,1]$ から $[3,3,3,2,2]$ へは、まず $[1,5)$ を 2 に、次に $[0,3)$ を 3 に上書きする。0 始まりの半開区間で 2 手である。

## API

- `interval_set_to_max_plan(P,Q)`：各区間の最大値を使う。
- `interval_set_to_min_plan(P,Q)`：各区間の最小値を使う。値の符号反転は行わない。

いずれも入力は `size()` と添字参照をもつ同型の列（`vector`, `array`, `span` など）。要素の大小比較が全順序であること。長さが異なるか到達不能なら `nullopt`。可能なら `vector<pair<size_t,size_t>>` に、実行順に半開区間 $[l,r)$ を格納する。同じ列同士には空の手順を返す。最大と最小を混在させられる問題には使わない。

~~~cpp
#include "daily/algorithm/IntervalExtremumOverwrite.hpp"
#include <algorithm>
#include <cassert>
#include <vector>
int main() {
    std::vector<int> p = {3,2,1,1,1}, q = {3,3,3,2,2};
    const auto plan = eez::daily::interval_set_to_max_plan(p, q);
    assert(plan && plan->size() == 2);
    for (auto [l,r] : *plan) {
        int x = *std::max_element(p.begin()+l, p.begin()+r);
        std::fill(p.begin()+l, p.begin()+r, x);
    }
    assert(p == q);
}
~~~

## 条件と最小性

最大値版を考える。値は減らないので、まず全位置で $P_i\le Q_i$ が必要。ある値 $x$ に対し、$P_i\le x\le Q_i$ を満たす連続区間を極大に取る。

- $P_i>x$ は初めから高すぎる。$Q_i<x$ は $x$ にすると目標を超える。このどちらかの位置を越えて $x$ を伝えることはできない。
- よって元は $P_i<x$ で最終的に $Q_i=x$ の位置がある区間には、元から $x$ の位置が少なくとも一つ必要である。なければ $x$ は外からも中からも用意できない。
- その条件を満たせば、必要な位置全部と元の $x$ を覆う一区間を選ぶ。$x$ の昇順に処理すると、その区間にはまだ $x$ を超える値はなく、元の $x$ も残っている。ゆえに 1 手で足りる。

異なる値は 1 手にまとめられず、同じ値でも別々の極大区間には 1 手ずつ必要。構成はこの下界と一致する。最小値版は不等号と処理順を逆にする。

## 計算量

列長 $N$ に対し時間 $O(N\log N)$、領域 $O(N)$。値の順に、上書きできない位置を順序付き集合で管理する。比較 1 回にかかる時間は定数とする。
[Codeforces 1904D2: Set To Max](https://codeforces.com/problemset/problem/1904/D2) は最大値版で到達可能かだけを答える場合。
