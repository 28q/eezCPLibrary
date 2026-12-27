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
    - https://28q.github.io/eezCPLibrary/daily/algorithm/CappedUpgradeStaffing.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/CappedUpgradeStaffing.hpp
  bundledCode: "#line 2 \"daily/algorithm/CappedUpgradeStaffing.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/CappedUpgradeStaffing.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <optional>\n#include <span>\n#include <stdexcept>\n#include <vector>\n\
    \nnamespace eez::daily {\nstruct UpgradePlan{std::uint32_t cost;std::vector<std::uint32_t>\
    \ gain;};\ninline std::optional<std::uint64_t> capped_upgrade_staffing(std::span<const\
    \ unsigned> targets,std::span<const UpgradePlan> plans,std::size_t state_limit=2000000){\n\
    \    if(targets.empty()||targets.size()>5||!state_limit)throw std::invalid_argument(\"\
    dimension 1..5, positive state limit\");\n    if(plans.size()>std::numeric_limits<std::uint32_t>::max())throw\
    \ std::length_error(\"plan count\");\n    std::vector<std::size_t> stride;std::size_t\
    \ s=1;for(auto t:targets){if(t>1000)throw std::invalid_argument(\"target <=1000\"\
    );if(s>state_limit/(t+1))throw std::length_error(\"state limit\");stride.push_back(s);s*=t+1;}\n\
    \    using U=std::uint64_t;constexpr auto inf=std::numeric_limits<U>::max();std::vector<U>\
    \ dp(s,inf);dp[0]=0;\n    for(auto const&p:plans){if(p.gain.size()!=targets.size())throw\
    \ std::invalid_argument(\"gain dimension\");\n        for(std::size_t i=s;i-->0;)if(dp[i]!=inf){auto\
    \ next=i;for(std::size_t j=0;j<targets.size();++j){auto x=i/stride[j]%(targets[j]+1);next+=std::min<std::size_t>(targets[j]-x,p.gain[j])*stride[j];}dp[next]=std::min(dp[next],dp[i]+p.cost);}}\n\
    \    return dp.back()==inf?std::nullopt:std::optional<U>(dp.back());\n}\n} //\
    \ namespace eez::daily\n"
  code: "#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/CappedUpgradeStaffing.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/CappedUpgradeStaffing.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <optional>\n#include <span>\n#include <stdexcept>\n#include <vector>\n\
    \nnamespace eez::daily {\nstruct UpgradePlan{std::uint32_t cost;std::vector<std::uint32_t>\
    \ gain;};\ninline std::optional<std::uint64_t> capped_upgrade_staffing(std::span<const\
    \ unsigned> targets,std::span<const UpgradePlan> plans,std::size_t state_limit=2000000){\n\
    \    if(targets.empty()||targets.size()>5||!state_limit)throw std::invalid_argument(\"\
    dimension 1..5, positive state limit\");\n    if(plans.size()>std::numeric_limits<std::uint32_t>::max())throw\
    \ std::length_error(\"plan count\");\n    std::vector<std::size_t> stride;std::size_t\
    \ s=1;for(auto t:targets){if(t>1000)throw std::invalid_argument(\"target <=1000\"\
    );if(s>state_limit/(t+1))throw std::length_error(\"state limit\");stride.push_back(s);s*=t+1;}\n\
    \    using U=std::uint64_t;constexpr auto inf=std::numeric_limits<U>::max();std::vector<U>\
    \ dp(s,inf);dp[0]=0;\n    for(auto const&p:plans){if(p.gain.size()!=targets.size())throw\
    \ std::invalid_argument(\"gain dimension\");\n        for(std::size_t i=s;i-->0;)if(dp[i]!=inf){auto\
    \ next=i;for(std::size_t j=0;j<targets.size();++j){auto x=i/stride[j]%(targets[j]+1);next+=std::min<std::size_t>(targets[j]-x,p.gain[j])*stride[j];}dp[next]=std::min(dp[next],dp[i]+p.cost);}}\n\
    \    return dp.back()==inf?std::nullopt:std::optional<U>(dp.back());\n}\n} //\
    \ namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/CappedUpgradeStaffing.hpp
  requiredBy:
  - tests/multiset_expansion_15_samples.cpp
  - tests/multiset_expansion_15.cpp
  timestamp: '2026-12-27 17:15:56+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/CappedUpgradeStaffing.hpp
layout: document
title: "\u5404\u65BD\u7B56\u3092\u4E00\u56DE\u307E\u3067\u9078\u3073\u3001\u8907\u6570\
  \u306E\u80FD\u529B\u304C\u5168\u3066\u76EE\u6A19\u306B\u5C4A\u304F\u8CBB\u7528\u3092\
  \u6700\u5C0F\u5316\u3059\u308B"
---

各施策には費用と非負の能力増分がある。各能力の初期値は0。全能力について指定された下限を同時に満たす。 必要な最小費用を求める（不可能なら解なし）。

## API

`capped_upgrade_staffing(targets,plans,state_limit=2000000)`。次元は1..5、それぞれの下限は0..1000。施策は `UpgradePlan{cost,gain}`。状態数 $\prod(1+t_i)$ が上限を超えれば例外。

~~~cpp
#include "daily/algorithm/CappedUpgradeStaffing.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<unsigned> t{2,3}; std::vector<UpgradePlan> p{ {4,{2,1}},{3,{0,2}},{9,{2,3}} }; assert(capped_upgrade_staffing(t,p)==7);
}
~~~

## 正当性と計算量

能力は目標以上の区別をなくし、目標で切り詰めたベクトルを状態にする。各施策を使わない・使う場合の小さい方へ緩和する。混合基数表現で状態番号は増える方向にしか動かず、降順更新で同一施策を再利用しない。

施策数 $N$、次元 $D$、状態数 $S$ に対して時間 $O(NDS)$、空間 $O(S+D)$。
