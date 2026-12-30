---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/daily_offline_toolkit.cpp
    title: tests/daily_offline_toolkit.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/OfflineDominance3D.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/OfflineDominance3D.hpp
  bundledCode: "#line 2 \"daily/algorithm/OfflineDominance3D.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/OfflineDominance3D.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <vector>\n\
    \nnamespace eez::daily {\nstruct Point3D { std::int64_t x, y, z; };\nstruct WeightedPoint3D\
    \ { Point3D point; long long weight; };\n\n// For each q return sum of all point\
    \ weights with p.x <= q.x, p.y <= q.y, p.z <= q.z.\ninline std::vector<long long>\
    \ offline_dominance_3d(const std::vector<WeightedPoint3D>& points,\n         \
    \                                         const std::vector<Point3D>& queries)\
    \ {\n    struct Event { std::int64_t x, y; std::size_t z, id; long long weight;\
    \ };\n    std::vector<std::int64_t> zs;\n    zs.reserve(points.size());\n    for\
    \ (const auto& p : points) zs.push_back(p.point.z);\n    std::sort(zs.begin(),\
    \ zs.end());\n    zs.erase(std::unique(zs.begin(), zs.end()), zs.end());\n   \
    \ std::vector<Event> a;\n    a.reserve(points.size() + queries.size());\n    const\
    \ auto point_id = queries.size();\n    for (const auto& p : points) {\n      \
    \  const auto [x,y,z] = p.point;\n        auto rank = std::lower_bound(zs.begin(),\
    \ zs.end(), z) - zs.begin();\n        a.push_back({x,y,static_cast<std::size_t>(rank)+1,point_id,p.weight});\n\
    \    }\n    for (std::size_t id = 0; id < queries.size(); ++id) {\n        const\
    \ auto [x,y,z] = queries[id];\n        auto rank = std::upper_bound(zs.begin(),\
    \ zs.end(), z) - zs.begin();\n        a.push_back({x,y,static_cast<std::size_t>(rank),id,0});\n\
    \    }\n    std::sort(a.begin(), a.end(), [&](const Event& a, const Event& b)\
    \ {\n        return a.x != b.x ? a.x < b.x : a.id == point_id && b.id != point_id;\n\
    \    });\n    std::vector<Event> temp(a.size());\n    std::vector<long long> ans(queries.size()),\
    \ bit(zs.size()+1);\n    const auto update = [&](std::size_t z, long long weight,\
    \ bool remove) {\n        for (; z < bit.size(); z += z & -z) {\n            if\
    \ (remove) bit[z] -= weight;\n            else bit[z] += weight;\n        }\n\
    \    };\n    const auto visit = [&](auto&& self, std::size_t l, std::size_t r)\
    \ -> void {\n        if (r - l < 2) return;\n        const auto m = l + (r-l)\
    \ / 2;\n        self(self,l,m);\n        self(self,m,r);\n        auto i=l;\n\
    \        for (auto j=m;j<r;++j) if (a[j].id != point_id) {\n            while\
    \ (i<m && a[i].y<=a[j].y) {\n                if (a[i].id==point_id) update(a[i].z,a[i].weight,false);\n\
    \                ++i;\n            }\n            long long s=0;\n           \
    \ for (auto z=a[j].z;z;z-=z&-z) s+=bit[z];\n            ans[a[j].id]+=s;\n   \
    \     }\n        for (auto k=l;k<i;++k)\n            if (a[k].id==point_id) update(a[k].z,a[k].weight,true);\n\
    \        std::merge(a.begin()+l,a.begin()+m,a.begin()+m,a.begin()+r,temp.begin()+l,\n\
    \                   [](const Event& a,const Event& b) { return a.y<b.y; });\n\
    \        std::copy(temp.begin()+l,temp.begin()+r,a.begin()+l);\n    };\n    visit(visit,0,a.size());\n\
    \    return ans;\n}\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/OfflineDominance3D.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/OfflineDominance3D.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <vector>\n\
    \nnamespace eez::daily {\nstruct Point3D { std::int64_t x, y, z; };\nstruct WeightedPoint3D\
    \ { Point3D point; long long weight; };\n\n// For each q return sum of all point\
    \ weights with p.x <= q.x, p.y <= q.y, p.z <= q.z.\ninline std::vector<long long>\
    \ offline_dominance_3d(const std::vector<WeightedPoint3D>& points,\n         \
    \                                         const std::vector<Point3D>& queries)\
    \ {\n    struct Event { std::int64_t x, y; std::size_t z, id; long long weight;\
    \ };\n    std::vector<std::int64_t> zs;\n    zs.reserve(points.size());\n    for\
    \ (const auto& p : points) zs.push_back(p.point.z);\n    std::sort(zs.begin(),\
    \ zs.end());\n    zs.erase(std::unique(zs.begin(), zs.end()), zs.end());\n   \
    \ std::vector<Event> a;\n    a.reserve(points.size() + queries.size());\n    const\
    \ auto point_id = queries.size();\n    for (const auto& p : points) {\n      \
    \  const auto [x,y,z] = p.point;\n        auto rank = std::lower_bound(zs.begin(),\
    \ zs.end(), z) - zs.begin();\n        a.push_back({x,y,static_cast<std::size_t>(rank)+1,point_id,p.weight});\n\
    \    }\n    for (std::size_t id = 0; id < queries.size(); ++id) {\n        const\
    \ auto [x,y,z] = queries[id];\n        auto rank = std::upper_bound(zs.begin(),\
    \ zs.end(), z) - zs.begin();\n        a.push_back({x,y,static_cast<std::size_t>(rank),id,0});\n\
    \    }\n    std::sort(a.begin(), a.end(), [&](const Event& a, const Event& b)\
    \ {\n        return a.x != b.x ? a.x < b.x : a.id == point_id && b.id != point_id;\n\
    \    });\n    std::vector<Event> temp(a.size());\n    std::vector<long long> ans(queries.size()),\
    \ bit(zs.size()+1);\n    const auto update = [&](std::size_t z, long long weight,\
    \ bool remove) {\n        for (; z < bit.size(); z += z & -z) {\n            if\
    \ (remove) bit[z] -= weight;\n            else bit[z] += weight;\n        }\n\
    \    };\n    const auto visit = [&](auto&& self, std::size_t l, std::size_t r)\
    \ -> void {\n        if (r - l < 2) return;\n        const auto m = l + (r-l)\
    \ / 2;\n        self(self,l,m);\n        self(self,m,r);\n        auto i=l;\n\
    \        for (auto j=m;j<r;++j) if (a[j].id != point_id) {\n            while\
    \ (i<m && a[i].y<=a[j].y) {\n                if (a[i].id==point_id) update(a[i].z,a[i].weight,false);\n\
    \                ++i;\n            }\n            long long s=0;\n           \
    \ for (auto z=a[j].z;z;z-=z&-z) s+=bit[z];\n            ans[a[j].id]+=s;\n   \
    \     }\n        for (auto k=l;k<i;++k)\n            if (a[k].id==point_id) update(a[k].z,a[k].weight,true);\n\
    \        std::merge(a.begin()+l,a.begin()+m,a.begin()+m,a.begin()+r,temp.begin()+l,\n\
    \                   [](const Event& a,const Event& b) { return a.y<b.y; });\n\
    \        std::copy(temp.begin()+l,temp.begin()+r,a.begin()+l);\n    };\n    visit(visit,0,a.size());\n\
    \    return ans;\n}\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/OfflineDominance3D.hpp
  requiredBy:
  - tests/daily_offline_toolkit.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/OfflineDominance3D.hpp
