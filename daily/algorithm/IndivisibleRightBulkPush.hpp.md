---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transforms/range_10.cpp
    title: tests/sequence_transforms/range_10.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/IndivisibleRightBulkPush.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/IndivisibleRightBulkPush.hpp
  bundledCode: "#line 2 \"daily/algorithm/IndivisibleRightBulkPush.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/IndivisibleRightBulkPush.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <optional>\n#include <span>\n#include <stdexcept>\n#include <vector>\n\
    \nnamespace eez::daily {\nstruct BulkSweep {\n    std::size_t first, destination;\n\
    }; // Execute i -> i+1 for first<=i<destination.\nstruct RightBulkPushPlan {\n\
    \    std::uint64_t moves;\n    std::vector<BulkSweep> sweeps;\n};\n// Move ALL\
    \ contents of one position to its next position, without ever splitting masses.\n\
    inline std::optional<RightBulkPushPlan> indivisible_right_bulk_push(std::span<const\
    \ int> p,\n                                                                  \
    \  std::span<const int> q) {\n    if (p.size() != q.size())\n        return std::nullopt;\n\
    \    if (p.size() > std::size_t(std::numeric_limits<int>::max()))\n        throw\
    \ std::length_error(\"bulk push length\");\n    for (int x : p)\n        if (x\
    \ < 0)\n            return std::nullopt;\n    for (int x : q)\n        if (x <\
    \ 0)\n            return std::nullopt;\n    RightBulkPushPlan out{0, {}};\n  \
    \  std::size_t at = 0;\n    for (std::size_t j = 0; j < p.size(); ++j)\n     \
    \   if (q[j] > 0) {\n            while (at < p.size() && !p[at])\n           \
    \     ++at;\n            const auto l = at;\n            std::int64_t sum = 0;\n\
    \            while (at < p.size() && sum < q[j])\n                sum += p[at++];\n\
    \            if (sum != q[j] || at - 1 > j)\n                return std::nullopt;\n\
    \            out.moves += j - l;\n            if (l < j)\n                out.sweeps.push_back({l,\
    \ j});\n        }\n    while (at < p.size() && !p[at])\n        ++at;\n    if\
    \ (at != p.size())\n        return std::nullopt;\n    std::reverse(out.sweeps.begin(),\
    \ out.sweeps.end());\n    return out;\n}\n} // namespace eez::daily\n"
  code: "#pragma once // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/IndivisibleRightBulkPush.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/IndivisibleRightBulkPush.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <optional>\n#include <span>\n#include <stdexcept>\n#include <vector>\n\
    \nnamespace eez::daily {\nstruct BulkSweep {\n    std::size_t first, destination;\n\
    }; // Execute i -> i+1 for first<=i<destination.\nstruct RightBulkPushPlan {\n\
    \    std::uint64_t moves;\n    std::vector<BulkSweep> sweeps;\n};\n// Move ALL\
    \ contents of one position to its next position, without ever splitting masses.\n\
    inline std::optional<RightBulkPushPlan> indivisible_right_bulk_push(std::span<const\
    \ int> p,\n                                                                  \
    \  std::span<const int> q) {\n    if (p.size() != q.size())\n        return std::nullopt;\n\
    \    if (p.size() > std::size_t(std::numeric_limits<int>::max()))\n        throw\
    \ std::length_error(\"bulk push length\");\n    for (int x : p)\n        if (x\
    \ < 0)\n            return std::nullopt;\n    for (int x : q)\n        if (x <\
    \ 0)\n            return std::nullopt;\n    RightBulkPushPlan out{0, {}};\n  \
    \  std::size_t at = 0;\n    for (std::size_t j = 0; j < p.size(); ++j)\n     \
    \   if (q[j] > 0) {\n            while (at < p.size() && !p[at])\n           \
    \     ++at;\n            const auto l = at;\n            std::int64_t sum = 0;\n\
    \            while (at < p.size() && sum < q[j])\n                sum += p[at++];\n\
    \            if (sum != q[j] || at - 1 > j)\n                return std::nullopt;\n\
    \            out.moves += j - l;\n            if (l < j)\n                out.sweeps.push_back({l,\
    \ j});\n        }\n    while (at < p.size() && !p[at])\n        ++at;\n    if\
    \ (at != p.size())\n        return std::nullopt;\n    std::reverse(out.sweeps.begin(),\
    \ out.sweeps.end());\n    return out;\n}\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/IndivisibleRightBulkPush.hpp
  requiredBy:
  - tests/sequence_transforms/range_10.cpp
  timestamp: '2026-12-25 02:39:24+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/IndivisibleRightBulkPush.hpp
layout: document
title: "\u3042\u308B\u4F4D\u7F6E\u306E\u5168\u91CF\u3092\u307E\u3068\u3081\u3066\u4E00\
  \u3064\u53F3\u3078\u9001\u308B"
---

非負列 P のある位置の中身を全部まとめて右隣へ送る操作で Q に一致させる。 最小手数と圧縮した左から右への掃引列。

## API

`eez::daily::indivisible_right_bulk_push(p,q)`

一部だけ送ること、受け取った後に混ざった荷を分けることはできない。各 sweep は first から destination−1 の各点で全量を右送する。不正・不能は std::nullopt。

**計算量：** $O(N)$ 時間、圧縮出力以外 $O(1)$ 空間。

## 使用例

~~~cpp
#include "daily/algorithm/IndivisibleRightBulkPush.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<int> p{1,2,0,0},q{0,0,1,2};
    auto a=indivisible_right_bulk_push(p,q);
    assert(a && a->moves==4 && a->sweeps[0].destination==3);
}
~~~

## 成立する理由

各開始荷は分裂できず追い越しもできない。したがって各正の目標荷は、元の正の荷を順にその質量まで足した一意の連続群である。一番右の出発点が目的地より右なら不能。群の最左の荷は目的地まで全ての辺を通る必要があり、別目的地の荷とは同じ操作で運べない。目的地の右側の群から順に、各群を最左から掃いてまとめればこの下界を達成する。
