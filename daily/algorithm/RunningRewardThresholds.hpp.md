---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/multiset_expansion_15.cpp
    title: tests/multiset_expansion_15.cpp
  - icon: ':warning:'
    path: tests/multiset_expansion_15_samples.cpp
    title: tests/multiset_expansion_15_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/RunningRewardThresholds.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/RunningRewardThresholds.hpp
  bundledCode: "#line 2 \"daily/algorithm/RunningRewardThresholds.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/RunningRewardThresholds.hpp.html\n\
    #include <algorithm>\n#include <bit>\n#include <cstddef>\n#include <cstdint>\n\
    #include <stdexcept>\n#include <vector>\n\nnamespace eez::daily {\ninline std::uint32_t\
    \ running_reward_thresholds(std::vector<std::uint32_t> values){\n    if(values.empty())return\
    \ 0;\n    auto vmax=*std::max_element(values.begin(),values.end());if(vmax>1000000)throw\
    \ std::length_error(\"reward cap\");\n    std::sort(values.begin(),values.end());values.erase(std::unique(values.begin(),values.end()),values.end());using\
    \ U=std::uint64_t;\n    std::vector<U> bits((2*vmax+63)/64+1);bits[0]=1;\n   \
    \ for(auto x:values)if(x){auto shift=x/64,off=x%64;for(std::size_t w=(x+63)/64;w-->0;){U\
    \ v=bits[w];if(w==shift&&off)v&=(U(1)<<off)-1;\n            bits[w+shift]|=v<<off;if(off)bits[w+shift+1]|=v>>(64-off);}}\n\
    \    for(auto i=bits.size();i-->0;)if(bits[i])return static_cast<std::uint32_t>(64*i+63-std::countl_zero(bits[i]));\n\
    \    return 0;\n}\n} // namespace eez::daily\n"
  code: "#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/RunningRewardThresholds.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/RunningRewardThresholds.hpp.html\n\
    #include <algorithm>\n#include <bit>\n#include <cstddef>\n#include <cstdint>\n\
    #include <stdexcept>\n#include <vector>\n\nnamespace eez::daily {\ninline std::uint32_t\
    \ running_reward_thresholds(std::vector<std::uint32_t> values){\n    if(values.empty())return\
    \ 0;\n    auto vmax=*std::max_element(values.begin(),values.end());if(vmax>1000000)throw\
    \ std::length_error(\"reward cap\");\n    std::sort(values.begin(),values.end());values.erase(std::unique(values.begin(),values.end()),values.end());using\
    \ U=std::uint64_t;\n    std::vector<U> bits((2*vmax+63)/64+1);bits[0]=1;\n   \
    \ for(auto x:values)if(x){auto shift=x/64,off=x%64;for(std::size_t w=(x+63)/64;w-->0;){U\
    \ v=bits[w];if(w==shift&&off)v&=(U(1)<<off)-1;\n            bits[w+shift]|=v<<off;if(off)bits[w+shift+1]|=v>>(64-off);}}\n\
    \    for(auto i=bits.size();i-->0;)if(bits[i])return static_cast<std::uint32_t>(64*i+63-std::countl_zero(bits[i]));\n\
    \    return 0;\n}\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/RunningRewardThresholds.hpp
  requiredBy:
  - tests/multiset_expansion_15_samples.cpp
  - tests/multiset_expansion_15.cpp
  timestamp: '2026-12-27 17:15:56+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/RunningRewardThresholds.hpp
layout: document
title: "\u73FE\u5728\u70B9\u3088\u308A\u984D\u9762\u304C\u5927\u304D\u3044\u5831\u916C\
  \u3060\u3051\u3092\u53D6\u5F97\u3057\u3066\u3001\u6700\u7D42\u5F97\u70B9\u3092\u6700\
  \u5927\u306B\u3059\u308B"
---

0点から始め、未使用の報酬 $x$ が現在の得点より真に大きい場合だけ取得して $x$ 点を加えられる。取得順は選べる。 到達できる最終得点の最大値を返す。

## API

`running_reward_thresholds(values)` は非負32ビット値100万以下を受ける。0と重複は結果を変えない。

~~~cpp
#include "daily/algorithm/RunningRewardThresholds.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    assert(running_reward_thresholds({1,6,4,3,2})==11);
}
~~~

## 正当性と計算量

合法手順の額面は狭義昇順なので、異なる値を昇順に処理する。今まで到達できた点 $s<x$ だけを $s+x$ に移してビット集合に追加する。最高額面を $V$ とすると終点は常に $2V$ 未満。入力同値を何度も使う必要はない。

異なる正値 $D$、最大値 $V$ に対して時間 $O(N\log N+D\lceil V/64\rceil)$、空間 $O(N+\lceil V/64\rceil)$。
