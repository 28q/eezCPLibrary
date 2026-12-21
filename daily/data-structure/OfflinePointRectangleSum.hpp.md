---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: daily/data-structure/FenwickTree.hpp
    title: "Fenwick \u6728\uFF081 \u70B9\u30FB\u533A\u9593\u52A0\u7B97\u3068\u533A\
      \u9593\u548C\uFF09"
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/daily_interval_majority_mo.cpp
    title: tests/daily_interval_majority_mo.cpp
  _extendedVerifiedWith:
  - icon: ':heavy_check_mark:'
    path: verify/verify-yosupo-ds/yosupo-daily-rectangle-sum.test.cpp
    title: verify/verify-yosupo-ds/yosupo-daily-rectangle-sum.test.cpp
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':heavy_check_mark:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/data-structure/OfflinePointRectangleSum.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/data-structure/OfflinePointRectangleSum.hpp
  bundledCode: "#line 2 \"daily/data-structure/OfflinePointRectangleSum.hpp\"\n//\
    \ https://28q.github.io/eezCPLibrary/daily/data-structure/OfflinePointRectangleSum.hpp.html\n\
    #line 2 \"daily/data-structure/FenwickTree.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/data-structure/FenwickTree.hpp.html\n\
    #include <bit>\n#include <cstddef>\n#include <stdexcept>\n#include <utility>\n\
    #include <vector>\n\nnamespace eez::daily {\n\ntemplate<class T>\nclass FenwickTree\
    \ {\n    std::vector<T> tree_;\n    static std::size_t lowbit(std::size_t n) {\
    \ return n & (std::size_t(0) - n); }\n\npublic:\n    using size_type = std::size_t;\n\
    \    explicit FenwickTree(size_type n) : tree_(n, T{}) {}\n    explicit FenwickTree(std::vector<T>\
    \ values) : tree_(std::move(values)) {\n        for (size_type i = 1; i <= size();\
    \ ++i) {\n            const auto step = lowbit(i);\n            if (step <= size()\
    \ - i) tree_[i + step - 1] += tree_[i - 1];\n        }\n    }\n    size_type size()\
    \ const noexcept { return tree_.size(); }\n    void add(size_type i, const T&\
    \ value) {\n        if (i >= size()) throw std::out_of_range(\"Fenwick index\"\
    );\n        for (++i;;) {\n            tree_[i - 1] += value;\n            const\
    \ auto step = lowbit(i);\n            if (step > size() - i) break;\n        \
    \    i += step;\n        }\n    }\n    T prefix_sum(size_type r) const {\n   \
    \     if (r > size()) throw std::out_of_range(\"Fenwick prefix\");\n        T\
    \ result{};\n        for (; r; r -= lowbit(r)) result += tree_[r - 1];\n     \
    \   return result;\n    }\n    T sum(size_type l, size_type r) const {\n     \
    \   if (l > r) throw std::out_of_range(\"Fenwick range\");\n        return prefix_sum(r)\
    \ - prefix_sum(l);\n    }\n    T get(size_type i) const {\n        if (i >= size())\
    \ throw std::out_of_range(\"Fenwick index\");\n        return sum(i, i + 1);\n\
    \    }\n    void set(size_type i, const T& value) { add(i, value - get(i)); }\n\
    \n    // First i with prefix_sum(i+1) >= target; size() if none.\n    // Point\
    \ values must all be nonnegative and prefix sums must not overflow.\n    size_type\
    \ lower_bound(const T& target) const {\n        if (!(T{} < target)) return 0;\n\
    \        size_type i = 0;\n        T sum{};\n        for (auto step = std::bit_floor(size());\
    \ step; step >>= 1) {\n            if (step > size() - i) continue;\n        \
    \    T next = sum + tree_[i + step - 1];\n            if (next < target) {\n \
    \               i += step;\n                sum = std::move(next);\n         \
    \   }\n        }\n        return i;\n    }\n};\n\ntemplate<class T>\nclass RangeFenwickTree\
    \ {\n    static std::vector<T> differences(const std::vector<T>& a, bool weighted)\
    \ {\n        std::vector<T> d = a;\n        for (std::size_t i = a.size(); i >\
    \ 1; --i) d[i - 1] = a[i - 1] - a[i - 2];\n        if (weighted)\n           \
    \ for (std::size_t i = 0; i < d.size(); ++i) d[i] = d[i] * T(i);\n        return\
    \ d;\n    }\n    FenwickTree<T> diff_, weighted_;\n    void endpoint(std::size_t\
    \ i, const T& value) {\n        if (i == size()) return;\n        diff_.add(i,\
    \ value);\n        weighted_.add(i, value * T(i));\n    }\n\npublic:\n    using\
    \ size_type = std::size_t;\n    explicit RangeFenwickTree(size_type n) : diff_(n),\
    \ weighted_(n) {}\n    explicit RangeFenwickTree(const std::vector<T>& a)\n  \
    \      : diff_(differences(a, false)), weighted_(differences(a, true)) {}\n  \
    \  size_type size() const noexcept { return diff_.size(); }\n    void add(size_type\
    \ l, size_type r, const T& value) {\n        if (l > r || r > size()) throw std::out_of_range(\"\
    RangeFenwick range\");\n        if (l == r) return;\n        endpoint(l, value);\n\
    \        if (r != size()) endpoint(r, T{} - value);\n    }\n    T prefix_sum(size_type\
    \ r) const { return diff_.prefix_sum(r) * T(r) - weighted_.prefix_sum(r); }\n\
    \    T sum(size_type l, size_type r) const {\n        if (l > r) throw std::out_of_range(\"\
    RangeFenwick range\");\n        return prefix_sum(r) - prefix_sum(l);\n    }\n\
    \    T get(size_type i) const {\n        if (i >= size()) throw std::out_of_range(\"\
    RangeFenwick index\");\n        return sum(i, i + 1);\n    }\n};\n\n} // namespace\
    \ eez::daily\n#line 4 \"daily/data-structure/OfflinePointRectangleSum.hpp\"\n\
    #include <algorithm>\n#include <cassert>\n#line 9 \"daily/data-structure/OfflinePointRectangleSum.hpp\"\
    \n\nnamespace eez::daily {\n\ntemplate<class Coord, class Sum>\nstruct WeightedPoint2D\
    \ { Coord x, y; Sum weight; };\n\ntemplate<class Coord>\nstruct QueryRectangle\
    \ { Coord xl, yl, xr, yr; };\n\ntemplate<class Coord, class Sum>\nstd::vector<Sum>\
    \ offline_point_rectangle_sum(\n    std::vector<WeightedPoint2D<Coord, Sum>> points,\n\
    \    const std::vector<QueryRectangle<Coord>>& queries) {\n    struct Event {\
    \ Coord x; std::size_t id; bool right; };\n    std::vector<Event> events;\n  \
    \  if (queries.size() > events.max_size()/2) throw std::length_error(\"too many\
    \ rectangle queries\");\n    events.reserve(queries.size()*2);\n    for (std::size_t\
    \ i = 0; i < queries.size(); ++i) {\n        const auto& q = queries[i];\n   \
    \     assert(!(q.xr < q.xl) && !(q.yr < q.yl));\n        if (q.xl < q.xr && q.yl\
    \ < q.yr) {\n            events.push_back({q.xl, i, false});\n            events.push_back({q.xr,\
    \ i, true});\n        }\n    }\n    std::vector<Sum> answer(queries.size());\n\
    \    if (points.empty() || events.empty()) return answer;\n\n    std::vector<Coord>\
    \ ys;\n    ys.reserve(points.size());\n    for (const auto& p : points) ys.push_back(p.y);\n\
    \    std::sort(ys.begin(), ys.end());\n    ys.erase(std::unique(ys.begin(), ys.end(),\n\
    \                         [](const Coord& a, const Coord& b) { return !(a < b)\
    \ && !(b < a); }),\n             ys.end());\n    auto id = [&](const Coord& y)\
    \ { return std::lower_bound(ys.begin(), ys.end(), y) - ys.begin(); };\n    std::sort(points.begin(),\
    \ points.end(), [](const auto& a, const auto& b) { return a.x < b.x; });\n   \
    \ std::sort(events.begin(), events.end(), [](const Event& a, const Event& b) {\
    \ return a.x < b.x; });\n\n    FenwickTree<Sum> fw(ys.size());\n    std::size_t\
    \ p = 0;\n    for (const auto& e : events) {\n        for (; p < points.size()\
    \ && points[p].x < e.x; ++p)\n            fw.add(id(points[p].y), points[p].weight);\n\
    \        const auto& q = queries[e.id];\n        const auto value = fw.sum(id(q.yl),\
    \ id(q.yr));\n        if (e.right) answer[e.id] = value - answer[e.id];\n    \
    \    else answer[e.id] = value; // Every nonempty query has xl < xr.\n    }\n\
    \    return answer;\n}\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/data-structure/OfflinePointRectangleSum.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/data-structure/OfflinePointRectangleSum.hpp.html\n\
    #include \"FenwickTree.hpp\"\n#include <algorithm>\n#include <cassert>\n#include\
    \ <cstddef>\n#include <stdexcept>\n#include <vector>\n\nnamespace eez::daily {\n\
    \ntemplate<class Coord, class Sum>\nstruct WeightedPoint2D { Coord x, y; Sum weight;\
    \ };\n\ntemplate<class Coord>\nstruct QueryRectangle { Coord xl, yl, xr, yr; };\n\
    \ntemplate<class Coord, class Sum>\nstd::vector<Sum> offline_point_rectangle_sum(\n\
    \    std::vector<WeightedPoint2D<Coord, Sum>> points,\n    const std::vector<QueryRectangle<Coord>>&\
    \ queries) {\n    struct Event { Coord x; std::size_t id; bool right; };\n   \
    \ std::vector<Event> events;\n    if (queries.size() > events.max_size()/2) throw\
    \ std::length_error(\"too many rectangle queries\");\n    events.reserve(queries.size()*2);\n\
    \    for (std::size_t i = 0; i < queries.size(); ++i) {\n        const auto& q\
    \ = queries[i];\n        assert(!(q.xr < q.xl) && !(q.yr < q.yl));\n        if\
    \ (q.xl < q.xr && q.yl < q.yr) {\n            events.push_back({q.xl, i, false});\n\
    \            events.push_back({q.xr, i, true});\n        }\n    }\n    std::vector<Sum>\
    \ answer(queries.size());\n    if (points.empty() || events.empty()) return answer;\n\
    \n    std::vector<Coord> ys;\n    ys.reserve(points.size());\n    for (const auto&\
    \ p : points) ys.push_back(p.y);\n    std::sort(ys.begin(), ys.end());\n    ys.erase(std::unique(ys.begin(),\
    \ ys.end(),\n                         [](const Coord& a, const Coord& b) { return\
    \ !(a < b) && !(b < a); }),\n             ys.end());\n    auto id = [&](const\
    \ Coord& y) { return std::lower_bound(ys.begin(), ys.end(), y) - ys.begin(); };\n\
    \    std::sort(points.begin(), points.end(), [](const auto& a, const auto& b)\
    \ { return a.x < b.x; });\n    std::sort(events.begin(), events.end(), [](const\
    \ Event& a, const Event& b) { return a.x < b.x; });\n\n    FenwickTree<Sum> fw(ys.size());\n\
    \    std::size_t p = 0;\n    for (const auto& e : events) {\n        for (; p\
    \ < points.size() && points[p].x < e.x; ++p)\n            fw.add(id(points[p].y),\
    \ points[p].weight);\n        const auto& q = queries[e.id];\n        const auto\
    \ value = fw.sum(id(q.yl), id(q.yr));\n        if (e.right) answer[e.id] = value\
    \ - answer[e.id];\n        else answer[e.id] = value; // Every nonempty query\
    \ has xl < xr.\n    }\n    return answer;\n}\n} // namespace eez::daily\n"
  dependsOn:
  - daily/data-structure/FenwickTree.hpp
  isVerificationFile: false
  path: daily/data-structure/OfflinePointRectangleSum.hpp
  requiredBy:
  - tests/daily_interval_majority_mo.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_ALL_AC
  verifiedWith:
  - verify/verify-yosupo-ds/yosupo-daily-rectangle-sum.test.cpp
