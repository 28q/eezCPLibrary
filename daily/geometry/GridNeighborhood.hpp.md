---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: daily/geometry/IntegerGeometry.hpp
    title: "\u6574\u6570\u70B9\u30FB\u7DDA\u5206\u306E\u4F4D\u7F6E\u95A2\u4FC2"
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/daily_geometry_metrics.cpp
    title: tests/daily_geometry_metrics.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/geometry/GridNeighborhood.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/geometry/GridNeighborhood.hpp
  bundledCode: "#line 2 \"daily/geometry/GridNeighborhood.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/geometry/GridNeighborhood.hpp.html\n\
    #line 2 \"daily/geometry/IntegerGeometry.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/geometry/IntegerGeometry.hpp.html\n\
    #include <algorithm>\n#include <compare>\n#include <cstdint>\n\nnamespace eez::daily\
    \ {\n\n// Each coordinate must lie in [-10^9, 10^9].\nstruct IntPoint {\n    std::int64_t\
    \ x, y;\n    friend auto operator<=>(const IntPoint&, const IntPoint&) = default;\n\
    };\n\nconstexpr std::int64_t cross(IntPoint a, IntPoint b, IntPoint c) {\n   \
    \ return (b.x - a.x) * (c.y - a.y) - (b.y - a.y) * (c.x - a.x);\n}\nconstexpr\
    \ int orientation(IntPoint a, IntPoint b, IntPoint c) {\n    auto v = cross(a,\
    \ b, c);\n    return (v > 0) - (v < 0);\n}\nconstexpr bool on_segment(IntPoint\
    \ a, IntPoint b, IntPoint p) {\n    return cross(a, b, p) == 0 && std::min(a,\
    \ b) <= p && p <= std::max(a, b);\n}\nconstexpr std::int64_t squared_distance(IntPoint\
    \ a, IntPoint b) {\n    auto x = a.x - b.x, y = a.y - b.y;\n    return x * x +\
    \ y * y;\n}\n\nenum class SegmentRelation { disjoint, touch, proper_cross, overlap\
    \ };\nconstexpr SegmentRelation segment_relation(IntPoint a, IntPoint b, IntPoint\
    \ c, IntPoint d) {\n    using R = SegmentRelation;\n    int x = orientation(a,\
    \ b, c), y = orientation(a, b, d);\n    int u = orientation(c, d, a), v = orientation(c,\
    \ d, b);\n    if (!(x || y || u || v)) {\n        auto lo = std::max(std::min(a,\
    \ b), std::min(c, d));\n        auto hi = std::min(std::max(a, b), std::max(c,\
    \ d));\n        return hi < lo ? R::disjoint : hi == lo ? R::touch : R::overlap;\n\
    \    }\n    if (x * y < 0 && u * v < 0) return R::proper_cross;\n    if (on_segment(a,\
    \ b, c) || on_segment(a, b, d) ||\n        on_segment(c, d, a) || on_segment(c,\
    \ d, b)) return R::touch;\n    return R::disjoint;\n}\n\n} // namespace eez::daily\n\
    #line 4 \"daily/geometry/GridNeighborhood.hpp\"\n#include <cstddef>\n#line 6 \"\
    daily/geometry/GridNeighborhood.hpp\"\n#include <stdexcept>\n#include <unordered_map>\n\
    #include <vector>\n\nnamespace eez::daily {\n\n// Dynamic radius reporting. Query\
    \ radius must be at most the fixed cell width.\nclass GridNeighborhood {\npublic:\n\
    \    using Id = std::uint64_t;\nprivate:\n    struct Hash {\n        std::size_t\
    \ operator()(IntPoint p) const noexcept {\n            auto x = (std::uint64_t(std::uint32_t(p.x))\
    \ << 32) | std::uint32_t(p.y);\n            x = (x ^ (x >> 30)) * 0xbf58476d1ce4e5b9ULL;\n\
    \            x = (x ^ (x >> 27)) * 0x94d049bb133111ebULL;\n            return\
    \ static_cast<std::size_t>(x ^ (x >> 31));\n        }\n    };\n    struct Entry\
    \ { Id id; IntPoint p; };\n    struct Location { IntPoint bucket; std::size_t\
    \ slot; };\n    std::int64_t w_;\n    std::unordered_map<IntPoint,std::vector<Entry>,Hash>\
    \ cells_;\n    std::unordered_map<Id,Location> where_;\n\n    IntPoint cell(IntPoint\
    \ p) const {\n        auto div = [&](std::int64_t x) { return x/w_ - (x%w_ < 0);\
    \ };\n        return {div(p.x),div(p.y)};\n    }\n    static void check(IntPoint\
    \ p) {\n        if (p.x < -1000000000LL || p.x > 1000000000LL ||\n           \
    \ p.y < -1000000000LL || p.y > 1000000000LL)\n            throw std::out_of_range(\"\
    grid point outside coordinate range\");\n    }\npublic:\n    explicit GridNeighborhood(std::int64_t\
    \ width) : w_(width) {\n        if (width <= 0 || width > 2000000000LL) throw\
    \ std::invalid_argument(\"invalid grid cell width\");\n    }\n    std::size_t\
    \ size() const { return where_.size(); }\n    bool insert(Id id, IntPoint p) {\n\
    \        check(p);\n        if (where_.contains(id)) return false;\n        auto\
    \ c = cell(p);\n        auto it = cells_.try_emplace(c).first;\n        auto&\
    \ bucket = it->second;\n        try {\n            bucket.push_back({id,p});\n\
    \            try { where_.emplace(id,Location{c,bucket.size()-1}); }\n       \
    \     catch (...) { bucket.pop_back(); throw; }\n        } catch (...) {\n   \
    \         if (bucket.empty()) cells_.erase(it);\n            throw;\n        }\n\
    \        return true;\n    }\n    bool erase(Id id) {\n        auto pos = where_.find(id);\n\
    \        if (pos == where_.end()) return false;\n        const auto [c,i] = pos->second;\n\
    \        auto b = cells_.find(c);\n        auto& bucket = b->second;\n       \
    \ if (i+1 < bucket.size()) {\n            bucket[i] = bucket.back();\n       \
    \     where_.find(bucket[i].id)->second.slot = i;\n        }\n        bucket.pop_back();\n\
    \        if (bucket.empty()) cells_.erase(b);\n        where_.erase(pos);\n  \
    \      return true;\n    }\n    std::vector<Id> within_radius(IntPoint p, std::int64_t\
    \ radius) const {\n        check(p);\n        if (radius < 0 || radius > w_) throw\
    \ std::invalid_argument(\"invalid grid query radius\");\n        auto lo = cell({p.x-radius,p.y-radius}),\
    \ hi = cell({p.x+radius,p.y+radius});\n        const auto r2 = radius*radius;\n\
    \        std::vector<Id> out;\n        for (auto x=lo.x; x<=hi.x; ++x) for (auto\
    \ y=lo.y; y<=hi.y; ++y) {\n            auto it = cells_.find({x,y});\n       \
    \     if (it == cells_.end()) continue;\n            for (const auto& [id,q]:it->second)\n\
    \                if (squared_distance(p,q)<=r2) out.push_back(id);\n        }\n\
    \        return out;\n    }\n};\n\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/geometry/GridNeighborhood.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/geometry/GridNeighborhood.hpp.html\n\
    #include \"IntegerGeometry.hpp\"\n#include <cstddef>\n#include <cstdint>\n#include\
    \ <stdexcept>\n#include <unordered_map>\n#include <vector>\n\nnamespace eez::daily\
    \ {\n\n// Dynamic radius reporting. Query radius must be at most the fixed cell\
    \ width.\nclass GridNeighborhood {\npublic:\n    using Id = std::uint64_t;\nprivate:\n\
    \    struct Hash {\n        std::size_t operator()(IntPoint p) const noexcept\
    \ {\n            auto x = (std::uint64_t(std::uint32_t(p.x)) << 32) | std::uint32_t(p.y);\n\
    \            x = (x ^ (x >> 30)) * 0xbf58476d1ce4e5b9ULL;\n            x = (x\
    \ ^ (x >> 27)) * 0x94d049bb133111ebULL;\n            return static_cast<std::size_t>(x\
    \ ^ (x >> 31));\n        }\n    };\n    struct Entry { Id id; IntPoint p; };\n\
    \    struct Location { IntPoint bucket; std::size_t slot; };\n    std::int64_t\
    \ w_;\n    std::unordered_map<IntPoint,std::vector<Entry>,Hash> cells_;\n    std::unordered_map<Id,Location>\
    \ where_;\n\n    IntPoint cell(IntPoint p) const {\n        auto div = [&](std::int64_t\
    \ x) { return x/w_ - (x%w_ < 0); };\n        return {div(p.x),div(p.y)};\n   \
    \ }\n    static void check(IntPoint p) {\n        if (p.x < -1000000000LL || p.x\
    \ > 1000000000LL ||\n            p.y < -1000000000LL || p.y > 1000000000LL)\n\
    \            throw std::out_of_range(\"grid point outside coordinate range\");\n\
    \    }\npublic:\n    explicit GridNeighborhood(std::int64_t width) : w_(width)\
    \ {\n        if (width <= 0 || width > 2000000000LL) throw std::invalid_argument(\"\
    invalid grid cell width\");\n    }\n    std::size_t size() const { return where_.size();\
    \ }\n    bool insert(Id id, IntPoint p) {\n        check(p);\n        if (where_.contains(id))\
    \ return false;\n        auto c = cell(p);\n        auto it = cells_.try_emplace(c).first;\n\
    \        auto& bucket = it->second;\n        try {\n            bucket.push_back({id,p});\n\
    \            try { where_.emplace(id,Location{c,bucket.size()-1}); }\n       \
    \     catch (...) { bucket.pop_back(); throw; }\n        } catch (...) {\n   \
    \         if (bucket.empty()) cells_.erase(it);\n            throw;\n        }\n\
    \        return true;\n    }\n    bool erase(Id id) {\n        auto pos = where_.find(id);\n\
    \        if (pos == where_.end()) return false;\n        const auto [c,i] = pos->second;\n\
    \        auto b = cells_.find(c);\n        auto& bucket = b->second;\n       \
    \ if (i+1 < bucket.size()) {\n            bucket[i] = bucket.back();\n       \
    \     where_.find(bucket[i].id)->second.slot = i;\n        }\n        bucket.pop_back();\n\
    \        if (bucket.empty()) cells_.erase(b);\n        where_.erase(pos);\n  \
    \      return true;\n    }\n    std::vector<Id> within_radius(IntPoint p, std::int64_t\
    \ radius) const {\n        check(p);\n        if (radius < 0 || radius > w_) throw\
    \ std::invalid_argument(\"invalid grid query radius\");\n        auto lo = cell({p.x-radius,p.y-radius}),\
    \ hi = cell({p.x+radius,p.y+radius});\n        const auto r2 = radius*radius;\n\
    \        std::vector<Id> out;\n        for (auto x=lo.x; x<=hi.x; ++x) for (auto\
    \ y=lo.y; y<=hi.y; ++y) {\n            auto it = cells_.find({x,y});\n       \
    \     if (it == cells_.end()) continue;\n            for (const auto& [id,q]:it->second)\n\
    \                if (squared_distance(p,q)<=r2) out.push_back(id);\n        }\n\
    \        return out;\n    }\n};\n\n} // namespace eez::daily\n"
  dependsOn:
  - daily/geometry/IntegerGeometry.hpp
  isVerificationFile: false
  path: daily/geometry/GridNeighborhood.hpp
  requiredBy:
  - tests/daily_geometry_metrics.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/geometry/GridNeighborhood.hpp
