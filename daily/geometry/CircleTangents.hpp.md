---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/geometry/PlanarProjection.hpp
    title: "\u76F4\u7DDA\u30FB\u7DDA\u5206\u3078\u306E\u5C04\u5F71\u3068\u8DDD\u96E2"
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
    - https://28q.github.io/eezCPLibrary/daily/geometry/CircleTangents.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/geometry/CircleTangents.hpp
  bundledCode: "#line 2 \"daily/geometry/CircleTangents.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/geometry/CircleTangents.hpp.html\n\
    #line 2 \"daily/geometry/PlanarProjection.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/geometry/PlanarProjection.hpp.html\n\
    #include <algorithm>\n#include <complex>\n#include <stdexcept>\n\nnamespace eez::daily::planar\
    \ {\n\nusing Point = std::complex<long double>;\ninline long double dot(Point\
    \ a, Point b) {\n    return a.real() * b.real() + a.imag() * b.imag();\n}\ninline\
    \ long double cross(Point a, Point b) {\n    return a.real() * b.imag() - a.imag()\
    \ * b.real();\n}\ninline Point unit_vector(Point a) {\n    auto len = std::abs(a);\n\
    \    if (len == 0) throw std::invalid_argument(\"zero planar direction\");\n \
    \   return a / len;\n}\ninline Point project_line(Point p, Point a, Point b) {\n\
    \    const auto u = unit_vector(b - a);\n    return a + dot(p - a, u) * u;\n}\n\
    inline Point project_segment(Point p, Point a, Point b) {\n    const auto d =\
    \ b - a;\n    const auto len = std::abs(d);\n    if (len == 0) return a;\n   \
    \ const auto u = d / len;\n    const auto t = dot(p - a, u);\n    return t <=\
    \ 0 ? a : t >= len ? b : a + t * u;\n}\ninline Point reflect_line(Point p, Point\
    \ a, Point b) {\n    auto foot = project_line(p, a, b);\n    return foot + (foot\
    \ - p);\n}\ninline long double distance_line(Point p, Point a, Point b) {\n  \
    \  return std::abs(cross(unit_vector(b - a), p - a));\n}\ninline long double distance_segment(Point\
    \ p, Point a, Point b) {\n    return std::abs(p - project_segment(p, a, b));\n\
    }\n\n} // namespace eez::daily::planar\n#line 5 \"daily/geometry/CircleTangents.hpp\"\
    \n#include <cmath>\n#include <limits>\n#line 8 \"daily/geometry/CircleTangents.hpp\"\
    \n#include <utility>\n#include <vector>\n\nnamespace eez::daily::planar {\n\n\
    inline constexpr long double tangent_eps = 64 * std::numeric_limits<long double>::epsilon();\n\
    \nstruct CircleTangent {\n    Point first, second, normal;\n    bool external;\n\
    };\nstruct CommonTangents {\n    bool infinite;\n    std::vector<CircleTangent>\
    \ lines;\n};\n\nnamespace tangent_detail {\ninline void validate(long double r,\
    \ long double eps) {\n    if (!std::isfinite(r) || r <= 0 || !std::isfinite(eps)\
    \ || eps < 0 || eps >= 1)\n        throw std::invalid_argument(\"invalid tangent\
    \ radius or epsilon\");\n}\ntemplate<class Add>\nvoid normals(Point d, long double\
    \ len, long double delta, long double eps, Add add) {\n    const auto gap = len\
    \ - std::abs(delta), tol = eps * std::max(len, std::abs(delta));\n    if (gap\
    \ < -tol) return;\n    const auto u = d / len;\n    if (gap <= tol) { add(delta\
    \ < 0 ? -u : u); return; }\n    const auto q = delta / len;\n    const auto h\
    \ = std::sqrt((gap / len) * (1 + std::abs(q)));\n    const Point v{-u.imag(),\
    \ u.real()};\n    add(q * u - h * v);\n    add(q * u + h * v);\n}\n} // namespace\
    \ tangent_detail\n\ninline std::vector<Point> tangent_points(Point center, long\
    \ double radius, Point source,\n                                          long\
    \ double eps = tangent_eps) {\n    tangent_detail::validate(radius, eps);\n  \
    \  const auto d = source - center;\n    const auto len = std::abs(d);\n    std::vector<Point>\
    \ points;\n    if (len != 0) tangent_detail::normals(d, len, radius, eps, [&](Point\
    \ n) {\n        points.push_back(center + radius * n);\n    });\n    return points;\n\
    }\n\n// Tangent line represented by the first contact and unit normal.\ninline\
    \ CommonTangents common_tangents(Point a, long double r, Point b, long double\
    \ s,\n                                      long double eps = tangent_eps) {\n\
    \    tangent_detail::validate(r, eps);\n    tangent_detail::validate(s, eps);\n\
    \    const auto d = b - a;\n    const auto len = std::abs(d);\n    if (len ==\
    \ 0) return {r == s, {}};\n    std::vector<CircleTangent> lines;\n    for (bool\
    \ external : {true, false}) {\n        const auto t = external ? s : -s;\n   \
    \     tangent_detail::normals(d, len, r - t, eps, [&](Point n) {\n           \
    \ lines.push_back({a + r * n, b + t * n, n, external});\n        });\n    }\n\
    \    return {false, std::move(lines)};\n}\n\n} // namespace eez::daily::planar\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/geometry/CircleTangents.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/geometry/CircleTangents.hpp.html\n\
    #include \"PlanarProjection.hpp\"\n#include <algorithm>\n#include <cmath>\n#include\
    \ <limits>\n#include <stdexcept>\n#include <utility>\n#include <vector>\n\nnamespace\
    \ eez::daily::planar {\n\ninline constexpr long double tangent_eps = 64 * std::numeric_limits<long\
    \ double>::epsilon();\n\nstruct CircleTangent {\n    Point first, second, normal;\n\
    \    bool external;\n};\nstruct CommonTangents {\n    bool infinite;\n    std::vector<CircleTangent>\
    \ lines;\n};\n\nnamespace tangent_detail {\ninline void validate(long double r,\
    \ long double eps) {\n    if (!std::isfinite(r) || r <= 0 || !std::isfinite(eps)\
    \ || eps < 0 || eps >= 1)\n        throw std::invalid_argument(\"invalid tangent\
    \ radius or epsilon\");\n}\ntemplate<class Add>\nvoid normals(Point d, long double\
    \ len, long double delta, long double eps, Add add) {\n    const auto gap = len\
    \ - std::abs(delta), tol = eps * std::max(len, std::abs(delta));\n    if (gap\
    \ < -tol) return;\n    const auto u = d / len;\n    if (gap <= tol) { add(delta\
    \ < 0 ? -u : u); return; }\n    const auto q = delta / len;\n    const auto h\
    \ = std::sqrt((gap / len) * (1 + std::abs(q)));\n    const Point v{-u.imag(),\
    \ u.real()};\n    add(q * u - h * v);\n    add(q * u + h * v);\n}\n} // namespace\
    \ tangent_detail\n\ninline std::vector<Point> tangent_points(Point center, long\
    \ double radius, Point source,\n                                          long\
    \ double eps = tangent_eps) {\n    tangent_detail::validate(radius, eps);\n  \
    \  const auto d = source - center;\n    const auto len = std::abs(d);\n    std::vector<Point>\
    \ points;\n    if (len != 0) tangent_detail::normals(d, len, radius, eps, [&](Point\
    \ n) {\n        points.push_back(center + radius * n);\n    });\n    return points;\n\
    }\n\n// Tangent line represented by the first contact and unit normal.\ninline\
    \ CommonTangents common_tangents(Point a, long double r, Point b, long double\
    \ s,\n                                      long double eps = tangent_eps) {\n\
    \    tangent_detail::validate(r, eps);\n    tangent_detail::validate(s, eps);\n\
    \    const auto d = b - a;\n    const auto len = std::abs(d);\n    if (len ==\
    \ 0) return {r == s, {}};\n    std::vector<CircleTangent> lines;\n    for (bool\
    \ external : {true, false}) {\n        const auto t = external ? s : -s;\n   \
    \     tangent_detail::normals(d, len, r - t, eps, [&](Point n) {\n           \
    \ lines.push_back({a + r * n, b + t * n, n, external});\n        });\n    }\n\
    \    return {false, std::move(lines)};\n}\n\n} // namespace eez::daily::planar\n"
  dependsOn:
  - daily/geometry/PlanarProjection.hpp
  isVerificationFile: false
  path: daily/geometry/CircleTangents.hpp
  requiredBy:
  - tests/daily_spatial_tools.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/geometry/CircleTangents.hpp
