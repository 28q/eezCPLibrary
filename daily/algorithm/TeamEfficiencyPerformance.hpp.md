---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/multiset_expansion_01.cpp
    title: tests/multiset_expansion_01.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/TeamEfficiencyPerformance.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/TeamEfficiencyPerformance.hpp
  bundledCode: "#line 2 \"daily/algorithm/TeamEfficiencyPerformance.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/TeamEfficiencyPerformance.hpp.html\n\
    #include <algorithm>\n#include <cstdint>\n#include <functional>\n#include <limits>\n\
    #include <queue>\n#include <span>\n#include <stdexcept>\n#include <vector>\n\n\
    namespace eez::daily {\nstruct PerformanceWorker { std::uint32_t speed,efficiency;\
    \ };\ninline std::uint64_t maximum_team_performance(std::span<const PerformanceWorker>\
    \ workers,std::uint32_t k) {\n    if (!k) return 0;\n    if (workers.size()>std::numeric_limits<std::uint32_t>::max())\
    \ throw std::length_error(\"too many workers\");\n    std::vector<PerformanceWorker>\
    \ v(workers.begin(),workers.end());\n    std::sort(v.begin(),v.end(),[](auto a,auto\
    \ b){return a.efficiency>b.efficiency;});\n    using U=std::uint64_t;\n    std::priority_queue<std::uint32_t,std::vector<std::uint32_t>,std::greater<>>\
    \ best;\n    U sum=0,ans=0;\n    for(auto [s,e]:v){\n        best.push(s); sum+=s;\n\
    \        if(best.size()>k){sum-=best.top();best.pop();}\n        if(e && sum>std::numeric_limits<U>::max()/e)\
    \ throw std::overflow_error(\"team performance\");\n        ans=std::max(ans,sum*e);\n\
    \    }\n    return ans;\n}\n} // namespace eez::daily\n"
  code: "#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/TeamEfficiencyPerformance.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/TeamEfficiencyPerformance.hpp.html\n\
    #include <algorithm>\n#include <cstdint>\n#include <functional>\n#include <limits>\n\
    #include <queue>\n#include <span>\n#include <stdexcept>\n#include <vector>\n\n\
    namespace eez::daily {\nstruct PerformanceWorker { std::uint32_t speed,efficiency;\
    \ };\ninline std::uint64_t maximum_team_performance(std::span<const PerformanceWorker>\
    \ workers,std::uint32_t k) {\n    if (!k) return 0;\n    if (workers.size()>std::numeric_limits<std::uint32_t>::max())\
    \ throw std::length_error(\"too many workers\");\n    std::vector<PerformanceWorker>\
    \ v(workers.begin(),workers.end());\n    std::sort(v.begin(),v.end(),[](auto a,auto\
    \ b){return a.efficiency>b.efficiency;});\n    using U=std::uint64_t;\n    std::priority_queue<std::uint32_t,std::vector<std::uint32_t>,std::greater<>>\
    \ best;\n    U sum=0,ans=0;\n    for(auto [s,e]:v){\n        best.push(s); sum+=s;\n\
    \        if(best.size()>k){sum-=best.top();best.pop();}\n        if(e && sum>std::numeric_limits<U>::max()/e)\
    \ throw std::overflow_error(\"team performance\");\n        ans=std::max(ans,sum*e);\n\
    \    }\n    return ans;\n}\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/TeamEfficiencyPerformance.hpp
  requiredBy:
  - tests/multiset_expansion_01.cpp
  timestamp: '2026-12-27 02:01:43+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/TeamEfficiencyPerformance.hpp
layout: document
title: "K \u8981\u7D20\u4EE5\u4E0B\u306E\u9078\u629E\u3067\u7DCF\u548C\u3068\u6700\
  \u5C0F\u5024\u306E\u7A4D\u3092\u6700\u5927\u5316"
---

各要素は値 $s_i,e_i$ を持つ。空でない選択集合について $s_i$ の総和と $e_i$ の最小値の積で評価する。 高々 $K$ 要素を選んだときの最大評価値を求める。

## API

`maximum_team_performance(workers,k)`。各 `PerformanceWorker{speed,efficiency}` は非負32ビット。空チームの評価は 0。値は法を取る前の整数で、真の最大値が `uint64_t` を超えれば `overflow_error`。人数は32ビット範囲内。

~~~cpp
#include "daily/algorithm/TeamEfficiencyPerformance.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<PerformanceWorker> v{ {2,5}, {10,4}, {3,3}, {1,9}, {5,7}, {8,2} };
    assert(maximum_team_performance(v,2)==60);
}
~~~

## 正当性と計算量

効率の降順に候補を追加し、これまでの最大 $K$ 個の速度の合計を保持する。現在効率を掛けた値は、その速度集合の真の評価以下。最適集合の最低効率に達した時点では、最適集合以上の速度総和が利用可能なので、全候補の最大値は真の最適値に一致する。

人数 $N$ に対して時間 $O(N\log N)$、追加空間 $O(N)$。
