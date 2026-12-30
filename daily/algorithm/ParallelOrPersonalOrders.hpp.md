---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/multiset_expansion_02.cpp
    title: tests/multiset_expansion_02.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/ParallelOrPersonalOrders.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ParallelOrPersonalOrders.hpp
  bundledCode: "#line 2 \"daily/algorithm/ParallelOrPersonalOrders.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/ParallelOrPersonalOrders.hpp.html\n\
    #include <algorithm>\n#include <cstdint>\n#include <limits>\n#include <span>\n\
    #include <stdexcept>\n#include <vector>\n\nnamespace eez::daily {\nstruct FulfillmentTime\
    \ { std::uint32_t parallel,personal; };\ninline std::uint64_t minimum_parallel_personal_time(std::span<const\
    \ FulfillmentTime> orders){\n    if(orders.size()>std::numeric_limits<std::uint32_t>::max())throw\
    \ std::length_error(\"too many orders\");\n    std::vector<FulfillmentTime> v(orders.begin(),orders.end());std::uint64_t\
    \ work=0;\n    for(auto x:v)work+=x.personal;\n    std::sort(v.begin(),v.end(),[](auto\
    \ x,auto y){return x.parallel<y.parallel;});\n    auto best=work;\n    for(auto\
    \ [p,t]:v){work-=t;best=std::min(best,std::max<std::uint64_t>(p,work));}return\
    \ best;\n}\n} // namespace eez::daily\n"
  code: "#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ParallelOrPersonalOrders.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/ParallelOrPersonalOrders.hpp.html\n\
    #include <algorithm>\n#include <cstdint>\n#include <limits>\n#include <span>\n\
    #include <stdexcept>\n#include <vector>\n\nnamespace eez::daily {\nstruct FulfillmentTime\
    \ { std::uint32_t parallel,personal; };\ninline std::uint64_t minimum_parallel_personal_time(std::span<const\
    \ FulfillmentTime> orders){\n    if(orders.size()>std::numeric_limits<std::uint32_t>::max())throw\
    \ std::length_error(\"too many orders\");\n    std::vector<FulfillmentTime> v(orders.begin(),orders.end());std::uint64_t\
    \ work=0;\n    for(auto x:v)work+=x.personal;\n    std::sort(v.begin(),v.end(),[](auto\
    \ x,auto y){return x.parallel<y.parallel;});\n    auto best=work;\n    for(auto\
    \ [p,t]:v){work-=t;best=std::min(best,std::max<std::uint64_t>(p,work));}return\
    \ best;\n}\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/ParallelOrPersonalOrders.hpp
  requiredBy:
  - tests/multiset_expansion_02.cpp
  timestamp: '2026-12-27 02:22:33+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/ParallelOrPersonalOrders.hpp
layout: document
title: "\u4E26\u5217\u51E6\u7406\u3068\u76F4\u5217\u51E6\u7406\u3092\u9078\u3079\u308B\
  \u30BF\u30B9\u30AF\u306E\u6700\u77ED\u5B8C\u4E86\u6642\u523B"
---

タスク $i$ について並列処理なら時間 $a_i$、共有の直列処理器なら時間 $b_i$ がかかる。並列処理は同時に開始でき、直列処理とも同時進行できる。 全タスクの最短完了時刻を求める。

## API

`minimum_parallel_personal_time(orders)`。各 `FulfillmentTime` は `{並行時間,個人時間}` の非負32ビット対。空でもよい。件数は32ビット以内、返り値は64ビット。

~~~cpp
#include "daily/algorithm/ParallelOrPersonalOrders.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<FulfillmentTime> a{ {3,10}, {8,2}, {9,2} };
    assert(minimum_parallel_personal_time(a)==4);
}
~~~

## 正当性と計算量

配送の最大時間を固定したら、それ以下の全品を配送に回しても最大配送時間は増えず、逐次分のみ減る。よって $a_i$ 昇順の接頭辞を配送、残りを個人受取とする分け方に最適解がある。

品数 $N$ に対して時間 $O(N\log N)$、追加空間 $O(N)$。
