---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: daily/data-structure/FenwickTree.hpp
    title: "Fenwick \u6728\uFF081 \u70B9\u30FB\u533A\u9593\u52A0\u7B97\u3068\u533A\
      \u9593\u548C\uFF09"
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/daily_manhattan_distance_pairs.cpp
    title: tests/daily_manhattan_distance_pairs.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/geometry/ManhattanDistancePairs.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/geometry/ManhattanDistancePairs.hpp
  bundledCode: "#line 2 \"daily/geometry/ManhattanDistancePairs.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/geometry/ManhattanDistancePairs.hpp.html\n\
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
    \ eez::daily\n#line 4 \"daily/geometry/ManhattanDistancePairs.hpp\"\n#include\
    \ <algorithm>\n#line 6 \"daily/geometry/ManhattanDistancePairs.hpp\"\n#include\
    \ <cstdint>\n#include <limits>\n#include <optional>\n#include <span>\n#line 13\
    \ \"daily/geometry/ManhattanDistancePairs.hpp\"\n\nnamespace eez::daily {\n\n\
    class ManhattanDistancePairs {\npublic:\n    using I=std::int64_t;\n    using\
    \ U=std::uint64_t;\n    struct Point { I x,y; };\nprivate:\n    struct Entry {\
    \ I x; std::size_t y; };\n    std::vector<Entry> by_x_;\n    std::vector<I> ys_;\n\
    \    U total_=0,diameter_=0;\n\n    static U gap(I hi,I lo) { return U(hi)-U(lo);\
    \ }\n    U scan(U radius,U cutoff) const {\n        if (radius>=diameter_) return\
    \ total_;\n        std::vector<std::pair<std::size_t,std::size_t>> ranges(ys_.size());\n\
    \        for (std::size_t i=0,l=0,r=0;i<ys_.size();++i) {\n            while (gap(ys_[i],ys_[l])>radius)\
    \ ++l;\n            while (r<ys_.size() && (r<=i || gap(ys_[r],ys_[i])<=radius))\
    \ ++r;\n            ranges[i]={l,r};\n        }\n        FenwickTree<I> active(ys_.size());\n\
    \        U ans=0;\n        for (std::size_t l=0,r=0;r<by_x_.size();++r) {\n  \
    \          while (gap(by_x_[r].x,by_x_[l].x)>radius) active.add(by_x_[l++].y,-1);\n\
    \            const auto j=by_x_[r].y;\n            const auto [lo,hi]=ranges[j];\n\
    \            ans+=U(active.sum(lo,hi));\n            if (ans>=cutoff) return ans;\n\
    \            active.add(j,1);\n        }\n        return ans;\n    }\npublic:\n\
    \    explicit ManhattanDistancePairs(std::span<const Point> points) {\n      \
    \  static_assert(std::numeric_limits<std::size_t>::digits<=64);\n        const\
    \ U n=points.size();\n        if (n>1) {\n            const U a=n%2?n:n/2,b=n%2?(n-1)/2:n-1;\n\
    \            if (a>std::numeric_limits<U>::max()/b)\n                throw std::length_error(\"\
    too many Manhattan distance pairs\");\n            total_=a*b;\n        }\n  \
    \      ys_.reserve(points.size());\n        by_x_.reserve(points.size());\n  \
    \      for (auto [x,y]:points) {\n            constexpr I bound=(I{1}<<62)-1;\n\
    \            if (x < -bound || x > bound || y < -bound || y > bound)\n       \
    \         throw std::out_of_range(\"Manhattan distance coordinate out of range\"\
    );\n            ys_.push_back(x-y);\n        }\n        if (points.empty()) return;\n\
    \        std::sort(ys_.begin(),ys_.end());\n        ys_.erase(std::unique(ys_.begin(),ys_.end()),ys_.end());\n\
    \        for (auto [x,y]:points) {\n            const auto j=std::lower_bound(ys_.begin(),ys_.end(),x-y)-ys_.begin();\n\
    \            by_x_.push_back({x+y,std::size_t(j)});\n        }\n        std::sort(by_x_.begin(),by_x_.end(),[](Entry\
    \ x,Entry y){return x.x<y.x;});\n        diameter_=std::max(gap(by_x_.back().x,by_x_.front().x),gap(ys_.back(),ys_.front()));\n\
    \    }\n    U pairs() const { return total_; }\n    U count_at_most(U radius)\
    \ const { return scan(radius,total_); }\n\n    std::optional<U> kth(U k) const\
    \ {\n        if (k>=total_) return std::nullopt;\n        U lo=0,hi=diameter_;\n\
    \        while (lo<hi) {\n            const U mid=lo+(hi-lo)/2;\n            if\
    \ (scan(mid,k+1)>k) hi=mid;\n            else lo=mid+1;\n        }\n        return\
    \ lo;\n    }\n};\n\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/geometry/ManhattanDistancePairs.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/geometry/ManhattanDistancePairs.hpp.html\n\
    #include \"../data-structure/FenwickTree.hpp\"\n#include <algorithm>\n#include\
    \ <cstddef>\n#include <cstdint>\n#include <limits>\n#include <optional>\n#include\
    \ <span>\n#include <stdexcept>\n#include <utility>\n#include <vector>\n\nnamespace\
    \ eez::daily {\n\nclass ManhattanDistancePairs {\npublic:\n    using I=std::int64_t;\n\
    \    using U=std::uint64_t;\n    struct Point { I x,y; };\nprivate:\n    struct\
    \ Entry { I x; std::size_t y; };\n    std::vector<Entry> by_x_;\n    std::vector<I>\
    \ ys_;\n    U total_=0,diameter_=0;\n\n    static U gap(I hi,I lo) { return U(hi)-U(lo);\
    \ }\n    U scan(U radius,U cutoff) const {\n        if (radius>=diameter_) return\
    \ total_;\n        std::vector<std::pair<std::size_t,std::size_t>> ranges(ys_.size());\n\
    \        for (std::size_t i=0,l=0,r=0;i<ys_.size();++i) {\n            while (gap(ys_[i],ys_[l])>radius)\
    \ ++l;\n            while (r<ys_.size() && (r<=i || gap(ys_[r],ys_[i])<=radius))\
    \ ++r;\n            ranges[i]={l,r};\n        }\n        FenwickTree<I> active(ys_.size());\n\
    \        U ans=0;\n        for (std::size_t l=0,r=0;r<by_x_.size();++r) {\n  \
    \          while (gap(by_x_[r].x,by_x_[l].x)>radius) active.add(by_x_[l++].y,-1);\n\
    \            const auto j=by_x_[r].y;\n            const auto [lo,hi]=ranges[j];\n\
    \            ans+=U(active.sum(lo,hi));\n            if (ans>=cutoff) return ans;\n\
    \            active.add(j,1);\n        }\n        return ans;\n    }\npublic:\n\
    \    explicit ManhattanDistancePairs(std::span<const Point> points) {\n      \
    \  static_assert(std::numeric_limits<std::size_t>::digits<=64);\n        const\
    \ U n=points.size();\n        if (n>1) {\n            const U a=n%2?n:n/2,b=n%2?(n-1)/2:n-1;\n\
    \            if (a>std::numeric_limits<U>::max()/b)\n                throw std::length_error(\"\
    too many Manhattan distance pairs\");\n            total_=a*b;\n        }\n  \
    \      ys_.reserve(points.size());\n        by_x_.reserve(points.size());\n  \
    \      for (auto [x,y]:points) {\n            constexpr I bound=(I{1}<<62)-1;\n\
    \            if (x < -bound || x > bound || y < -bound || y > bound)\n       \
    \         throw std::out_of_range(\"Manhattan distance coordinate out of range\"\
    );\n            ys_.push_back(x-y);\n        }\n        if (points.empty()) return;\n\
    \        std::sort(ys_.begin(),ys_.end());\n        ys_.erase(std::unique(ys_.begin(),ys_.end()),ys_.end());\n\
    \        for (auto [x,y]:points) {\n            const auto j=std::lower_bound(ys_.begin(),ys_.end(),x-y)-ys_.begin();\n\
    \            by_x_.push_back({x+y,std::size_t(j)});\n        }\n        std::sort(by_x_.begin(),by_x_.end(),[](Entry\
    \ x,Entry y){return x.x<y.x;});\n        diameter_=std::max(gap(by_x_.back().x,by_x_.front().x),gap(ys_.back(),ys_.front()));\n\
    \    }\n    U pairs() const { return total_; }\n    U count_at_most(U radius)\
    \ const { return scan(radius,total_); }\n\n    std::optional<U> kth(U k) const\
    \ {\n        if (k>=total_) return std::nullopt;\n        U lo=0,hi=diameter_;\n\
    \        while (lo<hi) {\n            const U mid=lo+(hi-lo)/2;\n            if\
    \ (scan(mid,k+1)>k) hi=mid;\n            else lo=mid+1;\n        }\n        return\
    \ lo;\n    }\n};\n\n} // namespace eez::daily\n"
  dependsOn:
  - daily/data-structure/FenwickTree.hpp
  isVerificationFile: false
  path: daily/geometry/ManhattanDistancePairs.hpp
  requiredBy:
  - tests/daily_manhattan_distance_pairs.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/geometry/ManhattanDistancePairs.hpp
