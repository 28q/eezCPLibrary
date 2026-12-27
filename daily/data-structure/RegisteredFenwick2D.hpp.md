---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: benchmarks/sparse_inversion_edits.cpp
    title: benchmarks/sparse_inversion_edits.cpp
  - icon: ':warning:'
    path: daily/data-structure/DynamicInversionCount.hpp
    title: "\u70B9\u4EE3\u5165\u3042\u308A\u306E\u5168\u8EE2\u5012\u6570"
  - icon: ':warning:'
    path: daily/data-structure/DynamicRangeHeavyHitters.hpp
    title: "\u70B9\u7F6E\u63DB\u4ED8\u304D\u533A\u9593\u306E\u91CD\u307F\u4ED8\u304D\
      \u983B\u51FA\u5024"
  - icon: ':warning:'
    path: daily/data-structure/OfflineDynamicDistinctCount.hpp
    title: "\u70B9\u4EE3\u5165\u3042\u308A\u306E\u533A\u9593\u5185\u7570\u306A\u308B\
      \u5024\u306E\u500B\u6570"
  - icon: ':warning:'
    path: daily/data-structure/OnlineRangeInversions.hpp
    title: "\u70B9\u7F6E\u63DB\u4ED8\u304D\u533A\u9593\u8EE2\u5012\u6570"
  - icon: ':heavy_check_mark:'
    path: daily/data-structure/RegisteredRectangleAddSum.hpp
    title: "\u767B\u9332\u6E08\u307F\u9577\u65B9\u5F62\u306E\u52A0\u7B97\u3068\u683C\
      \u5B50\u70B9\u306E\u30AA\u30F3\u30E9\u30A4\u30F3\u7DCF\u548C"
  - icon: ':warning:'
    path: tests/daily_distinct_modulo_snapshots.cpp
    title: tests/daily_distinct_modulo_snapshots.cpp
  - icon: ':warning:'
    path: tests/daily_dynamic_range_heavy_hitters.cpp
    title: tests/daily_dynamic_range_heavy_hitters.cpp
  - icon: ':warning:'
    path: tests/daily_online_range_inversions.cpp
    title: tests/daily_online_range_inversions.cpp
  - icon: ':warning:'
    path: tests/daily_rank_inversion_rectangle.cpp
    title: tests/daily_rank_inversion_rectangle.cpp
  - icon: ':warning:'
    path: tests/fast_sparse_inversion_edit_index.cpp
    title: tests/fast_sparse_inversion_edit_index.cpp
  - icon: ':warning:'
    path: tests/registered_fenwick2d.cpp
    title: tests/registered_fenwick2d.cpp
  _extendedVerifiedWith:
  - icon: ':heavy_check_mark:'
    path: verify/verify-yosupo-ds/yosupo-daily-registered-rectangle-add-sum.test.cpp
    title: verify/verify-yosupo-ds/yosupo-daily-registered-rectangle-add-sum.test.cpp
  - icon: ':heavy_check_mark:'
    path: verify/verify-yosupo-ds/yosupo-point-add-rectangle-sum.test.cpp
    title: verify/verify-yosupo-ds/yosupo-point-add-rectangle-sum.test.cpp
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':heavy_check_mark:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/data-structure/RegisteredFenwick2D.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/data-structure/RegisteredFenwick2D.hpp
  bundledCode: "#line 2 \"daily/data-structure/RegisteredFenwick2D.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/data-structure/RegisteredFenwick2D.hpp.html\n\
    \n#include <algorithm>\n#include <cstddef>\n#include <span>\n#include <utility>\n\
    #include <vector>\n\nnamespace eez::daily {\n\n// T is an additive abelian group\
    \ with identity T{}.\ntemplate<class T>\nclass RegisteredFenwick2D {\npublic:\n\
    \    using Coord = long long;\n    using Point = std::pair<Coord,Coord>;\n\nprivate:\n\
    \    struct Node {\n        std::vector<Coord> ys;\n        std::vector<T> tree;\n\
    \    };\n    std::vector<Point> points;\n    std::vector<Coord> xs;\n    std::vector<Node>\
    \ nodes;\n\n    static std::size_t lowbit(std::size_t i) { return i & (0-i); }\n\
    \npublic:\n    explicit RegisteredFenwick2D(std::span<const Point> registered)\
    \ {\n        points.assign(registered.begin(),registered.end());\n        std::sort(points.begin(),points.end());\n\
    \        points.erase(std::unique(points.begin(),points.end()),points.end());\n\
    \        // Release input-duplicate capacity before keeping this table.\n    \
    \    std::vector<Point>(points).swap(points);\n        for (auto [x,y] : points)\n\
    \            if (xs.empty() || xs.back()!=x) xs.push_back(x);\n        nodes.resize(xs.size()+1);\n\
    \        auto by_y = points;\n        std::sort(by_y.begin(),by_y.end(),[](Point\
    \ a,Point b) {\n            return a.second<b.second;\n        });\n        for\
    \ (auto [x,y] : by_y) {\n            auto i = std::size_t(std::lower_bound(xs.begin(),xs.end(),x)-xs.begin())+1;\n\
    \            for (; i<nodes.size(); i+=lowbit(i)) {\n                auto& ys=nodes[i].ys;\n\
    \                if (ys.empty() || ys.back()!=y) ys.push_back(y);\n          \
    \  }\n        }\n        for (auto& node : nodes) node.tree.resize(node.ys.size()+1);\n\
    \    }\n\n    // Returns false without changing anything if this exact pair is\
    \ absent.\n    bool add(Coord x,Coord y,const T& delta) {\n        if (!std::binary_search(points.begin(),points.end(),Point{x,y}))\
    \ return false;\n        auto i=std::size_t(std::lower_bound(xs.begin(),xs.end(),x)-xs.begin())+1;\n\
    \        for (; i<nodes.size(); i+=lowbit(i)) {\n            auto& [ys,bit]=nodes[i];\n\
    \            auto j=std::size_t(std::lower_bound(ys.begin(),ys.end(),y)-ys.begin())+1;\n\
    \            for (; j<bit.size(); j+=lowbit(j)) bit[j]=bit[j]+delta;\n       \
    \ }\n        return true;\n    }\n\n    // Coordinates strictly below x and strictly\
    \ below y.\n    T prefix(Coord x,Coord y) const {\n        T sum{};\n        auto\
    \ i=std::size_t(std::lower_bound(xs.begin(),xs.end(),x)-xs.begin());\n       \
    \ for (; i; i-=lowbit(i)) {\n            const auto& [ys,bit]=nodes[i];\n    \
    \        auto j=std::size_t(std::lower_bound(ys.begin(),ys.end(),y)-ys.begin());\n\
    \            for (; j; j-=lowbit(j)) sum=sum+bit[j];\n        }\n        return\
    \ sum;\n    }\n\n    T rectangle(Coord l,Coord r,Coord d,Coord u) const {\n  \
    \      if (l>=r || d>=u) return T{};\n        return (prefix(r,u)-prefix(l,u))-(prefix(r,d)-prefix(l,d));\n\
    \    }\n};\n\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/data-structure/RegisteredFenwick2D.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/data-structure/RegisteredFenwick2D.hpp.html\n\
    \n#include <algorithm>\n#include <cstddef>\n#include <span>\n#include <utility>\n\
    #include <vector>\n\nnamespace eez::daily {\n\n// T is an additive abelian group\
    \ with identity T{}.\ntemplate<class T>\nclass RegisteredFenwick2D {\npublic:\n\
    \    using Coord = long long;\n    using Point = std::pair<Coord,Coord>;\n\nprivate:\n\
    \    struct Node {\n        std::vector<Coord> ys;\n        std::vector<T> tree;\n\
    \    };\n    std::vector<Point> points;\n    std::vector<Coord> xs;\n    std::vector<Node>\
    \ nodes;\n\n    static std::size_t lowbit(std::size_t i) { return i & (0-i); }\n\
    \npublic:\n    explicit RegisteredFenwick2D(std::span<const Point> registered)\
    \ {\n        points.assign(registered.begin(),registered.end());\n        std::sort(points.begin(),points.end());\n\
    \        points.erase(std::unique(points.begin(),points.end()),points.end());\n\
    \        // Release input-duplicate capacity before keeping this table.\n    \
    \    std::vector<Point>(points).swap(points);\n        for (auto [x,y] : points)\n\
    \            if (xs.empty() || xs.back()!=x) xs.push_back(x);\n        nodes.resize(xs.size()+1);\n\
    \        auto by_y = points;\n        std::sort(by_y.begin(),by_y.end(),[](Point\
    \ a,Point b) {\n            return a.second<b.second;\n        });\n        for\
    \ (auto [x,y] : by_y) {\n            auto i = std::size_t(std::lower_bound(xs.begin(),xs.end(),x)-xs.begin())+1;\n\
    \            for (; i<nodes.size(); i+=lowbit(i)) {\n                auto& ys=nodes[i].ys;\n\
    \                if (ys.empty() || ys.back()!=y) ys.push_back(y);\n          \
    \  }\n        }\n        for (auto& node : nodes) node.tree.resize(node.ys.size()+1);\n\
    \    }\n\n    // Returns false without changing anything if this exact pair is\
    \ absent.\n    bool add(Coord x,Coord y,const T& delta) {\n        if (!std::binary_search(points.begin(),points.end(),Point{x,y}))\
    \ return false;\n        auto i=std::size_t(std::lower_bound(xs.begin(),xs.end(),x)-xs.begin())+1;\n\
    \        for (; i<nodes.size(); i+=lowbit(i)) {\n            auto& [ys,bit]=nodes[i];\n\
    \            auto j=std::size_t(std::lower_bound(ys.begin(),ys.end(),y)-ys.begin())+1;\n\
    \            for (; j<bit.size(); j+=lowbit(j)) bit[j]=bit[j]+delta;\n       \
    \ }\n        return true;\n    }\n\n    // Coordinates strictly below x and strictly\
    \ below y.\n    T prefix(Coord x,Coord y) const {\n        T sum{};\n        auto\
    \ i=std::size_t(std::lower_bound(xs.begin(),xs.end(),x)-xs.begin());\n       \
    \ for (; i; i-=lowbit(i)) {\n            const auto& [ys,bit]=nodes[i];\n    \
    \        auto j=std::size_t(std::lower_bound(ys.begin(),ys.end(),y)-ys.begin());\n\
    \            for (; j; j-=lowbit(j)) sum=sum+bit[j];\n        }\n        return\
    \ sum;\n    }\n\n    T rectangle(Coord l,Coord r,Coord d,Coord u) const {\n  \
    \      if (l>=r || d>=u) return T{};\n        return (prefix(r,u)-prefix(l,u))-(prefix(r,d)-prefix(l,d));\n\
    \    }\n};\n\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/data-structure/RegisteredFenwick2D.hpp
  requiredBy:
  - tests/daily_online_range_inversions.cpp
  - tests/daily_dynamic_range_heavy_hitters.cpp
  - tests/daily_distinct_modulo_snapshots.cpp
  - tests/fast_sparse_inversion_edit_index.cpp
  - tests/registered_fenwick2d.cpp
  - tests/daily_rank_inversion_rectangle.cpp
  - benchmarks/sparse_inversion_edits.cpp
  - daily/data-structure/OnlineRangeInversions.hpp
  - daily/data-structure/DynamicInversionCount.hpp
  - daily/data-structure/DynamicRangeHeavyHitters.hpp
  - daily/data-structure/RegisteredRectangleAddSum.hpp
  - daily/data-structure/OfflineDynamicDistinctCount.hpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_ALL_AC
  verifiedWith:
  - verify/verify-yosupo-ds/yosupo-point-add-rectangle-sum.test.cpp
  - verify/verify-yosupo-ds/yosupo-daily-registered-rectangle-add-sum.test.cpp
