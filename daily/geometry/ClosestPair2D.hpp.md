---
data:
  _extendedDependsOn: []
  _extendedRequiredBy: []
  _extendedVerifiedWith:
  - icon: ':heavy_check_mark:'
    path: verify/verify-yosupo-geometry/yosupo-closest-pair.test.cpp
    title: verify/verify-yosupo-geometry/yosupo-closest-pair.test.cpp
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':heavy_check_mark:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/geometry/ClosestPair2D.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/geometry/ClosestPair2D.hpp
  bundledCode: "#line 2 \"daily/geometry/ClosestPair2D.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/geometry/ClosestPair2D.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <optional>\n\
    #include <span>\n#include <stdexcept>\n#include <utility>\n#include <vector>\n\
    \nnamespace eez::daily {\n\nstruct ClosestPoint2D { std::int64_t x, y; };\nstruct\
    \ ClosestPair2D {\n    std::size_t first, second;\n    __uint128_t squared_low;\n\
    \    bool squared_carry;\n};\n\nnamespace closest_pair_detail {\nusing I = __int128_t;\n\
    using U = __uint128_t;\nusing Size = std::size_t;\nstruct Point { I x, y; Size\
    \ id; };\nusing Wide = std::pair<unsigned, U>; // Ordered as (high limb, low limb).\n\
    \ninline U absolute(I x) { return x < 0 ? U(-x) : U(x); }\n\ninline Wide square(U\
    \ x) {\n    const auto l = static_cast<std::uint64_t>(x);\n    const U base =\
    \ U(l) * l;\n    if (!(x >> 64)) return {0, base};\n    // Tile differences are\
    \ < 2^65: x = 2^64 + l.\n    const U cross = U(2) * l, low = base + (cross <<\
    \ 64);\n    return {1U + static_cast<unsigned>(cross >> 64) + (low < base), low};\n\
    }\n\ninline Wide squared_distance(U dx, U dy) {\n    const auto [a, x] = square(dx);\n\
    \    const auto [b, y] = square(dy);\n    const U low = x + y;\n    return {a\
    \ + b + (low < x), low};\n}\n\ninline I normalize(std::int64_t x, std::uint64_t\
    \ period) {\n    if (!period) return x;\n    const I r = I(x) % I(period);\n \
    \   return r < 0 ? r + period : r;\n}\n} // namespace closest_pair_detail\n\n\
    inline std::optional<ClosestPair2D> closest_pair_2d(\n    std::span<const ClosestPoint2D>\
    \ points, std::uint64_t period_x = 0, std::uint64_t period_y = 0) {\n    using\
    \ namespace closest_pair_detail;\n    const Size n = points.size();\n    if (n\
    \ < 2) return std::nullopt;\n    const auto xy = [](const Point& a, const Point&\
    \ b) {\n        if (a.x != b.x) return a.x < b.x;\n        if (a.y != b.y) return\
    \ a.y < b.y;\n        return a.id < b.id;\n    };\n    const auto yx = [](const\
    \ Point& a, const Point& b) {\n        if (a.y != b.y) return a.y < b.y;\n   \
    \     if (a.x != b.x) return a.x < b.x;\n        return a.id < b.id;\n    };\n\
    \    std::vector<Point> p;\n    const Size tiles = (period_x ? 2 : 1) * (period_y\
    \ ? 2 : 1);\n    if (n > p.max_size() / tiles) throw std::length_error(\"too many\
    \ closest-pair tiles\");\n    p.reserve(tiles * n);\n    for (Size i = 0; i <\
    \ n; ++i)\n        p.push_back({normalize(points[i].x, period_x), normalize(points[i].y,\
    \ period_y), i});\n    std::sort(p.begin(), p.end(), xy);\n    std::optional<std::pair<Size,\
    \ Size>> duplicate;\n    for (Size i = 1; i < n; ++i)\n        if (p[i-1].x ==\
    \ p[i].x && p[i-1].y == p[i].y) {\n            const auto pair = std::pair{p[i-1].id,\
    \ p[i].id};\n            if (!duplicate || pair < *duplicate) duplicate = pair;\n\
    \        }\n    if (duplicate) return ClosestPair2D{duplicate->first, duplicate->second,\
    \ 0, false};\n\n    const auto wrapped = [](I a, I b, std::uint64_t period) {\n\
    \        const U x = absolute(a - b);\n        return period ? std::min(x, U(period)\
    \ - x) : x;\n    };\n    Wide best = squared_distance(wrapped(p[0].x, p[1].x,\
    \ period_x),\n                                 wrapped(p[0].y, p[1].y, period_y));\n\
    \    std::pair<Size, Size> pair = std::minmax(p[0].id, p[1].id);\n    if (tiles\
    \ != 1) {\n        for (Size i = 0; i < n; ++i) {\n            const Point a =\
    \ p[i];\n            if (period_x) p.push_back({a.x + period_x, a.y, a.id});\n\
    \            if (period_y) p.push_back({a.x, a.y + period_y, a.id});\n       \
    \     if (period_x && period_y) p.push_back({a.x + period_x, a.y + period_y, a.id});\n\
    \        }\n        std::sort(p.begin(), p.end(), xy);\n    }\n    const auto\
    \ visit = [&](const Point& a, const Point& b) {\n        if (a.id == b.id) return;\n\
    \        const auto d = squared_distance(absolute(a.x - b.x), absolute(a.y - b.y));\n\
    \        const std::pair<Size, Size> ids = std::minmax(a.id, b.id);\n        if\
    \ (d < best || (d == best && ids < pair)) { best = d; pair = ids; }\n    };\n\
    \    std::vector<Point> buffer(p.size());\n    std::vector<Size> strip;\n    const\
    \ auto solve = [&](const auto& self, Size l, Size r) -> void {\n        if (r\
    \ - l <= 8) {\n            for (Size i = l; i < r; ++i)\n                for (Size\
    \ j = l; j < i; ++j) visit(p[i], p[j]);\n            std::sort(p.begin() + l,\
    \ p.begin() + r, yx);\n            return;\n        }\n        const Size m =\
    \ l + (r - l) / 2;\n        const I middle = p[m].x;\n        self(self, l, m);\n\
    \        self(self, m, r);\n        std::merge(p.begin() + l, p.begin() + m, p.begin()\
    \ + m, p.begin() + r, buffer.begin() + l, yx);\n        std::copy(buffer.begin()\
    \ + l, buffer.begin() + r, p.begin() + l);\n        strip.clear();\n        for\
    \ (Size i = l; i < r; ++i) {\n            if (square(absolute(p[i].x - middle))\
    \ > best) continue;\n            for (Size j = strip.size(); j-- > 0;) {\n   \
    \             const auto& q = p[strip[j]];\n                if (square(absolute(p[i].y\
    \ - q.y)) > best) break;\n                visit(p[i], q);\n            }\n   \
    \         strip.push_back(i);\n        }\n    };\n    solve(solve, 0, p.size());\n\
    \    return ClosestPair2D{pair.first, pair.second, best.second, best.first !=\
    \ 0};\n}\n\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/geometry/ClosestPair2D.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/geometry/ClosestPair2D.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <optional>\n\
    #include <span>\n#include <stdexcept>\n#include <utility>\n#include <vector>\n\
    \nnamespace eez::daily {\n\nstruct ClosestPoint2D { std::int64_t x, y; };\nstruct\
    \ ClosestPair2D {\n    std::size_t first, second;\n    __uint128_t squared_low;\n\
    \    bool squared_carry;\n};\n\nnamespace closest_pair_detail {\nusing I = __int128_t;\n\
    using U = __uint128_t;\nusing Size = std::size_t;\nstruct Point { I x, y; Size\
    \ id; };\nusing Wide = std::pair<unsigned, U>; // Ordered as (high limb, low limb).\n\
    \ninline U absolute(I x) { return x < 0 ? U(-x) : U(x); }\n\ninline Wide square(U\
    \ x) {\n    const auto l = static_cast<std::uint64_t>(x);\n    const U base =\
    \ U(l) * l;\n    if (!(x >> 64)) return {0, base};\n    // Tile differences are\
    \ < 2^65: x = 2^64 + l.\n    const U cross = U(2) * l, low = base + (cross <<\
    \ 64);\n    return {1U + static_cast<unsigned>(cross >> 64) + (low < base), low};\n\
    }\n\ninline Wide squared_distance(U dx, U dy) {\n    const auto [a, x] = square(dx);\n\
    \    const auto [b, y] = square(dy);\n    const U low = x + y;\n    return {a\
    \ + b + (low < x), low};\n}\n\ninline I normalize(std::int64_t x, std::uint64_t\
    \ period) {\n    if (!period) return x;\n    const I r = I(x) % I(period);\n \
    \   return r < 0 ? r + period : r;\n}\n} // namespace closest_pair_detail\n\n\
    inline std::optional<ClosestPair2D> closest_pair_2d(\n    std::span<const ClosestPoint2D>\
    \ points, std::uint64_t period_x = 0, std::uint64_t period_y = 0) {\n    using\
    \ namespace closest_pair_detail;\n    const Size n = points.size();\n    if (n\
    \ < 2) return std::nullopt;\n    const auto xy = [](const Point& a, const Point&\
    \ b) {\n        if (a.x != b.x) return a.x < b.x;\n        if (a.y != b.y) return\
    \ a.y < b.y;\n        return a.id < b.id;\n    };\n    const auto yx = [](const\
    \ Point& a, const Point& b) {\n        if (a.y != b.y) return a.y < b.y;\n   \
    \     if (a.x != b.x) return a.x < b.x;\n        return a.id < b.id;\n    };\n\
    \    std::vector<Point> p;\n    const Size tiles = (period_x ? 2 : 1) * (period_y\
    \ ? 2 : 1);\n    if (n > p.max_size() / tiles) throw std::length_error(\"too many\
    \ closest-pair tiles\");\n    p.reserve(tiles * n);\n    for (Size i = 0; i <\
    \ n; ++i)\n        p.push_back({normalize(points[i].x, period_x), normalize(points[i].y,\
    \ period_y), i});\n    std::sort(p.begin(), p.end(), xy);\n    std::optional<std::pair<Size,\
    \ Size>> duplicate;\n    for (Size i = 1; i < n; ++i)\n        if (p[i-1].x ==\
    \ p[i].x && p[i-1].y == p[i].y) {\n            const auto pair = std::pair{p[i-1].id,\
    \ p[i].id};\n            if (!duplicate || pair < *duplicate) duplicate = pair;\n\
    \        }\n    if (duplicate) return ClosestPair2D{duplicate->first, duplicate->second,\
    \ 0, false};\n\n    const auto wrapped = [](I a, I b, std::uint64_t period) {\n\
    \        const U x = absolute(a - b);\n        return period ? std::min(x, U(period)\
    \ - x) : x;\n    };\n    Wide best = squared_distance(wrapped(p[0].x, p[1].x,\
    \ period_x),\n                                 wrapped(p[0].y, p[1].y, period_y));\n\
    \    std::pair<Size, Size> pair = std::minmax(p[0].id, p[1].id);\n    if (tiles\
    \ != 1) {\n        for (Size i = 0; i < n; ++i) {\n            const Point a =\
    \ p[i];\n            if (period_x) p.push_back({a.x + period_x, a.y, a.id});\n\
    \            if (period_y) p.push_back({a.x, a.y + period_y, a.id});\n       \
    \     if (period_x && period_y) p.push_back({a.x + period_x, a.y + period_y, a.id});\n\
    \        }\n        std::sort(p.begin(), p.end(), xy);\n    }\n    const auto\
    \ visit = [&](const Point& a, const Point& b) {\n        if (a.id == b.id) return;\n\
    \        const auto d = squared_distance(absolute(a.x - b.x), absolute(a.y - b.y));\n\
    \        const std::pair<Size, Size> ids = std::minmax(a.id, b.id);\n        if\
    \ (d < best || (d == best && ids < pair)) { best = d; pair = ids; }\n    };\n\
    \    std::vector<Point> buffer(p.size());\n    std::vector<Size> strip;\n    const\
    \ auto solve = [&](const auto& self, Size l, Size r) -> void {\n        if (r\
    \ - l <= 8) {\n            for (Size i = l; i < r; ++i)\n                for (Size\
    \ j = l; j < i; ++j) visit(p[i], p[j]);\n            std::sort(p.begin() + l,\
    \ p.begin() + r, yx);\n            return;\n        }\n        const Size m =\
    \ l + (r - l) / 2;\n        const I middle = p[m].x;\n        self(self, l, m);\n\
    \        self(self, m, r);\n        std::merge(p.begin() + l, p.begin() + m, p.begin()\
    \ + m, p.begin() + r, buffer.begin() + l, yx);\n        std::copy(buffer.begin()\
    \ + l, buffer.begin() + r, p.begin() + l);\n        strip.clear();\n        for\
    \ (Size i = l; i < r; ++i) {\n            if (square(absolute(p[i].x - middle))\
    \ > best) continue;\n            for (Size j = strip.size(); j-- > 0;) {\n   \
    \             const auto& q = p[strip[j]];\n                if (square(absolute(p[i].y\
    \ - q.y)) > best) break;\n                visit(p[i], q);\n            }\n   \
    \         strip.push_back(i);\n        }\n    };\n    solve(solve, 0, p.size());\n\
    \    return ClosestPair2D{pair.first, pair.second, best.second, best.first !=\
    \ 0};\n}\n\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/geometry/ClosestPair2D.hpp
  requiredBy: []
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_ALL_AC
  verifiedWith:
  - verify/verify-yosupo-geometry/yosupo-closest-pair.test.cpp
