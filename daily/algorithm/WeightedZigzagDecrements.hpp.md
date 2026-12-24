---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transforms/range_08.cpp
    title: tests/sequence_transforms/range_08.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/WeightedZigzagDecrements.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/WeightedZigzagDecrements.hpp
  bundledCode: "#line 2 \"daily/algorithm/WeightedZigzagDecrements.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/WeightedZigzagDecrements.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <optional>\n#include <utility>\n#include <span>\n#include <stdexcept>\n\
    #include <vector>\n\nnamespace eez::daily {\nstruct WeightedZigzagPlan{std::uint64_t\
    \ cost;std::vector<std::int64_t> result;};\n// One unit decrease at site i costs\
    \ price[i]. Require alternating strict inequalities.\ninline std::optional<WeightedZigzagPlan>\
    \ weighted_zigzag_decrements(\n        std::span<const int> p,std::span<const\
    \ std::uint32_t> price){\n    if(p.size()!=price.size())return std::nullopt;\n\
    \    std::optional<WeightedZigzagPlan> ans;\n    for(int parity=0;parity<2;++parity){\n\
    \        WeightedZigzagPlan trial{0,std::vector<std::int64_t>(p.begin(),p.end())};bool\
    \ overflow=false;\n        for(std::size_t i=std::size_t(parity);i<p.size();i+=2){\n\
    \            auto&v=trial.result[i];\n            if(i)v=std::min(v,std::int64_t(p[i-1])-1);\n\
    \            if(i+1<p.size())v=std::min(v,std::int64_t(p[i+1])-1);\n         \
    \   const auto c=std::uint64_t(std::int64_t(p[i])-v)*price[i];\n            if(trial.cost>std::numeric_limits<std::uint64_t>::max()-c){overflow=true;break;}\n\
    \            trial.cost+=c;\n        }\n        if(!overflow && (!ans || trial.cost<ans->cost))ans=std::move(trial);\n\
    \    }\n    if(!ans)throw std::overflow_error(\"zigzag price\");\n    return ans;\n\
    }\n}  // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/WeightedZigzagDecrements.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/WeightedZigzagDecrements.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <optional>\n#include <utility>\n#include <span>\n#include <stdexcept>\n\
    #include <vector>\n\nnamespace eez::daily {\nstruct WeightedZigzagPlan{std::uint64_t\
    \ cost;std::vector<std::int64_t> result;};\n// One unit decrease at site i costs\
    \ price[i]. Require alternating strict inequalities.\ninline std::optional<WeightedZigzagPlan>\
    \ weighted_zigzag_decrements(\n        std::span<const int> p,std::span<const\
    \ std::uint32_t> price){\n    if(p.size()!=price.size())return std::nullopt;\n\
    \    std::optional<WeightedZigzagPlan> ans;\n    for(int parity=0;parity<2;++parity){\n\
    \        WeightedZigzagPlan trial{0,std::vector<std::int64_t>(p.begin(),p.end())};bool\
    \ overflow=false;\n        for(std::size_t i=std::size_t(parity);i<p.size();i+=2){\n\
    \            auto&v=trial.result[i];\n            if(i)v=std::min(v,std::int64_t(p[i-1])-1);\n\
    \            if(i+1<p.size())v=std::min(v,std::int64_t(p[i+1])-1);\n         \
    \   const auto c=std::uint64_t(std::int64_t(p[i])-v)*price[i];\n            if(trial.cost>std::numeric_limits<std::uint64_t>::max()-c){overflow=true;break;}\n\
    \            trial.cost+=c;\n        }\n        if(!overflow && (!ans || trial.cost<ans->cost))ans=std::move(trial);\n\
    \    }\n    if(!ans)throw std::overflow_error(\"zigzag price\");\n    return ans;\n\
    }\n}  // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/WeightedZigzagDecrements.hpp
  requiredBy:
  - tests/sequence_transforms/range_08.cpp
  timestamp: '2026-12-25 02:30:54+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/WeightedZigzagDecrements.hpp
layout: document
title: "\u70B9\u3054\u3068\u306E\u5358\u4FA1\u3067\u5024\u3092\u6E1B\u3089\u3057\u53B3\
  \u5BC6\u306A\u30B8\u30B0\u30B6\u30B0\u306B\u3059\u308B"
---

位置 i の高さを 1 減らす費用が異なる整数列で、大小関係が交互になる列を作る。 最小費用と完成列。

## API

`eez::daily::weighted_zigzag_decrements(p,price)`

結果は int64_t で入力最小値より低くてもよい。長さ不一致は std::nullopt、最適費用自体が 64 ビットを超える場合は std::overflow_error。

**計算量：** $O(N)$ 時間・空間。

## 使用例

~~~cpp
#include "daily/algorithm/WeightedZigzagDecrements.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<int> p{2,2,2};
    std::vector<std::uint32_t> c{1,5,1};
    assert(weighted_zigzag_decrements(p,c)->cost==2);
}
~~~

## 成立する理由

偶数位置か奇数位置のどちらかが谷。山を低くしても隣の谷に対する条件が厳しくなるだけなので、山は元のままが最善。各谷は左右の山の小さい方より 1 小さくなるまで必要な分だけ下げる。この二通りの費用を比較する。