layout: document
title: "\u52D5\u7684\u70B9\u96C6\u5408\u306E\u8FD1\u508D\u5217\u6319"
---

## 問題

ID 付きの整数点の追加・削除と、中心 $p$ と半径 $r$ が与えられる。中心からのユークリッド距離が $r$ 以下の登録点の ID をすべて求める。

## API

- `GridNeighborhood(width)`：幅 $W\in[1,2\times10^9]$ の正方セルへ分割する。
- `insert(id,p)`：整数点 $p$ を符号なし64ビットの ID で登録する。既存IDなら `false` で変更なし。同じ座標を異なるIDで登録できる。
- `erase(id)`：削除。存在しなければ `false`。 `size()` は登録点数。
- `within_radius(p,r)`：ユークリッド距離が $r$ 以下のIDを順不同で返す。 $0\le r\le W$。座標と距離を整数で比較する。

登録点と問い合わせ中心の各座標は $[-10^9,10^9]$。範囲外は `std::out_of_range`（重複IDの登録でも座標を先に検査する）。
幅・半径が範囲外なら `std::invalid_argument`。

## 計算量

ハッシュ表の平均計算量で、登録は償却 $O(1)$、削除は $O(1)$。
照会は外接正方形にかかる最大9セルを見て平均 $O(K)$（候補がなければ定数時間）。$K$ は答えの件数ではなく、セル内で距離を検査した候補点数である。
同じセルに点が集中すると、答えが空でも $K=N$ になり得る。

格納する要素数は現在の登録点数に比例するが、非空セルの配列とハッシュ表には削除後も確保済み容量が残り得る。