documentation_of: daily/geometry/ClosestPair2D.hpp
layout: document
title: "\u5E73\u9762\u30FB\u5186\u7B52\u30FB\u30C8\u30FC\u30E9\u30B9\u306E\u6700\u8FD1\
  \u70B9\u5BFE"
---

整数座標の点列と各軸の周期に対して、周期を考慮したユークリッド距離が最小となる相異なる入力点の組と、平方距離を求める。

## API

`eez::daily::closest_pair_2d(points, period_x=0, period_y=0)` は
`std::span<const ClosestPoint2D>` と、各軸の `uint64_t` の周期を受け取ります。
点の座標は `int64_t` の全範囲を使えます。

- 周期0の軸では座標差の絶対値を使う。周期 $P>0$ の軸では正規化した座標差の絶対値を $d$ とし、軸方向の距離を $\min(d,P-d)$ とする。周期1ではこの距離が常に0。2軸の距離を二乗して足した値を比較する。
- 2点未満は `std::nullopt`。同一座標や周期の剰余が2軸とも一致する点は、入力添字が異なれば距離0の候補。
- 戻り値の `first, second` は 0-index の入力番号で `first<second` です。同距離ならこの対が辞書順で最小のものを返します。
- 二乗距離は上位ビット $$c=\mathrm{squared\_carry}$$ と下位 $$u=\mathrm{squared\_low}$$ で表す $c\cdot 2^{128}+u$。`squared_carry` は `bool`、`squared_low` は `__uint128_t`。上位ビットが立つ場合、下位値だけを比較すると大小関係が変わる。
- 周期軸ごとの複製を含む入力サイズが配列上限を超えるなら `length_error`。

