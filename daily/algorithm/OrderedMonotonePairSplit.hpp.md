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
    - https://28q.github.io/eezCPLibrary/daily/algorithm/OrderedMonotonePairSplit.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/OrderedMonotonePairSplit.hpp
  bundledCode: "#line 2 \"daily/algorithm/OrderedMonotonePairSplit.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/OrderedMonotonePairSplit.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <optional>\n#include <span>\n#include <stdexcept>\n#include <vector>\n\
    \nnamespace eez::daily {\nstruct MonotonePairPlan {\n    std::uint32_t count;\n\
    \    std::vector<int> increasing, decreasing;\n};\n// Split p[i]=a[i]+b[i] into\
    \ NONNEGATIVE rails: a weakly rising, b weakly falling.\n// The allowed inclusive\
    \ range for a[i] is [lo[i],hi[i]]. Count modulo mod and give one witness.\ninline\
    \ std::optional<MonotonePairPlan>\nordered_monotone_pair_split(std::span<const\
    \ int> p, std::span<const int> lo,\n                            std::span<const\
    \ int> hi, std::uint32_t mod,\n                            std::size_t budget\
    \ = 20'000'000) {\n    if (!mod || p.size() != lo.size() || p.size() != hi.size())\n\
    \        return std::nullopt;\n    MonotonePairPlan out{std::uint32_t(1 % mod),\
    \ {}, {}};\n    if (p.empty())\n        return out;\n    int bound = 0, prev =\
    \ 0;\n    for (std::size_t i = 0; i < p.size(); ++i) {\n        if (p[i] < 0 ||\
    \ lo[i] < 0 || hi[i] < lo[i] || hi[i] > p[i])\n            return std::nullopt;\n\
    \        const auto rise = i ? std::max<std::int64_t>(0, std::int64_t(p[i]) -\
    \ p[i - 1]) : 0;\n        const auto a = std::max<std::int64_t>(lo[i], prev +\
    \ rise);\n        if (a > hi[i])\n            return std::nullopt;\n        prev\
    \ = int(a);\n        out.increasing.push_back(prev);\n        out.decreasing.push_back(p[i]\
    \ - prev);\n        bound = std::max(bound, hi[i]);\n    }\n    if (bound == std::numeric_limits<int>::max()\
    \ || std::size_t(bound) + 1 > budget / p.size())\n        throw std::length_error(\"\
    monotone split DP budget\");\n    std::vector<std::uint32_t> dp(bound + 1), next(bound\
    \ + 1);\n    for (int x = lo[0]; x <= hi[0]; ++x)\n        dp[x] = std::uint32_t(1\
    \ % mod);\n    for (std::size_t i = 1; i < p.size(); ++i) {\n        const auto\
    \ gap = std::max(0, p[i] - p[i - 1]);\n        std::uint64_t sum = 0;\n      \
    \  for (int x = 0; x <= bound; ++x) {\n            if (x >= gap) {\n         \
    \       sum += dp[x - gap];\n                if (sum >= mod)\n               \
    \     sum -= mod;\n            }\n            next[x] = (lo[i] <= x && x <= hi[i])\
    \ ? std::uint32_t(sum) : 0;\n        }\n        dp.swap(next);\n    }\n    std::uint64_t\
    \ sum = 0;\n    for (auto x : dp) {\n        sum += x;\n        if (sum >= mod)\n\
    \            sum -= mod;\n    }\n    out.count = std::uint32_t(sum);\n    return\
    \ out;\n}\n} // namespace eez::daily\n"
  code: "#pragma once // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/OrderedMonotonePairSplit.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/OrderedMonotonePairSplit.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <optional>\n#include <span>\n#include <stdexcept>\n#include <vector>\n\
    \nnamespace eez::daily {\nstruct MonotonePairPlan {\n    std::uint32_t count;\n\
    \    std::vector<int> increasing, decreasing;\n};\n// Split p[i]=a[i]+b[i] into\
    \ NONNEGATIVE rails: a weakly rising, b weakly falling.\n// The allowed inclusive\
    \ range for a[i] is [lo[i],hi[i]]. Count modulo mod and give one witness.\ninline\
    \ std::optional<MonotonePairPlan>\nordered_monotone_pair_split(std::span<const\
    \ int> p, std::span<const int> lo,\n                            std::span<const\
    \ int> hi, std::uint32_t mod,\n                            std::size_t budget\
    \ = 20'000'000) {\n    if (!mod || p.size() != lo.size() || p.size() != hi.size())\n\
    \        return std::nullopt;\n    MonotonePairPlan out{std::uint32_t(1 % mod),\
    \ {}, {}};\n    if (p.empty())\n        return out;\n    int bound = 0, prev =\
    \ 0;\n    for (std::size_t i = 0; i < p.size(); ++i) {\n        if (p[i] < 0 ||\
    \ lo[i] < 0 || hi[i] < lo[i] || hi[i] > p[i])\n            return std::nullopt;\n\
    \        const auto rise = i ? std::max<std::int64_t>(0, std::int64_t(p[i]) -\
    \ p[i - 1]) : 0;\n        const auto a = std::max<std::int64_t>(lo[i], prev +\
    \ rise);\n        if (a > hi[i])\n            return std::nullopt;\n        prev\
    \ = int(a);\n        out.increasing.push_back(prev);\n        out.decreasing.push_back(p[i]\
    \ - prev);\n        bound = std::max(bound, hi[i]);\n    }\n    if (bound == std::numeric_limits<int>::max()\
    \ || std::size_t(bound) + 1 > budget / p.size())\n        throw std::length_error(\"\
    monotone split DP budget\");\n    std::vector<std::uint32_t> dp(bound + 1), next(bound\
    \ + 1);\n    for (int x = lo[0]; x <= hi[0]; ++x)\n        dp[x] = std::uint32_t(1\
    \ % mod);\n    for (std::size_t i = 1; i < p.size(); ++i) {\n        const auto\
    \ gap = std::max(0, p[i] - p[i - 1]);\n        std::uint64_t sum = 0;\n      \
    \  for (int x = 0; x <= bound; ++x) {\n            if (x >= gap) {\n         \
    \       sum += dp[x - gap];\n                if (sum >= mod)\n               \
    \     sum -= mod;\n            }\n            next[x] = (lo[i] <= x && x <= hi[i])\
    \ ? std::uint32_t(sum) : 0;\n        }\n        dp.swap(next);\n    }\n    std::uint64_t\
    \ sum = 0;\n    for (auto x : dp) {\n        sum += x;\n        if (sum >= mod)\n\
    \            sum -= mod;\n    }\n    out.count = std::uint32_t(sum);\n    return\
    \ out;\n}\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/OrderedMonotonePairSplit.hpp
  requiredBy:
  - tests/sequence_transforms/range_10.cpp
  timestamp: '2026-12-25 02:39:24+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/OrderedMonotonePairSplit.hpp