layout: document
title: "\u5186\u3078\u306E\u63A5\u70B9\u3068\u4E8C\u5186\u306E\u5171\u901A\u63A5\u7DDA"
---

正の半径を持つ円と点に対して接点を、正の半径を持つ2つの円に対して共通接線を求める。

## API

名前空間は `eez::daily::planar`。点型は `PlanarProjection.hpp` の `Point`。

- `tangent_points(center,r,source,eps)`：点 `source` を通る接線の接点を0～2個返す。中心では空。円の内外・円上の判定に相対許容値を使う。
- `common_tangents(a,r,b,s,eps)`：2円の共通接線を0～4本列挙する。同一円では `infinite=true` かつ `lines` は空。同心で半径が異なる場合は `infinite=false` かつ空。
- `lines` の要素は第1・第2円との接点 `first,second` と、接線の単位法線 `normal`。接点が一致しても、単位法線 $n$ と第1接点 $p$ を使った $n\cdot(X-p)=0$ で直線を復元できる。`external` は両円の中心が接線の同じ側にある接線を表す。

各操作の時間・空間は $O(1)$。座標は有限、半径は有限かつ正で、座標と半径の絶対値は $10^{12}$ 以下を想定。
`eps` は比較対象ごとの相対許容値（既定は機械イプシロンの $64$ 倍、$0\leq\texttt{eps}<1$）。非有限・正でない半径、または範囲外・非有限の `eps` に `invalid_argument`。誤差域では厳密な本数判定を保証しない。

## 使用例

~~~cpp
#include "daily/geometry/CircleTangents.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::planar;
    const auto result = common_tangents(Point(0, 0), 1, Point(2, 0), 1);
    assert(!result.infinite && result.lines.size() == 3);
    auto same_contact = 0;
    for (const auto& line : result.lines)
        same_contact += line.first == line.second && !line.external;
    assert(same_contact == 1);
}
~~~