layout: document
title: "3\u6B21\u5143\u7D2F\u7A4D\u91CD\u307F\uFF08\u76F4\u4EA4\u512A\u8D8A\u30AF\u30A8\
  \u30EA\uFF09"
---

重み付き点と照会点に対して、各座標が対応する照会座標以下である点の重みの和を求める。

## API

- `offline_dominance_3d(points,queries)`：点は `vector<WeightedPoint3D>`、照会は `vector<Point3D>`。
  各点を `{ {x,y,z}, weight }`、照会を `{x,y,z}` で指定します。
- 照会 $(X,Y,Z)$ には $x\leq X,\ y\leq Y,\ z\leq Z$ をすべて満たす点の重みを合計する。同じ座標に複数の点を置ける。負の重みも扱う。
- 回答は `vector<long long>` で元の照会順。どの点も条件を満たさなければ $0$。
  半開直方体には、各軸で厳密に境界未満となる累積和を使い、呼び出し側で包除する。整数境界 $b$ を $b-1$ に変換できる場合はこれで表せるが、`INT64_MIN` 未満を含む累積和は $0$ とし、減算しない。

## 制約（適用条件）

座標は `int64_t`。重み和の途中計算は `long long` で、あふれを検査しません。
任意の点の部分集合の重み和がこの型に収まれば安全。照会の最終答えだけが範囲内でも、内部で蓄える部分和の表現範囲は別に必要。

## 計算量

点と照会の合計数を $T$、点の異なる第 3 座標数を $K$ とする。$T\ge2$ で時間 $O(T\log T\log(K+2))$、領域 $O(T)$。照会が空でも点の整列・分割統治は実行する。