documentation_of: daily/data-structure/RegisteredFenwick2D.hpp
layout: document
title: "\u5EA7\u6A19\u3092\u4E8B\u524D\u767B\u9332\u3059\u308B\u758E\u306A2\u6B21\u5143\
  \ Fenwick \u6728 (RegisteredFenwick2D)"
---

更新に使う座標対の一覧に対し、登録点の重みの加算と、任意の半開長方形内の重みの総和を求める。
照会境界の事前登録は不要。

```cpp
#include "daily/data-structure/RegisteredFenwick2D.hpp"

int main() {
    std::vector<std::pair<long long, long long>> points;
    points.emplace_back(-2, 7);
    points.emplace_back(10, 9);
    eez::daily::RegisteredFenwick2D<long long> sums(points);
    if (!sums.add(-2, 7, 4) || !sums.add(10, 9, 6)) return 1;
    return sums.rectangle(-10, 0, 0, 12) != 4;
}
```

## API

型名は `eez::daily::RegisteredFenwick2D<T>` です。
座標は `long long` で、`Point` は座標の組です。
`T{}` は加法単位元とし、`+` と `-` は加法可換群の演算とします。
固定幅整数を重みに使う場合は、中間計算も表現範囲に収めてください。

- `RegisteredFenwick2D(std::span<const Point> registered)`:
  更新できる座標を登録します。重複は一つにまとめ、初期値はすべて `T{}` です。