```cpp
#include "daily/geometry/ClosestPair2D.hpp"
#include <cassert>
#include <vector>

int main() {
    using namespace eez::daily;
    const std::vector<ClosestPoint2D> p{ {0, 0}, {9, 0}, {3, 0} };
    const auto planar = closest_pair_2d(p);
    assert(planar && planar->first == 0 && planar->second == 2 && planar->squared_low == 9);
    const auto periodic = closest_pair_2d(p, 10, 0);
    assert(periodic && periodic->first == 0 && periodic->second == 1);
    assert(!periodic->squared_carry && periodic->squared_low == 1);
}
```

## アルゴリズムと計算量

点数 $N\ge2$ で $O(N\log N)$ 時間・$O(N)$ 領域。周期軸の座標を正規化し、まず距離0の候補を調べます。
周期がある軸では正規化した点と周期分だけずらした点を用意すると、各軸の最短差がタイル間に現れます。
点の複製は1点あたり最大4個で、同じ入力点同士は対にしません。
その後は x 座標で分割し、左右を y 座標順に併合しながら境界近くの点を比較します。
片側内で既知の最小距離より近い点は同じ入力番号に限られるため、複製があっても調べる近傍数は定数です。

浮動小数点は使いません。タイル間では座標差が65ビットになる場合もあるため、
中間の二乗距離は上位・下位の2語で比較します。GCC / Clang の128ビット整数拡張が必要です。

検証：[Closest Pair of Points](https://judge.yosupo.jp/problem/closest_pair)（周期なし）。
周期ありと全幅座標は、別の多倍長整数による全探索で検証します。
