---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transforms/range_06.cpp
    title: tests/sequence_transforms/range_06.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/PlateauUnitGrowth.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/PlateauUnitGrowth.hpp
  bundledCode: "#line 2 \"daily/algorithm/PlateauUnitGrowth.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/PlateauUnitGrowth.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <optional>\n#include <span>\n#include <stdexcept>\n\nnamespace eez::daily\
    \ {\n// Select a maximal equal-valued run and increment the entire run by one.\n\
    inline std::optional<std::uint64_t> plateau_unit_growth(\n        std::span<const\
    \ int> p,std::span<const int> q){\n    if(p.size()!=q.size())return std::nullopt;\n\
    \    std::uint64_t ans=0;\n    for(std::size_t i=0;i<p.size();++i){\n        if(p[i]>q[i])return\
    \ std::nullopt;\n        if(i && ((q[i-1]<q[i] && p[i-1]>=p[i]) ||\n         \
    \        (q[i-1]>q[i] && p[i-1]<=p[i])))return std::nullopt;\n        const auto\
    \ d=(i==0 || q[i-1]!=q[i])?std::int64_t(q[i])-p[i]:\n                        \
    \ std::max<std::int64_t>(0,std::int64_t(p[i-1])-p[i]);\n        if(ans>std::numeric_limits<std::uint64_t>::max()-std::uint64_t(d))\n\
    \            throw std::overflow_error(\"plateau move count\");\n        ans+=std::uint64_t(d);\n\
    \    }\n    return ans;\n}\n}  // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/PlateauUnitGrowth.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/PlateauUnitGrowth.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <optional>\n#include <span>\n#include <stdexcept>\n\nnamespace eez::daily\
    \ {\n// Select a maximal equal-valued run and increment the entire run by one.\n\
    inline std::optional<std::uint64_t> plateau_unit_growth(\n        std::span<const\
    \ int> p,std::span<const int> q){\n    if(p.size()!=q.size())return std::nullopt;\n\
    \    std::uint64_t ans=0;\n    for(std::size_t i=0;i<p.size();++i){\n        if(p[i]>q[i])return\
    \ std::nullopt;\n        if(i && ((q[i-1]<q[i] && p[i-1]>=p[i]) ||\n         \
    \        (q[i-1]>q[i] && p[i-1]<=p[i])))return std::nullopt;\n        const auto\
    \ d=(i==0 || q[i-1]!=q[i])?std::int64_t(q[i])-p[i]:\n                        \
    \ std::max<std::int64_t>(0,std::int64_t(p[i-1])-p[i]);\n        if(ans>std::numeric_limits<std::uint64_t>::max()-std::uint64_t(d))\n\
    \            throw std::overflow_error(\"plateau move count\");\n        ans+=std::uint64_t(d);\n\
    \    }\n    return ans;\n}\n}  // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/PlateauUnitGrowth.hpp
  requiredBy:
  - tests/sequence_transforms/range_06.cpp
  timestamp: '2026-12-25 02:30:54+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/PlateauUnitGrowth.hpp
layout: document
title: "\u540C\u3058\u9AD8\u3055\u306E\u6975\u5927\u533A\u9593\u3092\u4E00\u6BB5\u305A\
  \u3064\u6301\u3061\u4E0A\u3052\u308B"
---

整数列 P の極大な等値区間を一つ選んで全要素に 1 を加え、Q に一致させる。 最小手数。

## API

`eez::daily::plateau_unit_growth(p,q)`

不可能なら `std::nullopt`。全手数が uint64_t に収まらなければ `std::overflow_error`。

**計算量：** $O(N)$ 時間、$O(1)$ 補助空間。

## 使用例

~~~cpp
#include "daily/algorithm/PlateauUnitGrowth.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<int> p{0,2,0},q{3,3,3};
    assert(plateau_unit_growth(p,q)==5);
}
~~~

## 成立する理由

合体した隣接二点は分離できず、隣の高さの大小は反転できない。Q の高さが違う境界では P でも同じ向きの厳密な大小が必要。Q の等値区間を目標の高い順に処理すれば外側には合体しない。目標 H の区間を低い高さから一層ずつ積む。各層 h で初期高さが h 以下の場所の連結成分数だけ操作が必要であり、低い順ならちょうどそれだけで足りる。全層の和は $H-P_l+\sum_{i=l+1}^{r-1}\max(0,P_{i-1}-P_i)$。