- `bool add(Coord x, Coord y, const T& delta)`:
  登録済みの点に `delta` を加算して `true` を返します。
  座標対そのものが未登録なら、状態を変えず `false` を返す。
  $x$ と $y$ が別々の登録点に含まれるだけでは更新できない。
- `T prefix(Coord x, Coord y) const`:
  横座標が `x` 未満、縦座標が `y` 未満の点の重みの総和です。
- `T rectangle(Coord l, Coord r, Coord d, Coord u) const`:
  半開長方形 `[l,r) × [d,u)` 内の総和です。
  幅または高さが正でなければ、境界の逆転も含め、例外ではなく `T{}` を定数時間で返す。

入力座標数を N、重複を除いた点数を K とします。
構築は $O(N\log N)$ 時間、ピーク領域は $O(N+K\log K)$（$K\le1$ なら $O(N)$、空入力は定数）。$N\le1$ の構築は定数時間。
構築後は $O(K\log K)$ 領域、更新・照会は $O(\log^2(K+2))$ 時間。異なる登録点が $1$ 個以下なら保持領域は定数。
座標同士の加減算はせず、大小比較だけで処理します。
右端・上端は排他的。`LLONG_MAX` を片方の座標に持つ点は登録・加算できるが、`prefix` や `rectangle` でその点を含めることはできない。必要なら座標を順序保存で振り直す。

横座標で外側の Fenwick 木を作り、各節が管轄する点の縦座標だけを
内側の Fenwick 木に登録します。`prefix` の 4 通りの差から長方形和を求めます。
C++20 で動作し、AVX2 は不要です。
