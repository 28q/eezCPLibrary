---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/integer_line_envelope.cpp
    title: tests/integer_line_envelope.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/fast/geometry/IntegerLineEnvelope.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/fast/geometry/IntegerLineEnvelope.hpp
  bundledCode: "#line 2 \"fast/geometry/IntegerLineEnvelope.hpp\"\n// https://28q.github.io/eezCPLibrary/fast/geometry/IntegerLineEnvelope.hpp.html\n\
    #include <cstdint>\n#include <optional>\n#include <type_traits>\n#include <utility>\n\
    #include <vector>\n\nnamespace eez::fast {\n\nstruct IntegerLineRun {\n    using\
    \ Line = std::pair<std::int32_t, std::int32_t>; // slope, intercept\n    std::int64_t\
    \ first, last;                          // inclusive\n    Line line;\n    __int128_t\
    \ value_at(std::int64_t x) const {\n        return __int128_t(line.first) * x\
    \ + line.second;\n    }\n    bool operator==(const IntegerLineRun&) const = default;\n\
    };\n\nnamespace integer_line_detail {\n// ask(x) returns the lexicographically\
    \ first optimal (slope, intercept).\ntemplate<bool Max, class Ask>\nstd::vector<IntegerLineRun>\
    \ runs(std::int64_t l, std::int64_t r, Ask ask) {\n    using I = std::int64_t;\n\
    \    using Line = IntegerLineRun::Line;\n    static_assert(std::is_same_v<decltype(ask(l)),\
    \ std::optional<Line>>,\n                  \"support must return optional<pair<int32_t,int32_t>>\"\
    );\n    std::vector<IntegerLineRun> out;\n    if (l > r) return out;\n    std::optional<Line>\
    \ start = ask(l);\n    if (!start) return out;\n\n    struct Range { I l, r; Line\
    \ a, b; };\n    std::vector<Range> todo{{l, r, *start, r == l ? *start : *ask(r)}};\n\
    \    while (!todo.empty()) {\n        const auto [lo, hi, a, b] = todo.back();\n\
    \        todo.pop_back();\n        if (a == b) {\n            if (!out.empty()\
    \ && out.back().line == a) out.back().last = hi;\n            else out.push_back({lo,\
    \ hi, a});\n            continue;\n        }\n        // t = first integer where\
    \ b wins over a, necessarily lo < t <= hi.\n        // For minimum, b has a smaller\
    \ slope and wins equality; for maximum\n        // it has a larger slope and must\
    \ win strictly. Differences fit in i64.\n        const I n = Max ? I(a.second)\
    \ - b.second : I(b.second) - a.second;\n        const I d = Max ? I(b.first) -\
    \ a.first : I(a.first) - b.first;\n        const I t = n / d + (Max ? 1 - (n %\
    \ d < 0) : (n % d > 0));\n        const Line left = t - 1 == lo ? a : *ask(t -\
    \ 1);\n        const Line right = t == hi ? b : *ask(t);\n        todo.push_back({t,\
    \ hi, right, b});\n        todo.push_back({lo, t - 1, a, left});\n    }\n    return\
    \ out;\n}\n} // namespace integer_line_detail\n\ntemplate<class Hull>\nstd::vector<IntegerLineRun>\
    \ minimum_line_runs(const Hull& h, std::int64_t l, std::int64_t r) {\n    return\
    \ integer_line_detail::runs<false>(l, r, [&](auto x) { return h.minimum(x, 1);\
    \ });\n}\n\ntemplate<class Hull>\nstd::vector<IntegerLineRun> maximum_line_runs(const\
    \ Hull& h, std::int64_t l, std::int64_t r) {\n    return integer_line_detail::runs<true>(l,\
    \ r, [&](auto x) { return h.maximum(x, 1); });\n}\n} // namespace eez::fast\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/fast/geometry/IntegerLineEnvelope.hpp\n\
    // https://28q.github.io/eezCPLibrary/fast/geometry/IntegerLineEnvelope.hpp.html\n\
    #include <cstdint>\n#include <optional>\n#include <type_traits>\n#include <utility>\n\
    #include <vector>\n\nnamespace eez::fast {\n\nstruct IntegerLineRun {\n    using\
    \ Line = std::pair<std::int32_t, std::int32_t>; // slope, intercept\n    std::int64_t\
    \ first, last;                          // inclusive\n    Line line;\n    __int128_t\
    \ value_at(std::int64_t x) const {\n        return __int128_t(line.first) * x\
    \ + line.second;\n    }\n    bool operator==(const IntegerLineRun&) const = default;\n\
    };\n\nnamespace integer_line_detail {\n// ask(x) returns the lexicographically\
    \ first optimal (slope, intercept).\ntemplate<bool Max, class Ask>\nstd::vector<IntegerLineRun>\
    \ runs(std::int64_t l, std::int64_t r, Ask ask) {\n    using I = std::int64_t;\n\
    \    using Line = IntegerLineRun::Line;\n    static_assert(std::is_same_v<decltype(ask(l)),\
    \ std::optional<Line>>,\n                  \"support must return optional<pair<int32_t,int32_t>>\"\
    );\n    std::vector<IntegerLineRun> out;\n    if (l > r) return out;\n    std::optional<Line>\
    \ start = ask(l);\n    if (!start) return out;\n\n    struct Range { I l, r; Line\
    \ a, b; };\n    std::vector<Range> todo{{l, r, *start, r == l ? *start : *ask(r)}};\n\
    \    while (!todo.empty()) {\n        const auto [lo, hi, a, b] = todo.back();\n\
    \        todo.pop_back();\n        if (a == b) {\n            if (!out.empty()\
    \ && out.back().line == a) out.back().last = hi;\n            else out.push_back({lo,\
    \ hi, a});\n            continue;\n        }\n        // t = first integer where\
    \ b wins over a, necessarily lo < t <= hi.\n        // For minimum, b has a smaller\
    \ slope and wins equality; for maximum\n        // it has a larger slope and must\
    \ win strictly. Differences fit in i64.\n        const I n = Max ? I(a.second)\
    \ - b.second : I(b.second) - a.second;\n        const I d = Max ? I(b.first) -\
    \ a.first : I(a.first) - b.first;\n        const I t = n / d + (Max ? 1 - (n %\
    \ d < 0) : (n % d > 0));\n        const Line left = t - 1 == lo ? a : *ask(t -\
    \ 1);\n        const Line right = t == hi ? b : *ask(t);\n        todo.push_back({t,\
    \ hi, right, b});\n        todo.push_back({lo, t - 1, a, left});\n    }\n    return\
    \ out;\n}\n} // namespace integer_line_detail\n\ntemplate<class Hull>\nstd::vector<IntegerLineRun>\
    \ minimum_line_runs(const Hull& h, std::int64_t l, std::int64_t r) {\n    return\
    \ integer_line_detail::runs<false>(l, r, [&](auto x) { return h.minimum(x, 1);\
    \ });\n}\n\ntemplate<class Hull>\nstd::vector<IntegerLineRun> maximum_line_runs(const\
    \ Hull& h, std::int64_t l, std::int64_t r) {\n    return integer_line_detail::runs<true>(l,\
    \ r, [&](auto x) { return h.maximum(x, 1); });\n}\n} // namespace eez::fast\n"
  dependsOn: []
  isVerificationFile: false
  path: fast/geometry/IntegerLineEnvelope.hpp
  requiredBy:
  - tests/integer_line_envelope.cpp
  timestamp: '2026-12-22 02:25:20+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: fast/geometry/IntegerLineEnvelope.hpp
