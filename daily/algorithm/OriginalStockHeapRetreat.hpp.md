---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transforms/range_07.cpp
    title: tests/sequence_transforms/range_07.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/OriginalStockHeapRetreat.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/OriginalStockHeapRetreat.hpp
  bundledCode: "#line 2 \"daily/algorithm/OriginalStockHeapRetreat.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/OriginalStockHeapRetreat.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <optional>\n\
    #include <span>\n#include <vector>\n\nnamespace eez::daily {\nstruct OriginalHeapRetreat{std::int64_t\
    \ floor;std::vector<int> sends;};\n// In ORIGINAL index order, give 3 stones for\
    \ sending 1 one step left and 2 two steps left.\n// Received stones cannot be\
    \ re-sent: x[i] <= floor(p[i]/3).\ninline std::optional<OriginalHeapRetreat> original_stock_heap_retreat(std::span<const\
    \ int> p){\n    if(p.empty())return std::nullopt;\n    for(int x:p)if(x<0)return\
    \ std::nullopt;\n    auto try_goal=[&](std::int64_t goal,std::vector<int>& send){\n\
    \        send.assign(p.size(),0);std::int64_t near=0,far=0;\n        for(auto\
    \ j=p.size();j>0;){\n            --j;const auto have=p[j]+near+2*far;if(have<goal)return\
    \ false;\n            const int c=j>=2?int(std::min<std::int64_t>(p[j]/3,(have-goal)/3)):0;\n\
    \            send[j]=c;far=near;near=c;\n        }return true;\n    };\n    std::int64_t\
    \ lo=0,hi=*std::max_element(p.begin(),p.end());std::vector<int> send;\n    while(lo<hi){const\
    \ auto mid=lo+(hi-lo+1)/2;if(try_goal(mid,send))lo=mid;else hi=mid-1;}\n    try_goal(lo,send);return\
    \ OriginalHeapRetreat{lo,send};\n}\n}  // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/OriginalStockHeapRetreat.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/OriginalStockHeapRetreat.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <optional>\n\
    #include <span>\n#include <vector>\n\nnamespace eez::daily {\nstruct OriginalHeapRetreat{std::int64_t\
    \ floor;std::vector<int> sends;};\n// In ORIGINAL index order, give 3 stones for\
    \ sending 1 one step left and 2 two steps left.\n// Received stones cannot be\
    \ re-sent: x[i] <= floor(p[i]/3).\ninline std::optional<OriginalHeapRetreat> original_stock_heap_retreat(std::span<const\
    \ int> p){\n    if(p.empty())return std::nullopt;\n    for(int x:p)if(x<0)return\
    \ std::nullopt;\n    auto try_goal=[&](std::int64_t goal,std::vector<int>& send){\n\
    \        send.assign(p.size(),0);std::int64_t near=0,far=0;\n        for(auto\
    \ j=p.size();j>0;){\n            --j;const auto have=p[j]+near+2*far;if(have<goal)return\
    \ false;\n            const int c=j>=2?int(std::min<std::int64_t>(p[j]/3,(have-goal)/3)):0;\n\
    \            send[j]=c;far=near;near=c;\n        }return true;\n    };\n    std::int64_t\
    \ lo=0,hi=*std::max_element(p.begin(),p.end());std::vector<int> send;\n    while(lo<hi){const\
    \ auto mid=lo+(hi-lo+1)/2;if(try_goal(mid,send))lo=mid;else hi=mid-1;}\n    try_goal(lo,send);return\
    \ OriginalHeapRetreat{lo,send};\n}\n}  // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/OriginalStockHeapRetreat.hpp
  requiredBy:
  - tests/sequence_transforms/range_07.cpp
  timestamp: '2026-12-25 02:30:54+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/OriginalStockHeapRetreat.hpp
layout: document
title: "\u5404 i \u306E\u521D\u671F\u91CF3\u3092 i\u22121 \u306B1\u3001i\u22122 \u306B\
  2\u79FB\u3059\u64CD\u4F5C\u306B\u3088\u308B\u6700\u5C0F\u5024\u6700\u5927\u5316"
---

非負整数列の位置 i の初期量のうち3を消費し、位置 i−1 に1、i−2 に2を加える。各点の初期量の使用上限を守り、最終列の最小値を最大化する。 最大下限と各山の三個組送出数。

## API

`eez::daily::original_stock_heap_retreat(p)`

右から後で受け取った石は再送不可。空列・負の入力は std::nullopt。左から順に出力回数を実行すればよい。

**計算量：** 最大山サイズ $V$ として $O(N\log(V+2))$ 時間、$O(N)$ 空間。

## 使用例

~~~cpp
#include "daily/algorithm/OriginalStockHeapRetreat.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<int> p{0,0,9};
    auto a=original_stock_heap_retreat(p);
    assert(a && a->floor==2 && a->sends[2]==2);
}
~~~

## 成立する理由

目標下限 h を固定し、右から判定する。位置 i の右側は確定し、以後その値は左から回復できない。元の石の三個組と h を維持できる余りの小さい方まで送り切れば左側の供給は最大になり、可能性を失わない。この単調判定を二分探索する。