documentation_of: daily/data-structure/OfflinePointRectangleSum.hpp
layout: document
title: "\u9759\u7684\u306A\u70B9\u96C6\u5408\u306E\u9577\u65B9\u5F62\u548C"
---

平面上の重み付きの点と、長方形 $[x_l,x_r)\times[y_l,y_r)$ の列が与えられる。
各長方形に含まれる点の重みの総和を、長方形の入力順に求める。

## API

- `offline_point_rectangle_sum(points,queries)`：点 `WeightedPoint2D<Coord,Sum>{x,y,weight}` と長方形 `QueryRectangle<Coord>{xl,yl,xr,yr}` の各ベクトルを渡す。
- `QueryRectangle` のフィールド順は左下の $x,y$、右上の $x,y$。左端・下端を含み、右端・上端は含みません。
  点の座標が重複すればそれぞれ加算し、幅または高さが $0$ なら答えは $0$。

座標は狭義弱順序の `<` で比較し、座標同士の差は使いません。各軸で端点が逆順でないことが前提。デバッグ時は `assert` で検査し、例外による入力検証は行わない。
点列は値渡しで、コピーを避けるなら `std::move(points)` で渡せます。`Sum{}` はゼロで、加減算および中間の累積値を表せること。負の重みも集計できるが、答えが範囲内でも内部の累積が表現範囲を外れないようにする。

## 計算量

点数 $N$、照会数 $Q$ に対し、時間 $O((N+Q)\log(N+Q))$、領域 $O(N+Q)$（$N+Q\ge2$、座標の比較・コピーと加減算を定数時間とする）。点が空、または非空の照会がなければ、関数内では $O(Q)$ で返り点を整列しない。左辺値で渡す点列のコピー費用は別に $O(N)$。$Q=0$ の早期終了は定数時間・領域。
$x$ 軸の順に走査し、$y$ 座標を圧縮した Fenwick 木で集計します。
