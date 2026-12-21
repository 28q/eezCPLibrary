---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: daily/data-structure/FenwickTree.hpp
    title: "Fenwick \u6728\uFF081 \u70B9\u30FB\u533A\u9593\u52A0\u7B97\u3068\u533A\
      \u9593\u548C\uFF09"
  - icon: ':heavy_check_mark:'
    path: daily/data-structure/OfflinePointRectangleSum.hpp
    title: "\u9759\u7684\u306A\u70B9\u96C6\u5408\u306E\u9577\u65B9\u5F62\u548C"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':heavy_check_mark:'
  attributes:
    '*NOT_SPECIAL_COMMENTS*': ''
    PROBLEM: https://judge.yosupo.jp/problem/rectangle_sum
    links:
    - https://judge.yosupo.jp/problem/rectangle_sum
  bundledCode: "#line 1 \"verify/verify-yosupo-ds/yosupo-daily-rectangle-sum.test.cpp\"\
    \n#define PROBLEM \"https://judge.yosupo.jp/problem/rectangle_sum\"\n#line 2 \"\
    daily/data-structure/OfflinePointRectangleSum.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/data-structure/OfflinePointRectangleSum.hpp.html\n\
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
    \    return answer;\n}\n} // namespace eez::daily\n#line 4 \"verify/verify-yosupo-ds/yosupo-daily-rectangle-sum.test.cpp\"\
    \n#include <iostream>\n#line 7 \"verify/verify-yosupo-ds/yosupo-daily-rectangle-sum.test.cpp\"\
    \n\nint main() {\n    using namespace eez::daily;\n    std::ios::sync_with_stdio(false);\n\
    \    std::cin.tie(nullptr);\n    std::size_t n, q;\n    if (!(std::cin >> n >>\
    \ q)) return 0;\n    std::vector<WeightedPoint2D<int, long long>> points(n);\n\
    \    std::vector<QueryRectangle<int>> queries(q);\n    for (auto& p : points)\
    \ std::cin >> p.x >> p.y >> p.weight;\n    for (auto& r : queries) std::cin >>\
    \ r.xl >> r.yl >> r.xr >> r.yr;\n    for (auto x : offline_point_rectangle_sum(std::move(points),\
    \ queries)) std::cout << x << '\\n';\n}\n"
  code: "#define PROBLEM \"https://judge.yosupo.jp/problem/rectangle_sum\"\n#include\
    \ \"../../daily/data-structure/OfflinePointRectangleSum.hpp\"\n#include <cstddef>\n\
    #include <iostream>\n#include <utility>\n#include <vector>\n\nint main() {\n \
    \   using namespace eez::daily;\n    std::ios::sync_with_stdio(false);\n    std::cin.tie(nullptr);\n\
    \    std::size_t n, q;\n    if (!(std::cin >> n >> q)) return 0;\n    std::vector<WeightedPoint2D<int,\
    \ long long>> points(n);\n    std::vector<QueryRectangle<int>> queries(q);\n \
    \   for (auto& p : points) std::cin >> p.x >> p.y >> p.weight;\n    for (auto&\
    \ r : queries) std::cin >> r.xl >> r.yl >> r.xr >> r.yr;\n    for (auto x : offline_point_rectangle_sum(std::move(points),\
    \ queries)) std::cout << x << '\\n';\n}\n"
  dependsOn:
  - daily/data-structure/OfflinePointRectangleSum.hpp
  - daily/data-structure/FenwickTree.hpp
  isVerificationFile: true
  path: verify/verify-yosupo-ds/yosupo-daily-rectangle-sum.test.cpp
  requiredBy: []
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: TEST_ACCEPTED
  verifiedWith: []
documentation_of: verify/verify-yosupo-ds/yosupo-daily-rectangle-sum.test.cpp
layout: document
redirect_from:
- /verify/verify/verify-yosupo-ds/yosupo-daily-rectangle-sum.test.cpp
- /verify/verify/verify-yosupo-ds/yosupo-daily-rectangle-sum.test.cpp.html
title: verify/verify-yosupo-ds/yosupo-daily-rectangle-sum.test.cpp
---
