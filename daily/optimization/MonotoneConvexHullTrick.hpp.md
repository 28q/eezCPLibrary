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
    links:
    - https://28q.github.io/eezCPLibrary/daily/optimization/MonotoneConvexHullTrick.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/optimization/MonotoneConvexHullTrick.hpp
  bundledCode: "#line 2 \"daily/optimization/MonotoneConvexHullTrick.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/optimization/MonotoneConvexHullTrick.hpp.html\n\
    #include <cstddef>\n#include <cstdint>\n#include <deque>\n#include <optional>\n\
    #include <stdexcept>\n\nnamespace eez::daily {\n\nclass MonotoneConvexHullTrick\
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
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/optimization/MonotoneConvexHullTrick.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/optimization/MonotoneConvexHullTrick.hpp.html\n\
    #include <cstddef>\n#include <cstdint>\n#include <deque>\n#include <optional>\n\
    #include <stdexcept>\n\nnamespace eez::daily {\n\nclass MonotoneConvexHullTrick\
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
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/optimization/MonotoneConvexHullTrick.hpp
layout: document
title: "\u5358\u8ABF\u306A\u76F4\u7DDA\u8FFD\u52A0\u3068\u6700\u5C0F\u5024"
---

傾きの非増加順での直線追加と、座標の非減少順での照会に対して、指定座標での最小値と、その値を取る直線の追加番号を求める。

## API

- `eez::daily::MonotoneConvexHullTrick hull`：直線のない状態から始める。
- `add(a,b)`：直線 $y=ax+b$ を追加し、0始まりの追加番号を返す。傾きが同じ場合も追加できる。最小値を取らないため内部から省かれる直線にも番号を割り当てる。
- `query(x)`：`value` が最小値、`id` が直線番号。複数の直線が最小なら最も早く追加したものを返す。空なら `nullopt` だが、その照会点は以後の照会順の制約に含まれる。
- 追加・照会は任意に交互に行えるが、操作の種類ごとの単調性は守る。一般の傾き順・照会順や任意の直線削除には対応しない。

## 制約（適用条件）

- $$\lvert a\rvert,\lvert b\rvert,\lvert x\rvert\le10^9$$。範囲や単調性に違反すると `invalid_argument`。有効な入力では符号付き64ビット整数による厳密判定。
- 各操作は償却 $O(1)$ 時間、現時点までの追加数を $N$ として $O(N)$ 空間。

## 使用例

~~~cpp
#include "daily/optimization/MonotoneConvexHullTrick.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    MonotoneConvexHullTrick hull;
    assert(!hull.query(-1));
    const auto first = hull.add(2, 0);
    hull.add(2, 1);
    const auto third = hull.add(1, 1);
    assert(third == 2 && hull.query(1)->id == first);
    assert(hull.query(2)->id == third && hull.query(2)->value == 3);
}
~~~