layout: document
title: "\u5404\u5024\u3092\u975E\u6E1B\u5C11\u5217\u3068\u975E\u5897\u52A0\u5217\u306E\
  \u548C\u306B\u5206\u3051\u308B"
---

各位置で非負整数 $P_i=A_i+B_i$ に分け、A は非減少、B は非増加、かつ A の位置別範囲を満たす。 分解総数の剰余と、一つの実現する二列。

## API

`eez::daily::ordered_monotone_pair_split(p,lo,hi,mod,budget)`

0≤lo[i]≤hi[i]≤P[i]。任意の正の uint32_t 法を使用可。不能・不正は std::nullopt。剰余 0 でも解があるときは二列を返す。既定 2000 万更新を超えれば std::length_error。

**計算量：** $H=\max hi_i$ として $O(N(H+1))$ 時間、出力込み $O(N+H)$ 空間。

## 使用例

~~~cpp
#include "daily/algorithm/OrderedMonotonePairSplit.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<int> p{2,2},lo{0,0},hi{2,2};
    auto a=ordered_monotone_pair_split(p,lo,hi,6);
    assert(a && a->count==0 && a->increasing.size()==2);
}
~~~

## 成立する理由

二列の単調性を合わせると $A_i-A_{i-1}\ge\max(0,P_i-P_{i-1})$。各位置の最小の許される先頭値を順に取れば実現性と一解が得られる。総数は A の末尾値ごとに DP し、この上昇幅を満たす直前値の接頭和だけを加える。
