---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/multiset_expansion_03.cpp
    title: tests/multiset_expansion_03.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/LossyLiquidLeveling.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/LossyLiquidLeveling.hpp
  bundledCode: "#line 2 \"daily/algorithm/LossyLiquidLeveling.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/LossyLiquidLeveling.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <numeric>\n#include <span>\n#include <stdexcept>\n#include <utility>\n\
    #include <vector>\n\nnamespace eez::daily {\ninline std::pair<std::uint64_t,std::uint64_t>\
    \ max_equal_liquid(std::span<const std::uint32_t> volumes,std::uint32_t retained_percent){\n\
    \    using U=std::uint64_t;constexpr U lim=std::numeric_limits<U>::max()/100;\n\
    \    if(volumes.empty()||retained_percent>100)throw std::invalid_argument(\"liquid\
    \ inputs\");\n    if(!retained_percent)return {*std::min_element(volumes.begin(),volumes.end()),1};\n\
    \    if(volumes.size()>lim)throw std::length_error(\"container count\");\n   \
    \ U sum=0;for(auto v:volumes){if(v>lim-sum)throw std::overflow_error(\"liquid\
    \ total\");sum+=v;}\n    std::vector<std::uint32_t> a(volumes.begin(),volumes.end());std::sort(a.begin(),a.end());U\
    \ low=0;\n    for(std::size_t i=0;;++i){\n        U num=100*low+retained_percent*(sum-low),den=100*U(i)+U(retained_percent)*(a.size()-i),q=num/den,r=num%den;\n\
    \        if((i==0 || a[i-1]<=q) && (i==a.size() || q<a[i] || (q==a[i] && !r))){U\
    \ g=std::gcd(num,den);return {num/g,den/g};}\n        low+=a[i];\n    }\n}\n}\
    \ // namespace eez::daily\n"
  code: "#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/LossyLiquidLeveling.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/LossyLiquidLeveling.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <numeric>\n#include <span>\n#include <stdexcept>\n#include <utility>\n\
    #include <vector>\n\nnamespace eez::daily {\ninline std::pair<std::uint64_t,std::uint64_t>\
    \ max_equal_liquid(std::span<const std::uint32_t> volumes,std::uint32_t retained_percent){\n\
    \    using U=std::uint64_t;constexpr U lim=std::numeric_limits<U>::max()/100;\n\
    \    if(volumes.empty()||retained_percent>100)throw std::invalid_argument(\"liquid\
    \ inputs\");\n    if(!retained_percent)return {*std::min_element(volumes.begin(),volumes.end()),1};\n\
    \    if(volumes.size()>lim)throw std::length_error(\"container count\");\n   \
    \ U sum=0;for(auto v:volumes){if(v>lim-sum)throw std::overflow_error(\"liquid\
    \ total\");sum+=v;}\n    std::vector<std::uint32_t> a(volumes.begin(),volumes.end());std::sort(a.begin(),a.end());U\
    \ low=0;\n    for(std::size_t i=0;;++i){\n        U num=100*low+retained_percent*(sum-low),den=100*U(i)+U(retained_percent)*(a.size()-i),q=num/den,r=num%den;\n\
    \        if((i==0 || a[i-1]<=q) && (i==a.size() || q<a[i] || (q==a[i] && !r))){U\
    \ g=std::gcd(num,den);return {num/g,den/g};}\n        low+=a[i];\n    }\n}\n}\
    \ // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/LossyLiquidLeveling.hpp
  requiredBy:
  - tests/multiset_expansion_03.cpp
  timestamp: '2026-12-27 02:22:33+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/LossyLiquidLeveling.hpp
layout: document
title: "\u640D\u5931\u4ED8\u304D\u8981\u7D20\u9593\u79FB\u9001\u306B\u3088\u308B\u6700\
  \u5927\u5171\u901A\u5024\u306E\u53B3\u5BC6\u8A08\u7B97"
---

各容器の液量と移送時に届く割合 $p/100$ が与えられる。量は実数単位で分けられる。 すべての容器を同じ液量にできる最大値を既約分数として求める。

## API

`max_equal_liquid(volumes,retained_percent)` は `(numerator,denominator)`。保持率は 0..100、入力は非空・非負32ビット。液量総和・個数の100倍は64ビット以内。

~~~cpp
#include "daily/algorithm/LossyLiquidLeveling.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<std::uint32_t> a{0,10}; auto [p,q]=max_equal_liquid(a,50); assert(p==10 && q==3);
}
~~~

## 正当性と計算量

目標 $t$ が可能であるには、不足の合計が余剰の合計の $p/100$ 以下でなければならない。最大値では等号となり、余剰を不足へ直接送れば達成できる。整列後、低い側 $i$ 個と高い側 $N-i$ 個を仮定すると $t=(100S_L+pS_H)/(100i+p(N-i))$。この値が境界の両側の間なら仮定と一致する。保持率 0 の解は初期最小量。

時間 $O(N\log N)$、空間 $O(N)$。
