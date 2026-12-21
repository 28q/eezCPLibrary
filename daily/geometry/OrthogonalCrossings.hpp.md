---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: daily/data-structure/FenwickTree.hpp
    title: "Fenwick \u6728\uFF081 \u70B9\u30FB\u533A\u9593\u52A0\u7B97\u3068\u533A\
      \u9593\u548C\uFF09"
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/daily_spatial_tools.cpp
    title: tests/daily_spatial_tools.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/geometry/OrthogonalCrossings.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/geometry/OrthogonalCrossings.hpp
  bundledCode: "#line 2 \"daily/geometry/OrthogonalCrossings.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/geometry/OrthogonalCrossings.hpp.html\n\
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
    \ eez::daily\n#line 4 \"daily/geometry/OrthogonalCrossings.hpp\"\n#include <algorithm>\n\
    #line 6 \"daily/geometry/OrthogonalCrossings.hpp\"\n#include <cstdint>\n#include\
    \ <limits>\n#include <span>\n#line 11 \"daily/geometry/OrthogonalCrossings.hpp\"\
    \n\nnamespace eez::daily {\n\nstruct HorizontalSegment { std::int64_t y, x0, x1;\
    \ };\nstruct VerticalSegment { std::int64_t x, y0, y1; };\nstruct OrthogonalCrossings\
    \ {\n    std::uint64_t pairs;\n    std::vector<std::size_t> by_horizontal, by_vertical;\n\
    };\n\nnamespace orthogonal_crossings_detail {\nstruct Segment { std::int64_t fixed,\
    \ lo, hi; };\ninline std::vector<std::size_t> sweep(std::span<const Segment> active,\
    \ std::span<const Segment> query) {\n    struct Event { std::int64_t pos; int\
    \ type; std::size_t id; };\n    std::vector<std::int64_t> coord;\n    std::vector<Event>\
    \ events;\n    for (std::size_t i = 0; i < active.size(); ++i) {\n        auto\
    \ [f, l, r] = active[i];\n        coord.push_back(f);\n        events.push_back({l,\
    \ 0, i});\n        events.push_back({r, 2, i});\n    }\n    for (std::size_t i\
    \ = 0; i < query.size(); ++i) events.push_back({query[i].fixed, 1, i});\n    std::sort(coord.begin(),\
    \ coord.end());\n    coord.erase(std::unique(coord.begin(), coord.end()), coord.end());\n\
    \    std::sort(events.begin(), events.end(), [](auto a, auto b) {\n        return\
    \ a.pos != b.pos ? a.pos < b.pos : a.type < b.type;\n    });\n    auto lower =\
    \ [&](std::int64_t x) { return std::lower_bound(coord.begin(), coord.end(), x)\
    \ - coord.begin(); };\n    FenwickTree<std::size_t> counts(coord.size());\n  \
    \  std::vector<std::size_t> answer(query.size());\n    for (auto [x, k, i] : events)\
    \ {\n        if (k == 1) {\n            auto [f, lo, hi] = query[i];\n       \
    \     auto up = std::upper_bound(coord.begin(), coord.end(), hi) - coord.begin();\n\
    \            answer[i] = counts.sum(lower(lo), up);\n        } else {\n      \
    \      counts.add(lower(active[i].fixed), k == 0 ? 1 : std::size_t{0} - 1);\n\
    \        }\n        (void)x;\n    }\n    return answer;\n}\n} // namespace orthogonal_crossings_detail\n\
    \ninline OrthogonalCrossings orthogonal_crossings(std::span<const HorizontalSegment>\
    \ horizontal,\n                                                std::span<const\
    \ VerticalSegment> vertical) {\n    using namespace orthogonal_crossings_detail;\n\
    \    std::vector<Segment> h, v;\n    for (auto [y, a, b] : horizontal) h.push_back({y,\
    \ std::min(a, b), std::max(a, b)});\n    for (auto [x, a, b] : vertical) v.push_back({x,\
    \ std::min(a, b), std::max(a, b)});\n    OrthogonalCrossings out{0, sweep(v, h),\
    \ sweep(h, v)};\n    for (auto n : out.by_vertical) {\n        if (n > std::numeric_limits<std::uint64_t>::max()\
    \ - out.pairs)\n            throw std::overflow_error(\"orthogonal crossing pair\
    \ count\");\n        out.pairs += n;\n    }\n    return out;\n}\n\n} // namespace\
    \ eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/geometry/OrthogonalCrossings.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/geometry/OrthogonalCrossings.hpp.html\n\
    #include \"../data-structure/FenwickTree.hpp\"\n#include <algorithm>\n#include\
    \ <cstddef>\n#include <cstdint>\n#include <limits>\n#include <span>\n#include\
    \ <stdexcept>\n#include <vector>\n\nnamespace eez::daily {\n\nstruct HorizontalSegment\
    \ { std::int64_t y, x0, x1; };\nstruct VerticalSegment { std::int64_t x, y0, y1;\
    \ };\nstruct OrthogonalCrossings {\n    std::uint64_t pairs;\n    std::vector<std::size_t>\
    \ by_horizontal, by_vertical;\n};\n\nnamespace orthogonal_crossings_detail {\n\
    struct Segment { std::int64_t fixed, lo, hi; };\ninline std::vector<std::size_t>\
    \ sweep(std::span<const Segment> active, std::span<const Segment> query) {\n \
    \   struct Event { std::int64_t pos; int type; std::size_t id; };\n    std::vector<std::int64_t>\
    \ coord;\n    std::vector<Event> events;\n    for (std::size_t i = 0; i < active.size();\
    \ ++i) {\n        auto [f, l, r] = active[i];\n        coord.push_back(f);\n \
    \       events.push_back({l, 0, i});\n        events.push_back({r, 2, i});\n \
    \   }\n    for (std::size_t i = 0; i < query.size(); ++i) events.push_back({query[i].fixed,\
    \ 1, i});\n    std::sort(coord.begin(), coord.end());\n    coord.erase(std::unique(coord.begin(),\
    \ coord.end()), coord.end());\n    std::sort(events.begin(), events.end(), [](auto\
    \ a, auto b) {\n        return a.pos != b.pos ? a.pos < b.pos : a.type < b.type;\n\
    \    });\n    auto lower = [&](std::int64_t x) { return std::lower_bound(coord.begin(),\
    \ coord.end(), x) - coord.begin(); };\n    FenwickTree<std::size_t> counts(coord.size());\n\
    \    std::vector<std::size_t> answer(query.size());\n    for (auto [x, k, i] :\
    \ events) {\n        if (k == 1) {\n            auto [f, lo, hi] = query[i];\n\
    \            auto up = std::upper_bound(coord.begin(), coord.end(), hi) - coord.begin();\n\
    \            answer[i] = counts.sum(lower(lo), up);\n        } else {\n      \
    \      counts.add(lower(active[i].fixed), k == 0 ? 1 : std::size_t{0} - 1);\n\
    \        }\n        (void)x;\n    }\n    return answer;\n}\n} // namespace orthogonal_crossings_detail\n\
    \ninline OrthogonalCrossings orthogonal_crossings(std::span<const HorizontalSegment>\
    \ horizontal,\n                                                std::span<const\
    \ VerticalSegment> vertical) {\n    using namespace orthogonal_crossings_detail;\n\
    \    std::vector<Segment> h, v;\n    for (auto [y, a, b] : horizontal) h.push_back({y,\
    \ std::min(a, b), std::max(a, b)});\n    for (auto [x, a, b] : vertical) v.push_back({x,\
    \ std::min(a, b), std::max(a, b)});\n    OrthogonalCrossings out{0, sweep(v, h),\
    \ sweep(h, v)};\n    for (auto n : out.by_vertical) {\n        if (n > std::numeric_limits<std::uint64_t>::max()\
    \ - out.pairs)\n            throw std::overflow_error(\"orthogonal crossing pair\
    \ count\");\n        out.pairs += n;\n    }\n    return out;\n}\n\n} // namespace\
    \ eez::daily\n"
  dependsOn:
  - daily/data-structure/FenwickTree.hpp
  isVerificationFile: false
  path: daily/geometry/OrthogonalCrossings.hpp
  requiredBy:
  - tests/daily_spatial_tools.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/geometry/OrthogonalCrossings.hpp
layout: document
title: "\u6C34\u5E73\u7DDA\u5206\u3068\u5782\u76F4\u7DDA\u5206\u306E\u4EA4\u5DEE\u6570"
---

水平線分列と垂直線分列に対して、交差する組の総数と各線分が参加する組の個数を求める。

## API

- `HorizontalSegment{y,x0,x1}` と `VerticalSegment{x,y0,y1}` は閉線分。終点が逆順でもよく、長さ0も指定した向きの点として扱う。同一座標の点を水平側と垂直側に1つずつ指定すれば、その組を数える。
- `orthogonal_crossings(horizontal,vertical)`： `pairs` は総数（`std::uint64_t`、超過は `std::overflow_error`）。`by_horizontal` と `by_vertical` は各線分の交差相手数（`std::size_t`）を入力順に並べる。相手の番号や交点の座標は返さない。
- 端点の接触も含む。重複線分も別の入力として数え、同じ向きの線分同士の重なりは数えない。

座標は符号付き64ビット整数の全範囲。総本数 $N\ge2$ に対し $O(N\log N)$ 時間・$O(N)$ 空間。向きを入れ替えて2回掃引し、同一座標では開始・照会・終了の順で処理して端点を含める。
