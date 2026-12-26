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
    - https://28q.github.io/eezCPLibrary/daily/algorithm/CopyOrDecrementSum.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/CopyOrDecrementSum.hpp
  bundledCode: "#line 2 \"daily/algorithm/CopyOrDecrementSum.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/CopyOrDecrementSum.hpp.html\n\
    #include <algorithm>\n#include <cstdint>\n#include <limits>\n#include <span>\n\
    #include <stdexcept>\n#include <vector>\n\nnamespace eez::daily {\ninline std::uint64_t\
    \ minimum_copy_decrement_sum(std::span<const std::uint32_t> values,std::uint64_t\
    \ ceiling){\n    if(values.size()>std::numeric_limits<std::uint32_t>::max())throw\
    \ std::length_error(\"too many values\");\n    std::vector<std::uint32_t> a(values.begin(),values.end());std::uint64_t\
    \ sum=0;\n    for(auto x:a)sum+=x;\n    if(sum<=ceiling)return 0;\n    std::sort(a.begin(),a.end());\n\
    \    std::uint64_t best=sum-ceiling,base=sum;\n    for(std::size_t j=1;j<a.size();++j){\n\
    \        base-=a[a.size()-j]-a.front();\n        const auto gap=base>ceiling?base-ceiling:0,\
    \ count=std::uint64_t(j)+1;\n        best=std::min(best,j+gap/count+(gap%count!=0));\n\
    \    }\n    return best;\n}\n} // namespace eez::daily\n"
  code: "#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/CopyOrDecrementSum.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/CopyOrDecrementSum.hpp.html\n\
    #include <algorithm>\n#include <cstdint>\n#include <limits>\n#include <span>\n\
    #include <stdexcept>\n#include <vector>\n\nnamespace eez::daily {\ninline std::uint64_t\
    \ minimum_copy_decrement_sum(std::span<const std::uint32_t> values,std::uint64_t\
    \ ceiling){\n    if(values.size()>std::numeric_limits<std::uint32_t>::max())throw\
    \ std::length_error(\"too many values\");\n    std::vector<std::uint32_t> a(values.begin(),values.end());std::uint64_t\
    \ sum=0;\n    for(auto x:a)sum+=x;\n    if(sum<=ceiling)return 0;\n    std::sort(a.begin(),a.end());\n\
    \    std::uint64_t best=sum-ceiling,base=sum;\n    for(std::size_t j=1;j<a.size();++j){\n\
    \        base-=a[a.size()-j]-a.front();\n        const auto gap=base>ceiling?base-ceiling:0,\
    \ count=std::uint64_t(j)+1;\n        best=std::min(best,j+gap/count+(gap%count!=0));\n\
    \    }\n    return best;\n}\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/CopyOrDecrementSum.hpp
  requiredBy:
  - tests/multiset_expansion_02.cpp
  timestamp: '2026-12-27 02:22:33+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/CopyOrDecrementSum.hpp
layout: document
title: "\u4E00\u70B9\u3092\u6E1B\u3089\u3059\u304B\u65E2\u5B58\u5024\u3092\u30B3\u30D4\
  \u30FC\u3057\u3066\u7DCF\u548C\u3092\u4E0A\u9650\u4EE5\u4E0B\u306B\u3059\u308B"
---

一手で一点を 1 減らすか、その値を別要素の現在値に置き換える。初期値は非負だが操作後の値に下限はない。 総和を指定上限以下にする最少手数を求める。

## API

`minimum_copy_decrement_sum(values, ceiling)` は64ビット手数を返す。空列または達成済みなら 0。個数・各値は32ビット、上限は非負64ビット。

~~~cpp
#include "daily/algorithm/CopyOrDecrementSum.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<std::uint32_t> a{8,8,8};
    assert(minimum_copy_decrement_sum(a,7)==8);
}
~~~

## 正当性と計算量

コピーされた位置が異なる $j$ 個、減算が $d$ 回の手順を考える。各点の祖先値は初期最小以上。減算一回の影響は、その子孫（元位置とコピー先）高々 $j+1$ 個にしか残らない。最小の初期値をコピーし、初期の大きい方から $j$ 点を置換すればコピーによる減少を最大化できる。最小点を先に $d$ 回下げてその $j$ 点に配れば減算効果も上限 $(j+1)d$ に達する。$N-1$ 個を超える異なるコピー先は全位置を更新するが、最小元点を下げて残りに配る構成以上にはならない。

長さ $N$ に対して時間 $O(N\log N)$、追加空間 $O(N)$。
