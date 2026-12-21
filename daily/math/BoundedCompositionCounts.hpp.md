---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/daily_lp_and_euclid.cpp
    title: tests/daily_lp_and_euclid.cpp
  - icon: ':warning:'
    path: verify/custom/atcoder-dp-m.cpp
    title: verify/custom/atcoder-dp-m.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/math/BoundedCompositionCounts.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/math/BoundedCompositionCounts.hpp
  bundledCode: "#line 2 \"daily/math/BoundedCompositionCounts.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/math/BoundedCompositionCounts.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <limits>\n#include <span>\n\
    #include <stdexcept>\n#include <utility>\n#include <vector>\n\nnamespace eez::daily\
    \ {\n\n// Coefficient s is the number of tuples with sum s and lower[i]<=x[i]<=upper[i].\n\
    template<class T>\nstd::vector<T> bounded_composition_counts(\n    std::span<const\
    \ std::pair<std::size_t,std::size_t>> ranges,std::size_t max_sum) {\n    if(max_sum==std::numeric_limits<std::size_t>::max())\
    \ throw std::length_error(\"composition table too long\");\n    std::size_t base=0;\n\
    \    bool empty=false;\n    for(const auto& [l,r]:ranges) {\n        if(l>r) throw\
    \ std::invalid_argument(\"reversed composition range\");\n        if(!empty &&\
    \ l>max_sum-base) empty=true;\n        if(!empty) base+=l;\n    }\n    std::vector<T>\
    \ answer(max_sum+1,T{0});\n    if(empty) return answer;\n    const auto cap=max_sum-base;\n\
    \    std::vector<T> a(cap+1,T{0}),b(cap+1,T{0});\n    a[0]=T{1};\n    auto hi=std::size_t{0};\n\
    \    for(const auto& [l,r]:ranges) {\n        const auto width=std::min(r-l,cap-hi),next=hi+width;\n\
    \        const auto limit=std::min(r-l,cap);\n        T sum{0};\n        for(std::size_t\
    \ s=0;s<=next;++s) {\n            if(s<=hi) sum=sum+a[s];\n            if(s>limit\
    \ && s-limit-1<=hi) sum=sum-a[s-limit-1];\n            b[s]=sum;\n        }\n\
    \        a.swap(b);\n        hi=next;\n    }\n    for(std::size_t s=0;s<=hi;++s)\
    \ answer[base+s]=std::move(a[s]);\n    return answer;\n}\n}  // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/math/BoundedCompositionCounts.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/math/BoundedCompositionCounts.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <limits>\n#include <span>\n\
    #include <stdexcept>\n#include <utility>\n#include <vector>\n\nnamespace eez::daily\
    \ {\n\n// Coefficient s is the number of tuples with sum s and lower[i]<=x[i]<=upper[i].\n\
    template<class T>\nstd::vector<T> bounded_composition_counts(\n    std::span<const\
    \ std::pair<std::size_t,std::size_t>> ranges,std::size_t max_sum) {\n    if(max_sum==std::numeric_limits<std::size_t>::max())\
    \ throw std::length_error(\"composition table too long\");\n    std::size_t base=0;\n\
    \    bool empty=false;\n    for(const auto& [l,r]:ranges) {\n        if(l>r) throw\
    \ std::invalid_argument(\"reversed composition range\");\n        if(!empty &&\
    \ l>max_sum-base) empty=true;\n        if(!empty) base+=l;\n    }\n    std::vector<T>\
    \ answer(max_sum+1,T{0});\n    if(empty) return answer;\n    const auto cap=max_sum-base;\n\
    \    std::vector<T> a(cap+1,T{0}),b(cap+1,T{0});\n    a[0]=T{1};\n    auto hi=std::size_t{0};\n\
    \    for(const auto& [l,r]:ranges) {\n        const auto width=std::min(r-l,cap-hi),next=hi+width;\n\
    \        const auto limit=std::min(r-l,cap);\n        T sum{0};\n        for(std::size_t\
    \ s=0;s<=next;++s) {\n            if(s<=hi) sum=sum+a[s];\n            if(s>limit\
    \ && s-limit-1<=hi) sum=sum-a[s-limit-1];\n            b[s]=sum;\n        }\n\
    \        a.swap(b);\n        hi=next;\n    }\n    for(std::size_t s=0;s<=hi;++s)\
    \ answer[base+s]=std::move(a[s]);\n    return answer;\n}\n}  // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/math/BoundedCompositionCounts.hpp
  requiredBy:
  - verify/custom/atcoder-dp-m.cpp
  - tests/daily_lp_and_euclid.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/math/BoundedCompositionCounts.hpp
layout: document
title: "\u4E0A\u4E0B\u9650\u4ED8\u304D\u6574\u6570\u5217\u306E\u548C\u3054\u3068\u306E\
  \u500B\u6570"
---

## 問題

各変数の整数区間 \([l_i,r_i]\) と上限 \(S\) が与えられる。各 \(s=0,\ldots,S\) について \(\sum_i x_i=s\) となる変数列を数える。

## API

`bounded_composition_counts<T>(ranges,max_sum)`

区間は `span<const pair<size_t,size_t>>` で渡す非負整数の閉区間。$l_i>r_i$ なら `std::invalid_argument`。
`max_sum == SIZE_MAX` なら `std::length_error`。全下限の和が $S$ を超える場合は、長さ $S+1$ のゼロ配列を返す。戻り値の添字 \(s\) が和 \(s\) の通り数。
係数型には0と1、加算・減算が必要であり、法は素数でなくてよい。中間値や答えが固定幅整数の範囲を越えない型を選ぶ。
変数がない場合は和 0 のみ 1 通り。\(N\) は変数数。

## 計算量

$N,S>0$ で時間 $O(NS)$、領域 $O(S)$。下限の和が $S$ を超えるときは検査と結果の初期化だけで $O(N+S)$ 時間。
$N=0$ なら結果配列を作るだけ、$S=0$ なら区間の走査だけなので、どちらかが0のときは $O(N+S)$ 時間（両方0なら定数）。

## 使用例

~~~cpp
#include "daily/math/BoundedCompositionCounts.hpp"
#include <cassert>
#include <cmath>
#include <vector>
int main() {
    const std::vector<std::pair<std::size_t,std::size_t>> ranges{ {1,2},{0,2} };
    const auto count=eez::daily::bounded_composition_counts<long long>(ranges,4);
    assert(count==std::vector<long long>({0,1,2,2,1}));
}
~~~

[AtCoder Educational DP Contest M: Candies](https://atcoder.jp/contests/dp/tasks/dp_m) はすべての下限を 0 にした例。
