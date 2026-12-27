---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/multiset_expansion_23.cpp
    title: tests/multiset_expansion_23.cpp
  - icon: ':warning:'
    path: tests/multiset_expansion_23_samples.cpp
    title: tests/multiset_expansion_23_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/ParallelTargetMixture.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ParallelTargetMixture.hpp
  bundledCode: "#line 2 \"daily/algorithm/ParallelTargetMixture.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/ParallelTargetMixture.hpp.html\n\
    #include <algorithm>\n#include <array>\n#include <cstdint>\n#include <optional>\n\
    #include <span>\n#include <stdexcept>\n#include <utility>\n#include <vector>\n\
    \nnamespace eez::daily {\nstruct MixtureSource {\n    std::uint32_t rate, temperature;\n\
    };\ninline std::optional<long double> parallel_target_mixture(std::span<const\
    \ MixtureSource> a,\n                                                        \
    \  std::uint64_t volume, std::uint32_t target) {\n    using U = std::uint64_t;\n\
    \    if (a.size() > 1000 || target > 100000000)\n        throw std::out_of_range(\"\
    mixture limits\");\n    std::array<std::vector<std::pair<unsigned, unsigned>>,\
    \ 2> s;\n    std::array<U, 2> heat{}, flow{};\n    U neutral = 0;\n    for (auto\
    \ [rate, temp] : a) {\n        if (rate > 100000000 || temp > 100000000)\n   \
    \         throw std::out_of_range(\"source limits\");\n        if (target == temp)\
    \ {\n            neutral += rate;\n            continue;\n        }\n        auto\
    \ g = temp > target ? 1 : 0;\n        unsigned d = g ? temp - target : target\
    \ - temp;\n        s[g].emplace_back(d, rate);\n        heat[g] += U(d) * rate;\n\
    \        flow[g] += rate;\n    }\n    if (!volume)\n        return 0;\n    unsigned\
    \ small = heat[0] < heat[1] ? 0 : 1, large = small ^ 1;\n    auto need = heat[small];\n\
    \    long double rate = neutral + flow[small];\n    std::sort(s[large].begin(),\
    \ s[large].end());\n    for (auto [delta, r] : s[large]) {\n        U take = std::min(need,\
    \ U(delta) * r);\n        rate += static_cast<long double>(take) / delta;\n  \
    \      need -= take;\n        if (!need)\n            break;\n    }\n    if (rate\
    \ == 0)\n        return std::nullopt;\n    return volume / rate;\n}\n} // namespace\
    \ eez::daily\n"
  code: "#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ParallelTargetMixture.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/ParallelTargetMixture.hpp.html\n\
    #include <algorithm>\n#include <array>\n#include <cstdint>\n#include <optional>\n\
    #include <span>\n#include <stdexcept>\n#include <utility>\n#include <vector>\n\
    \nnamespace eez::daily {\nstruct MixtureSource {\n    std::uint32_t rate, temperature;\n\
    };\ninline std::optional<long double> parallel_target_mixture(std::span<const\
    \ MixtureSource> a,\n                                                        \
    \  std::uint64_t volume, std::uint32_t target) {\n    using U = std::uint64_t;\n\
    \    if (a.size() > 1000 || target > 100000000)\n        throw std::out_of_range(\"\
    mixture limits\");\n    std::array<std::vector<std::pair<unsigned, unsigned>>,\
    \ 2> s;\n    std::array<U, 2> heat{}, flow{};\n    U neutral = 0;\n    for (auto\
    \ [rate, temp] : a) {\n        if (rate > 100000000 || temp > 100000000)\n   \
    \         throw std::out_of_range(\"source limits\");\n        if (target == temp)\
    \ {\n            neutral += rate;\n            continue;\n        }\n        auto\
    \ g = temp > target ? 1 : 0;\n        unsigned d = g ? temp - target : target\
    \ - temp;\n        s[g].emplace_back(d, rate);\n        heat[g] += U(d) * rate;\n\
    \        flow[g] += rate;\n    }\n    if (!volume)\n        return 0;\n    unsigned\
    \ small = heat[0] < heat[1] ? 0 : 1, large = small ^ 1;\n    auto need = heat[small];\n\
    \    long double rate = neutral + flow[small];\n    std::sort(s[large].begin(),\
    \ s[large].end());\n    for (auto [delta, r] : s[large]) {\n        U take = std::min(need,\
    \ U(delta) * r);\n        rate += static_cast<long double>(take) / delta;\n  \
    \      need -= take;\n        if (!need)\n            break;\n    }\n    if (rate\
    \ == 0)\n        return std::nullopt;\n    return volume / rate;\n}\n} // namespace\
    \ eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/ParallelTargetMixture.hpp
  requiredBy:
  - tests/multiset_expansion_23.cpp
  - tests/multiset_expansion_23_samples.cpp
  timestamp: '2026-12-27 18:11:16+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/ParallelTargetMixture.hpp
layout: document
title: "\u6D41\u91CF\u3068\u6E29\u5EA6\u304C\u7570\u306A\u308B\u8907\u6570\u306E\u6C34\
  \u6E90\u3092\u4E26\u5217\u306B\u4F7F\u3044\u3001\u6307\u5B9A\u6E29\u5EA6\u30FB\u4F53\
  \u7A4D\u3092\u6700\u77ED\u6642\u9593\u3067\u4F5C\u308B"
---

各水源には単位時間あたり流量と一定温度がある。各水源を必要な時間だけ同時に使い、ちょうど指定量・指定温度に混ぜる。 最短所要時間を浮動小数点で返し、不可能なら解なし。

## API

`parallel_target_mixture(sources,volume,target)`。体積・流量は同じ体積単位、温度には共通倍率を掛けた整数を使える。水源1000以下、温度・流量は各 $10^8$ 以下。体積0の所要時間は0。

~~~cpp
#include "daily/algorithm/ParallelTargetMixture.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<MixtureSource> a{ {2,0},{3,30} }; assert(parallel_target_mixture(a,8,15)==2);
}
~~~

## 正当性と計算量

単位時間の各水源の使用量を決め、その総量を最大化する。目標温度との差による熱の過不足を整数で比べ、寄与の少ない側は全て採用する。反対側は同じ熱を補うための体積が大きい（目標温度に近い）順に採るのが最適。目標温度の水は常に全量使える。得た最大流量で必要体積を割る。

時間 $O(N\log N)$、空間 $O(N)$。
