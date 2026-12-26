---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transforms/range2_07.cpp
    title: tests/sequence_transforms/range2_07.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/CompressedAccelerationPeak.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/CompressedAccelerationPeak.hpp
  bundledCode: "#line 2 \"daily/algorithm/CompressedAccelerationPeak.hpp\"\n     \
    \        // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/CompressedAccelerationPeak.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/CompressedAccelerationPeak.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <optional>\n#include <stdexcept>\n#include <utility>\n#include <vector>\n\
    \nnamespace eez::daily {\nstruct AccelerationPeak {\n  std::int64_t position;\n\
    \  int step;\n};\ninline std::optional<AccelerationPeak>\ncompressed_acceleration_peak(const\
    \ std::vector<std::pair<int, int>> &a) {\n  if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max()\
    \ / 2)) {\n    throw std::length_error(\"sequence too long\");\n  }\n  std::int64_t\
    \ v = 0, p = 0;\n  int time = 0;\n  std::optional<AccelerationPeak> best;\n  for\
    \ (auto [acc, len] : a) {\n    if (acc < -4 || acc > 4 || len < 0 || len > 1000000000\
    \ - time) {\n      throw std::invalid_argument(\"run beyond safe acceleration\
    \ bounds\");\n    }\n    if (!len) {\n      continue;\n    }\n    auto value =\
    \ [&](std::int64_t t) { return p + v * t + acc * (t * (t + 1) / 2); };\n    auto\
    \ consider = [&](std::int64_t t) {\n      if (t < 1 || t > len) {\n        return;\n\
    \      }\n      auto z = value(t);\n      int step = time + static_cast<int>(t);\n\
    \      if (!best || z > best->position || (z == best->position && step < best->step))\
    \ {\n        best = AccelerationPeak{z, step};\n      }\n    };\n    consider(1);\n\
    \    consider(len);\n    if (acc < 0 && v >= 0) {\n      auto t = v / (-acc);\n\
    \      consider(t);\n      consider(t - 1);\n      consider(t + 1);\n    }\n \
    \   p = value(len);\n    v += std::int64_t(acc) * len;\n    time += len;\n  }\n\
    \  return best;\n}\n} // namespace eez::daily\n"
  code: "#pragma once // eez CP Library:\n             // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/CompressedAccelerationPeak.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/CompressedAccelerationPeak.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <optional>\n#include <stdexcept>\n#include <utility>\n#include <vector>\n\
    \nnamespace eez::daily {\nstruct AccelerationPeak {\n  std::int64_t position;\n\
    \  int step;\n};\ninline std::optional<AccelerationPeak>\ncompressed_acceleration_peak(const\
    \ std::vector<std::pair<int, int>> &a) {\n  if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max()\
    \ / 2)) {\n    throw std::length_error(\"sequence too long\");\n  }\n  std::int64_t\
    \ v = 0, p = 0;\n  int time = 0;\n  std::optional<AccelerationPeak> best;\n  for\
    \ (auto [acc, len] : a) {\n    if (acc < -4 || acc > 4 || len < 0 || len > 1000000000\
    \ - time) {\n      throw std::invalid_argument(\"run beyond safe acceleration\
    \ bounds\");\n    }\n    if (!len) {\n      continue;\n    }\n    auto value =\
    \ [&](std::int64_t t) { return p + v * t + acc * (t * (t + 1) / 2); };\n    auto\
    \ consider = [&](std::int64_t t) {\n      if (t < 1 || t > len) {\n        return;\n\
    \      }\n      auto z = value(t);\n      int step = time + static_cast<int>(t);\n\
    \      if (!best || z > best->position || (z == best->position && step < best->step))\
    \ {\n        best = AccelerationPeak{z, step};\n      }\n    };\n    consider(1);\n\
    \    consider(len);\n    if (acc < 0 && v >= 0) {\n      auto t = v / (-acc);\n\
    \      consider(t);\n      consider(t - 1);\n      consider(t + 1);\n    }\n \
    \   p = value(len);\n    v += std::int64_t(acc) * len;\n    time += len;\n  }\n\
    \  return best;\n}\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/CompressedAccelerationPeak.hpp
  requiredBy:
  - tests/sequence_transforms/range2_07.cpp
  timestamp: '2026-12-27 02:27:45+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/CompressedAccelerationPeak.hpp
layout: document
title: "\u7B49\u52A0\u901F\u5EA6\u306E\u533A\u9593\u5217\u304B\u3089\u4E8C\u91CD\u7D2F\
  \u7A4D\u548C\u306E\u6700\u9AD8\u4F4D\u7F6E\u3092\u8A08\u7B97"
---

初速と初期位置を 0 とし、各ステップで「速度に加速度を足し、その新速度を位置に足す」。区間ごとに一定加速度と反復数が与えられたとき、1 ステップ目以降の最高位置を求める。

## API

`eez::daily::compressed_acceleration_peak(runs)`

最高位置とそれを最初に取るステップ番号。空または全て長さ 0 なら `nullopt`。 ペアは `(加速度, 反復数)`。64-bit の厳密計算のため、$|a|\le4$、非負の反復数、総反復数 $10^9$ 以下。範囲外は `invalid_argument`。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** 加速度区間数を $N$ として時間 $O(N)$、補助領域 $O(1)$。

## 使用例

~~~cpp
#include "daily/algorithm/CompressedAccelerationPeak.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    auto p=compressed_acceleration_peak({ {-1,2},{2,3},{-3,2} }); assert(p && p->position==4);
}
~~~

## 成立する理由

各区間の $t$ ステップ後は $p+tv+a t(t+1)/2$。凸または一次なら両端、下に加速する凹区間ならさらに速度の符号が変わる時刻の前後だけを確認すればよい。同点では最も早い時刻を選ぶ。

**関連問題：** [ABC240F](https://atcoder.jp/contests/abc240/tasks/abc240_f)
