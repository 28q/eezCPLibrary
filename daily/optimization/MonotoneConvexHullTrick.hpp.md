---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/daily_dp_optimization.cpp
    title: tests/daily_dp_optimization.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
  bundledCode: "#line 2 \"daily/optimization/MonotoneConvexHullTrick.hpp\"\n#include\
    \ <cstddef>\n#include <cstdint>\n#include <deque>\n#include <optional>\n#include\
    \ <stdexcept>\n\nnamespace eez::daily {\n\nclass MonotoneConvexHullTrick {\n \
    \   struct Line { std::int64_t a, b; std::size_t id; };\n    static constexpr\
    \ std::int64_t limit = 1'000'000'000;\n    std::deque<Line> hull_;\n    std::size_t\
    \ size_ = 0;\n    std::optional<std::int64_t> last_x_;\n    static bool outside(std::int64_t\
    \ x) { return x < -limit || x > limit; }\n    static std::int64_t eval(Line l,\
    \ std::int64_t x) { return l.a * x + l.b; }\n    static bool redundant(Line x,\
    \ Line y, Line z) {\n        return (y.b - x.b) * (y.a - z.a) >= (z.b - y.b) *\
    \ (x.a - y.a);\n    }\n\npublic:\n    struct Minimum { std::int64_t value; std::size_t\
    \ id; };\n\n    // Slopes must be nonincreasing. IDs follow order of insertion.\n\
    \    std::size_t add(std::int64_t a, std::int64_t b) {\n        if (outside(a)\
    \ || outside(b) || (!hull_.empty() && a > hull_.back().a))\n            throw\
    \ std::invalid_argument(\"monotone CHT line\");\n        const Line line{a, b,\
    \ size_++};\n        if (!hull_.empty() && a == hull_.back().a) {\n          \
    \  if (b >= hull_.back().b) return line.id;\n            hull_.pop_back();\n \
    \       }\n        while (hull_.size() >= 2 && redundant(hull_[hull_.size() -\
    \ 2], hull_.back(), line))\n            hull_.pop_back();\n        hull_.push_back(line);\n\
    \        return line.id;\n    }\n\n    // Query x values must be nondecreasing.\
    \ Equal values select the earliest ID.\n    std::optional<Minimum> query(std::int64_t\
    \ x) {\n        if (outside(x) || (last_x_ && x < *last_x_))\n            throw\
    \ std::invalid_argument(\"monotone CHT query\");\n        last_x_ = x;\n     \
    \   while (hull_.size() >= 2 && eval(hull_[1], x) < eval(hull_[0], x))\n     \
    \       hull_.pop_front();\n        if (hull_.empty()) return std::nullopt;\n\
    \        return Minimum{eval(hull_.front(), x), hull_.front().id};\n    }\n};\n\
    } // namespace eez::daily\n"
  code: "#pragma once\n#include <cstddef>\n#include <cstdint>\n#include <deque>\n\
    #include <optional>\n#include <stdexcept>\n\nnamespace eez::daily {\n\nclass MonotoneConvexHullTrick\
    \ {\n    struct Line { std::int64_t a, b; std::size_t id; };\n    static constexpr\
    \ std::int64_t limit = 1'000'000'000;\n    std::deque<Line> hull_;\n    std::size_t\
    \ size_ = 0;\n    std::optional<std::int64_t> last_x_;\n    static bool outside(std::int64_t\
    \ x) { return x < -limit || x > limit; }\n    static std::int64_t eval(Line l,\
    \ std::int64_t x) { return l.a * x + l.b; }\n    static bool redundant(Line x,\
    \ Line y, Line z) {\n        return (y.b - x.b) * (y.a - z.a) >= (z.b - y.b) *\
    \ (x.a - y.a);\n    }\n\npublic:\n    struct Minimum { std::int64_t value; std::size_t\
    \ id; };\n\n    // Slopes must be nonincreasing. IDs follow order of insertion.\n\
    \    std::size_t add(std::int64_t a, std::int64_t b) {\n        if (outside(a)\
    \ || outside(b) || (!hull_.empty() && a > hull_.back().a))\n            throw\
    \ std::invalid_argument(\"monotone CHT line\");\n        const Line line{a, b,\
    \ size_++};\n        if (!hull_.empty() && a == hull_.back().a) {\n          \
    \  if (b >= hull_.back().b) return line.id;\n            hull_.pop_back();\n \
    \       }\n        while (hull_.size() >= 2 && redundant(hull_[hull_.size() -\
    \ 2], hull_.back(), line))\n            hull_.pop_back();\n        hull_.push_back(line);\n\
    \        return line.id;\n    }\n\n    // Query x values must be nondecreasing.\
    \ Equal values select the earliest ID.\n    std::optional<Minimum> query(std::int64_t\
    \ x) {\n        if (outside(x) || (last_x_ && x < *last_x_))\n            throw\
    \ std::invalid_argument(\"monotone CHT query\");\n        last_x_ = x;\n     \
    \   while (hull_.size() >= 2 && eval(hull_[1], x) < eval(hull_[0], x))\n     \
    \       hull_.pop_front();\n        if (hull_.empty()) return std::nullopt;\n\
    \        return Minimum{eval(hull_.front(), x), hull_.front().id};\n    }\n};\n\
    } // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/optimization/MonotoneConvexHullTrick.hpp
  requiredBy:
  - tests/daily_dp_optimization.cpp
  timestamp: '2026-12-19 00:34:00+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/optimization/MonotoneConvexHullTrick.hpp
layout: document
title: "\u5358\u8ABF\u306A\u76F4\u7DDA\u8FFD\u52A0\u3068\u6700\u5C0F\u5024"
---

傾きが非増加な順で直線が追加され、座標が非減少な順で照会される。各照会点で追加済みの直線の値の最小値と直線番号を求める。

## API

- `add(a,b)`：直線 $y=ax+b$ を追加し、追加順の番号を返す。傾きは非増加の順で与える。
- `query(x)`：値の最小値と直線番号を返す。空なら `std::nullopt`、同値なら最も早く追加した直線。照会点は非減少順。
- 追加と照会を任意に交互に行える。

## 制約（適用条件）

- $|a|,|b|,|x|\leq10^9$。この範囲で符号付き64ビット整数による厳密判定。
- 各操作は償却 $O(1)$ 時間、現時点までの追加数を $N$ として $O(N)$ 空間。
