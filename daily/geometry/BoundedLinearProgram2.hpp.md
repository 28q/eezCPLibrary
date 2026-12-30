---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: verify/custom/bounded_linear_program_2.cpp
    title: verify/custom/bounded_linear_program_2.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/geometry/BoundedLinearProgram2.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/geometry/BoundedLinearProgram2.hpp
  bundledCode: "#line 2 \"daily/geometry/BoundedLinearProgram2.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/geometry/BoundedLinearProgram2.hpp.html\n\
    #include <algorithm>\n#include <array>\n#include <cstddef>\n#include <cstdint>\n\
    #include <limits>\n#include <numeric>\n#include <optional>\n#include <random>\n\
    #include <span>\n#include <stdexcept>\n#include <vector>\n\nnamespace eez::daily\
    \ {\n\nstruct LinearInequality2 { std::int64_t a, b, h; }; // a*x+b*y <= h\nstruct\
    \ LinearBox2 { std::int64_t xl, xr, yl, yr; };\nstruct LinearPoint2 { __int128_t\
    \ x, y, denominator; };\nstruct LinearProgram2Result {\n    std::optional<LinearPoint2>\
    \ point;\n    std::vector<std::size_t> certificate;\n};\n\ninline LinearProgram2Result\
    \ bounded_linear_program_2(\n    LinearBox2 box, std::span<const LinearInequality2>\
    \ inequalities,\n    std::int64_t cx, std::int64_t cy, std::uint64_t seed = 0x943099577dfac16aULL)\
    \ {\n    using I = __int128_t;\n    using Size = std::size_t;\n    constexpr Size\
    \ fixed = std::numeric_limits<Size>::max();\n    const auto validate = [](std::int64_t\
    \ value) {\n        constexpr std::int64_t bound = std::int64_t(1) << 30;\n  \
    \      if (value < -bound || value > bound)\n            throw std::out_of_range(\"\
    linear program coefficient exceeds 2^30\");\n    };\n    for (auto x : {box.xl,\
    \ box.xr, box.yl, box.yr, cx, cy}) validate(x);\n    if (box.xl > box.xr || box.yl\
    \ > box.yr) throw std::invalid_argument(\"reversed linear program box\");\n  \
    \  for (const auto& h : inequalities) { validate(h.a); validate(h.b); validate(h.h);\
    \ }\n    const std::array<LinearInequality2, 4> box_constraints{\n        LinearInequality2{1,\
    \ 0, box.xr}, {-1, 0, -box.xl},\n        {0, 1, box.yr}, {0, -1, -box.yl}};\n\
    \    LinearPoint2 best{cx > 0 ? box.xr : box.xl, cy > 0 ? box.yr : box.yl, 1};\n\
    \    LinearProgram2Result result{best, {}};\n    result.certificate.reserve(3);\n\
    \    std::vector<Size> order(inequalities.size());\n    std::iota(order.begin(),\
    \ order.end(), Size(0));\n    std::mt19937_64 rng(seed);\n    std::shuffle(order.begin(),\
    \ order.end(), rng);\n\n    struct Fraction { I num, den; Size id; };\n    const\
    \ auto less = [](Fraction a, Fraction b) { return a.num * b.den < b.num * a.den;\
    \ };\n    for (Size i = 0; i < order.size(); ++i) {\n        const Size id = order[i];\n\
    \        const auto [a, b, h] = inequalities[id];\n        if (a * best.x + b\
    \ * best.y <= h * best.denominator) continue;\n        result.certificate.clear();\n\
    \        result.certificate.push_back(id);\n        if (a == 0 && b == 0) { result.point.reset();\
    \ return result; }\n\n        // On this line, t is x for a nonvertical line,\
    \ y otherwise.\n        I x = b ? 0 : h, y = b ? h : 0, dx = b, dy = b ? -I(a)\
    \ : I(a), den = b ? b : a;\n        if (den < 0) { x = -x; y = -y; dx = -dx; dy\
    \ = -dy; den = -den; }\n        std::optional<Fraction> lower, upper;\n      \
    \  const auto apply = [&](LinearInequality2 c, Size source) {\n            const\
    \ I coeff = c.a * dx + c.b * dy;\n            const I bound = c.h * den - c.a\
    \ * x - c.b * y;\n            if (!coeff) {\n                if (bound >= 0) return\
    \ true;\n                if (source != fixed) result.certificate.push_back(source);\n\
    \                return false;\n            }\n            if (coeff < 0) {\n\
    \                const Fraction f{-bound, -coeff, source};\n                if\
    \ (!lower || less(*lower, f)) lower = f;\n            } else {\n             \
    \   const Fraction f{bound, coeff, source};\n                if (!upper || less(f,\
    \ *upper)) upper = f;\n            }\n            return true;\n        };\n \
    \       for (const auto& c : box_constraints)\n            if (!apply(c, fixed))\
    \ { result.point.reset(); return result; }\n        for (Size j = 0; j < i; ++j)\n\
    \            if (!apply(inequalities[order[j]], order[j])) { result.point.reset();\
    \ return result; }\n        // The box contributes finite bounds in both directions.\n\
    \        if (less(*upper, *lower)) {\n            if (lower->id != fixed) result.certificate.push_back(lower->id);\n\
    \            if (upper->id != fixed) result.certificate.push_back(upper->id);\n\
    \            result.point.reset();\n            return result;\n        }\n  \
    \      // At zero slope the lower parameter is also lexicographically smaller.\n\
    \        const auto t = cx * dx + cy * dy > 0 ? *upper : *lower;\n        best\
    \ = {x * t.den + dx * t.num, y * t.den + dy * t.num, den * t.den};\n        if\
    \ (t.id != fixed) result.certificate.push_back(t.id);\n        result.point =\
    \ best;\n    }\n    return result;\n}\n\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/geometry/BoundedLinearProgram2.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/geometry/BoundedLinearProgram2.hpp.html\n\
    #include <algorithm>\n#include <array>\n#include <cstddef>\n#include <cstdint>\n\
    #include <limits>\n#include <numeric>\n#include <optional>\n#include <random>\n\
    #include <span>\n#include <stdexcept>\n#include <vector>\n\nnamespace eez::daily\
    \ {\n\nstruct LinearInequality2 { std::int64_t a, b, h; }; // a*x+b*y <= h\nstruct\
    \ LinearBox2 { std::int64_t xl, xr, yl, yr; };\nstruct LinearPoint2 { __int128_t\
    \ x, y, denominator; };\nstruct LinearProgram2Result {\n    std::optional<LinearPoint2>\
    \ point;\n    std::vector<std::size_t> certificate;\n};\n\ninline LinearProgram2Result\
    \ bounded_linear_program_2(\n    LinearBox2 box, std::span<const LinearInequality2>\
    \ inequalities,\n    std::int64_t cx, std::int64_t cy, std::uint64_t seed = 0x943099577dfac16aULL)\
    \ {\n    using I = __int128_t;\n    using Size = std::size_t;\n    constexpr Size\
    \ fixed = std::numeric_limits<Size>::max();\n    const auto validate = [](std::int64_t\
    \ value) {\n        constexpr std::int64_t bound = std::int64_t(1) << 30;\n  \
    \      if (value < -bound || value > bound)\n            throw std::out_of_range(\"\
    linear program coefficient exceeds 2^30\");\n    };\n    for (auto x : {box.xl,\
    \ box.xr, box.yl, box.yr, cx, cy}) validate(x);\n    if (box.xl > box.xr || box.yl\
    \ > box.yr) throw std::invalid_argument(\"reversed linear program box\");\n  \
    \  for (const auto& h : inequalities) { validate(h.a); validate(h.b); validate(h.h);\
    \ }\n    const std::array<LinearInequality2, 4> box_constraints{\n        LinearInequality2{1,\
    \ 0, box.xr}, {-1, 0, -box.xl},\n        {0, 1, box.yr}, {0, -1, -box.yl}};\n\
    \    LinearPoint2 best{cx > 0 ? box.xr : box.xl, cy > 0 ? box.yr : box.yl, 1};\n\
    \    LinearProgram2Result result{best, {}};\n    result.certificate.reserve(3);\n\
    \    std::vector<Size> order(inequalities.size());\n    std::iota(order.begin(),\
    \ order.end(), Size(0));\n    std::mt19937_64 rng(seed);\n    std::shuffle(order.begin(),\
    \ order.end(), rng);\n\n    struct Fraction { I num, den; Size id; };\n    const\
    \ auto less = [](Fraction a, Fraction b) { return a.num * b.den < b.num * a.den;\
    \ };\n    for (Size i = 0; i < order.size(); ++i) {\n        const Size id = order[i];\n\
    \        const auto [a, b, h] = inequalities[id];\n        if (a * best.x + b\
    \ * best.y <= h * best.denominator) continue;\n        result.certificate.clear();\n\
    \        result.certificate.push_back(id);\n        if (a == 0 && b == 0) { result.point.reset();\
    \ return result; }\n\n        // On this line, t is x for a nonvertical line,\
    \ y otherwise.\n        I x = b ? 0 : h, y = b ? h : 0, dx = b, dy = b ? -I(a)\
    \ : I(a), den = b ? b : a;\n        if (den < 0) { x = -x; y = -y; dx = -dx; dy\
    \ = -dy; den = -den; }\n        std::optional<Fraction> lower, upper;\n      \
    \  const auto apply = [&](LinearInequality2 c, Size source) {\n            const\
    \ I coeff = c.a * dx + c.b * dy;\n            const I bound = c.h * den - c.a\
    \ * x - c.b * y;\n            if (!coeff) {\n                if (bound >= 0) return\
    \ true;\n                if (source != fixed) result.certificate.push_back(source);\n\
    \                return false;\n            }\n            if (coeff < 0) {\n\
    \                const Fraction f{-bound, -coeff, source};\n                if\
    \ (!lower || less(*lower, f)) lower = f;\n            } else {\n             \
    \   const Fraction f{bound, coeff, source};\n                if (!upper || less(f,\
    \ *upper)) upper = f;\n            }\n            return true;\n        };\n \
    \       for (const auto& c : box_constraints)\n            if (!apply(c, fixed))\
    \ { result.point.reset(); return result; }\n        for (Size j = 0; j < i; ++j)\n\
    \            if (!apply(inequalities[order[j]], order[j])) { result.point.reset();\
    \ return result; }\n        // The box contributes finite bounds in both directions.\n\
    \        if (less(*upper, *lower)) {\n            if (lower->id != fixed) result.certificate.push_back(lower->id);\n\
    \            if (upper->id != fixed) result.certificate.push_back(upper->id);\n\
    \            result.point.reset();\n            return result;\n        }\n  \
    \      // At zero slope the lower parameter is also lexicographically smaller.\n\
    \        const auto t = cx * dx + cy * dy > 0 ? *upper : *lower;\n        best\
    \ = {x * t.den + dx * t.num, y * t.den + dy * t.num, den * t.den};\n        if\
    \ (t.id != fixed) result.certificate.push_back(t.id);\n        result.point =\
    \ best;\n    }\n    return result;\n}\n\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/geometry/BoundedLinearProgram2.hpp
  requiredBy:
  - verify/custom/bounded_linear_program_2.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/geometry/BoundedLinearProgram2.hpp
