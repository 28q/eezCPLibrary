---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/multiset_expansion_17.cpp
    title: tests/multiset_expansion_17.cpp
  - icon: ':warning:'
    path: tests/multiset_expansion_17_samples.cpp
    title: tests/multiset_expansion_17_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/TimeDecayingEnergyStones.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/TimeDecayingEnergyStones.hpp
  bundledCode: "#line 2 \"daily/algorithm/TimeDecayingEnergyStones.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/TimeDecayingEnergyStones.hpp.html\n\
    #include <algorithm>\n#include <cstdint>\n#include <stdexcept>\n#include <vector>\n\
    \nnamespace eez::daily {\nstruct DecayingStone{std::uint32_t duration,reward,loss;};\n\
    inline std::uint64_t time_decaying_energy_stones(std::vector<DecayingStone>a){\n\
    \    using U=std::uint64_t;unsigned total=0;for(auto x:a){if(!x.duration)throw\
    \ std::invalid_argument(\"positive duration\");if(x.duration>1000000-total)throw\
    \ std::length_error(\"total time\");total+=x.duration;}\n    std::sort(a.begin(),a.end(),[](auto\
    \ x,auto y){return U(x.duration)*y.loss<U(y.duration)*x.loss;});std::vector<U>\
    \ dp(total+1);unsigned reach=0;\n    for(auto x:a){for(unsigned t=reach+1;t-->0;){auto\
    \ gone=U(t)*x.loss;auto gain=gone>=x.reward?0:x.reward-gone;dp[t+x.duration]=std::max(dp[t+x.duration],dp[t]+gain);}reach+=x.duration;}\n\
    \    return *std::max_element(dp.begin(),dp.end());\n}\n} // namespace eez::daily\n"
  code: "#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/TimeDecayingEnergyStones.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/TimeDecayingEnergyStones.hpp.html\n\
    #include <algorithm>\n#include <cstdint>\n#include <stdexcept>\n#include <vector>\n\
    \nnamespace eez::daily {\nstruct DecayingStone{std::uint32_t duration,reward,loss;};\n\
    inline std::uint64_t time_decaying_energy_stones(std::vector<DecayingStone>a){\n\
    \    using U=std::uint64_t;unsigned total=0;for(auto x:a){if(!x.duration)throw\
    \ std::invalid_argument(\"positive duration\");if(x.duration>1000000-total)throw\
    \ std::length_error(\"total time\");total+=x.duration;}\n    std::sort(a.begin(),a.end(),[](auto\
    \ x,auto y){return U(x.duration)*y.loss<U(y.duration)*x.loss;});std::vector<U>\
    \ dp(total+1);unsigned reach=0;\n    for(auto x:a){for(unsigned t=reach+1;t-->0;){auto\
    \ gone=U(t)*x.loss;auto gain=gone>=x.reward?0:x.reward-gone;dp[t+x.duration]=std::max(dp[t+x.duration],dp[t]+gain);}reach+=x.duration;}\n\
    \    return *std::max_element(dp.begin(),dp.end());\n}\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/TimeDecayingEnergyStones.hpp
  requiredBy:
  - tests/multiset_expansion_17_samples.cpp
  - tests/multiset_expansion_17.cpp
  timestamp: '2026-12-27 17:38:39+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/TimeDecayingEnergyStones.hpp
layout: document
title: "\u958B\u59CB\u6642\u523B\u306B\u6BD4\u4F8B\u3057\u3066\u6E1B\u308B\u8A55\u4FA1\
  \u5024\u3092\u6700\u5927\u5316\u3059\u308B\u30BF\u30B9\u30AF\u9078\u629E\u3068\u9806\
  \u5E8F"
---

各石には使用にかかる時間、時刻0での得点、単位時間あたりの落ち幅がある。得点は使用開始時に決まり、負にはならない。一度に一つだけ使える。 一部を好きな順に使って得る最大得点を返す。

## API

`time_decaying_energy_stones(stones)`、各 `DecayingStone{duration,reward,loss}` は非負32ビットで durationは正。全所要時間合計100万以下。

~~~cpp
#include "daily/algorithm/TimeDecayingEnergyStones.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<DecayingStone>a{ {2,10,3},{1,8,5} }; assert(time_decaying_energy_stones(a)==15);
}
~~~

## 正当性と計算量

得点0の石を使う必要はない。二石 $i,j$ の未切捨て得点和では順序 $i,j$ の方が有利になる条件は $s_i l_j\le s_j l_i$。逆転を交換した際、得点が0未満になる項は0へ切り上げるだけなので、正の得点を得る最適な選び方の価値は下がらない。比の順に整列後、使用時間を状態として採用・非採用を選ぶ。

合計所要時間 $T$、石数 $N$ に対し時間 $O(N\log N+NT)$、空間 $O(N+T)$。