layout: document
title: "\u6574\u6570\u533A\u9593\u3067\u6700\u5C0F\u30FB\u6700\u5927\u306E\u76F4\u7DDA\
  \u304C\u5207\u308A\u66FF\u308F\u308B\u4F4D\u7F6E\u3092\u5217\u6319\u3059\u308B"
---

直線集合と整数の閉区間 $[L,R]$ に対し、$ax+b$ を最小（または最大）にする直線が一定な区間を左から順に求める。
例えば候補の料金が「単価 × 個数 ＋ 固定費」のとき、個数ごとに最安プランを求めず、プランが変わる個数だけを取り出せる。

```cpp
#include "fast/geometry/DynamicConvexHull.hpp"
#include "fast/geometry/IntegerLineEnvelope.hpp"
#include <cassert>

int main() {
    eez::fast::DynamicConvexHull h;
    h.insert({2, 0}); h.insert({0, 4});   // 2x と 4
    auto v = eez::fast::minimum_line_runs(h, 0, 5);
    assert(v.size() == 2);
    assert(v[0].first == 0 && v[0].last == 1 && v[0].line.first == 2);
    assert(v[1].first == 2 && v[1].last == 5 && v[1].value_at(5) == 4);
    h.erase({0, 4});
    assert(eez::fast::minimum_line_runs(h, 0, 5).size() == 1);
}
```

## API

- `minimum_line_runs(h,L,R)` / `maximum_line_runs(h,L,R)`：両端を含む極大区間の列。空集合または $L>R$ なら空。
- 各 `IntegerLineRun{first,last,line}` の `line=(a,b)` は係数の組。同値なら $(a,b)$ の辞書順最小を選ぶ。
  係数は符号付き 32 bit、$x,L,R$ は符号付き 64 bit の全域。`value_at(x)` はその直線の値を符号付き 128 bit で返す。
- `h` には係数 $(a,b)$ を点として登録する。[DynamicConvexHull](https://28q.github.io/eezCPLibrary/fast/geometry/DynamicConvexHull.hpp.html) または [IndexedDynamicHull](https://28q.github.io/eezCPLibrary/fast/geometry/IndexedDynamicHull.hpp.html) をそのまま渡せる。更新は元のクラスに対して行い、列挙は集合を変更しない。

## 計算量

出力が $K$ 区間、支持点の照会が $T$ 時間なら、空でない集合・範囲で $O(KT)$ 時間・$O(K)$ 追加領域。
上記の凸包で異なる点が $N$ 個なら、$N\ge2$ で $O(K\log N)$。点が 1 個なら定数時間。
空集合は左端の照会だけ、空範囲は照会しない。座標幅の二分探索や全凸包の展開は不要。

両端で同じ直線が最適なら、他の直線との値の差が一次式なので途中でも同じ直線が勝つ。
異なる場合、右端の直線が左端の直線に初めて勝つ整数 $t$ を厳密な整数除算で求め、$t-1$ と $t$ の勝者を調べて左右に分ける。
切れ目が本当の切替なら、未発見の切替が 1 個減る。切替でないなら、そこで勝つのは両端と異なる直線なので、左右に少なくとも 1 個ずつ未発見の切替が残る。
したがって分割回数は $O(K)$。実数でしか勝たない直線は列挙しない。有理数上の切替も必要なら [ParametricOptimumEnvelope](https://28q.github.io/eezCPLibrary/daily/optimization/ParametricOptimumEnvelope.hpp.html) を使う。