layout: document
title: "\u5909\u6570\u306E\u4E0A\u4E0B\u9650\u5236\u7D04\u30FB\u534A\u5E73\u9762\u5236\
  \u7D04\u4ED8\u304D 2 \u5909\u6570\u7DDA\u5F62\u8A08\u753B"
---

整数係数の半平面と軸平行な箱で定まる連続領域で、線形目的関数を最大化します。
変数は整数に限定しません。有理数の厳密解と、それを証明する少数の制約を返します。

## API

`eez::daily::bounded_linear_program_2(box, inequalities, cx, cy, seed)` を呼び出します。

- `LinearBox2{xl, xr, yl, yr}` は両端を含む閉じた箱です。幅・高さが0の箱も扱います。
- `LinearInequality2{a,b,h}` は `a*x+b*y <= h` を表します。法線がゼロでも構いません。
- 目的関数は `cx*x+cy*y` です。同じ最大値なら、x が小さい点、その後 y が小さい点を選びます。
  `seed` は省略でき、答えではなく処理順を変えます。
- 結果の `point` は、実行可能なら座標を `{x,y,denominator}` で返します。
  実際の座標は両分子を共通の正の分母で割った値で、約分はしません。
  実行不能なら `std::nullopt` です。
- `certificate` は入力半平面の添字列です。実行可能なら高々2個、実行不能なら高々3個で、
  箱と列に含まれる制約だけから同じ最適点または実行不能性が得られます。