layout: document
title: "\u30DE\u30F3\u30CF\u30C3\u30BF\u30F3\u8DDD\u96E2\u304C\u95BE\u5024\u4EE5\u4E0B\
  \u306E\u70B9\u5BFE\u6570\u3068\u9806\u4F4D\u9078\u629E"
---

## 問題

固定した平面上の整数点列に対して、マンハッタン距離が指定値以下の点対の個数を求める。または全点対の距離を昇順に並べたときの指定順位の距離を求める。

## API

- `ManhattanDistancePairs(points)`：`Point{x,y}` の列。異なる入力番号の順序なし組を数える。同座標でも別の入力なら距離0の対になる。
- `pairs()`：全点対数。`count_at_most(radius)`：距離が `radius` 以下の点対数。閾値が点集合の直径以上なら、全件数を直ちに返す。
- `kth(k)`：0始まり順位 $k$ の距離。同じ距離でも異なる点対なら順位上は別の項目。範囲外（点が0個または1個の場合を含む）は `nullopt`。
- 入力の座標は絶対値 $2^{62}-1$ 以下。距離・順位・個数は符号なし64ビット。座標が範囲外なら `std::out_of_range`、全点対数が型に収まらなければ `std::length_error`。

~~~cpp
#include "daily/geometry/ManhattanDistancePairs.hpp"
#include <cassert>
int main() {
    using M=eez::daily::ManhattanDistancePairs;
    const M::Point points[] = { {0,0}, {0,0}, {1,2} };
    const M index(points);
    assert(index.count_at_most(2)==1 && index.kth(2)==3);
}
~~~

## 計算量

点数 $N$ に対して構築・閾値照会は各 $O(N\log N)$、領域 $O(N)$。
距離の最大値のビット数を $B$ として、順位選択は $O((B+1)N\log N)$（二分探索は最大64回）。

座標を $(x+y,x-y)$ に写すと、元のマンハッタン距離は変換後の最大座標差になる。一方の座標で窓を動かし、他方の座標差が閾値以下となる点数を Fenwick 木で数える。
