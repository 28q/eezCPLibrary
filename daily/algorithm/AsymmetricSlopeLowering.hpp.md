---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: daily/algorithm/MatchingHeightPairs.hpp
    title: "\u4E0A\u4E0B\u306E\u9AD8\u3055\u3092\u524A\u3063\u3066\u5408\u8A08\u3092\
      \u305D\u308D\u3048\u3001\u4E0A\u5217\u306E\u50BE\u304D\u3082\u6291\u3048\u308B"
  - icon: ':warning:'
    path: tests/sequence_transforms/range2_37.cpp
    title: tests/sequence_transforms/range2_37.cpp
  - icon: ':warning:'
    path: tests/sequence_transforms/range_10.cpp
    title: tests/sequence_transforms/range_10.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/AsymmetricSlopeLowering.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/AsymmetricSlopeLowering.hpp
  bundledCode: "#line 2 \"daily/algorithm/AsymmetricSlopeLowering.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/AsymmetricSlopeLowering.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <optional>\n#include <span>\n#include <stdexcept>\n#include <vector>\n\
    \nnamespace eez::daily {\nstruct SlopeLoweringPlan {\n    std::uint64_t moves;\n\
    \    std::vector<int> result;\n};\n// Lower individual entries until each edge\
    \ rise <=up[i] and fall <=down[i].\ninline std::optional<SlopeLoweringPlan> asymmetric_slope_lowering(std::span<const\
    \ int> p,\n                                                                  std::span<const\
    \ int> up,\n                                                                 \
    \ std::span<const int> down) {\n    const auto m = p.empty() ? 0 : p.size() -\
    \ 1;\n    if (up.size() != m || down.size() != m)\n        return std::nullopt;\n\
    \    if (p.size() > std::size_t(std::numeric_limits<int>::max()))\n        throw\
    \ std::length_error(\"slope length\");\n    SlopeLoweringPlan out{0, {p.begin(),\
    \ p.end()}};\n    for (std::size_t i = 0; i < m; ++i) {\n        if (up[i] < 0\
    \ || down[i] < 0)\n            return std::nullopt;\n        out.result[i + 1]\
    \ =\n            int(std::min<std::int64_t>(out.result[i + 1], std::int64_t(out.result[i])\
    \ + up[i]));\n    }\n    for (auto j = m; j > 0; --j)\n        out.result[j -\
    \ 1] = int(\n            std::min<std::int64_t>(out.result[j - 1], std::int64_t(out.result[j])\
    \ + down[j - 1]));\n    for (std::size_t i = 0; i < p.size(); ++i)\n        out.moves\
    \ += std::uint64_t(std::int64_t(p[i]) - out.result[i]);\n    return out;\n}\n\
    } // namespace eez::daily\n"
  code: "#pragma once // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/AsymmetricSlopeLowering.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/AsymmetricSlopeLowering.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <optional>\n#include <span>\n#include <stdexcept>\n#include <vector>\n\
    \nnamespace eez::daily {\nstruct SlopeLoweringPlan {\n    std::uint64_t moves;\n\
    \    std::vector<int> result;\n};\n// Lower individual entries until each edge\
    \ rise <=up[i] and fall <=down[i].\ninline std::optional<SlopeLoweringPlan> asymmetric_slope_lowering(std::span<const\
    \ int> p,\n                                                                  std::span<const\
    \ int> up,\n                                                                 \
    \ std::span<const int> down) {\n    const auto m = p.empty() ? 0 : p.size() -\
    \ 1;\n    if (up.size() != m || down.size() != m)\n        return std::nullopt;\n\
    \    if (p.size() > std::size_t(std::numeric_limits<int>::max()))\n        throw\
    \ std::length_error(\"slope length\");\n    SlopeLoweringPlan out{0, {p.begin(),\
    \ p.end()}};\n    for (std::size_t i = 0; i < m; ++i) {\n        if (up[i] < 0\
    \ || down[i] < 0)\n            return std::nullopt;\n        out.result[i + 1]\
    \ =\n            int(std::min<std::int64_t>(out.result[i + 1], std::int64_t(out.result[i])\
    \ + up[i]));\n    }\n    for (auto j = m; j > 0; --j)\n        out.result[j -\
    \ 1] = int(\n            std::min<std::int64_t>(out.result[j - 1], std::int64_t(out.result[j])\
    \ + down[j - 1]));\n    for (std::size_t i = 0; i < p.size(); ++i)\n        out.moves\
    \ += std::uint64_t(std::int64_t(p[i]) - out.result[i]);\n    return out;\n}\n\
    } // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/AsymmetricSlopeLowering.hpp
  requiredBy:
  - tests/sequence_transforms/range2_37.cpp
  - tests/sequence_transforms/range_10.cpp
  - daily/algorithm/MatchingHeightPairs.hpp
  timestamp: '2026-12-25 02:39:24+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/AsymmetricSlopeLowering.hpp
layout: document
title: "\u5404\u8FBA\u306E\u4E0A\u308A\u5E45\u30FB\u4E0B\u308A\u5E45\u306E\u5236\u9650\
  \u306B\u5408\u308F\u305B\u3066\u9AD8\u3055\u3092\u524A\u308B"
---

高さ列 P の各点を 1 ずつ低くして、辺ごとに指定された上り幅・下り幅の上限を両方満たす。 最小手数と全点で最大の完成列。

## API

`eez::daily::asymmetric_slope_lowering(p,up,down)`

up[i] は $Q_{i+1}-Q_i$、down[i] は $Q_i-Q_{i+1}$ の非負上限。高さは負でも可。不正上限・長さは std::nullopt。

**計算量：** $O(N)$ 時間、出力以外 $O(1)$ 空間。

## 使用例

~~~cpp
#include "daily/algorithm/AsymmetricSlopeLowering.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<int> p{2,9,0},u{3,1},d{1,2};
    auto a=asymmetric_slope_lowering(p,u,d);
    assert(a && a->moves==7 && a->result[1]==2);
}
~~~

## 成立する理由

各点の高さは、他の任意の点の初期高さにそこからの各辺の上限を足したもの以下。上限が非負なので往復する経路はこの制限を強めない。左から上り上限、右から下り上限を伝える二走査で、全ての制限の最小を同時に達成する。完成値が各点で最大なので削減量の総和も最小。