全ての係数・右辺・箱の境界・目的係数の絶対値は 2の30乗以下です。
範囲外は `std::out_of_range`、箱の上下限逆転は `std::invalid_argument` です。
演算は GCC / Clang の符号付き128ビット整数拡張を使います。

```cpp
#include "daily/geometry/BoundedLinearProgram2.hpp"
#include <cassert>
#include <vector>

int main() {
    using namespace eez::daily;
    const std::vector<LinearInequality2> h{ {2, 2, 3} };
    const auto r = bounded_linear_program_2({0, 2, 0, 2}, h, 1, 1);
    assert(r.point && r.point->x == 0);
    assert(2 * r.point->y == 3 * r.point->denominator); // (0, 3/2)
    assert(r.certificate.size() == 1 && r.certificate[0] == 0);
}
```

## アルゴリズムと計算量

制約をランダム順で追加します。現在の解が新しい制約に違反したときだけ、
新しい境界直線上で、前までの制約からパラメータの上下限を求め直します。
直線の傾きと目的係数から、どちらの端点が最適かが分かります。
境界と選んだ端点を定める制約は最適性を、下限・上限の食い違いを作る制約は実行不能性を証明します。

制約数 n に対して、均一なランダム順で期待 O(n) 時間、最悪 O(n²) 時間、O(n) メモリです。
検証には独立した全交点列挙を使い、返した証明の制約だけでも同じ答えになることを確認します。

参考：[Seidel, Small-dimensional linear programming and convex hulls made easy](https://doi.org/10.1007/BF02574699)。
