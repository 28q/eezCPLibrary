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
    - https://28q.github.io/eezCPLibrary/daily/algorithm/ImageGroupMedianPrize.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ImageGroupMedianPrize.hpp
  bundledCode: "#line 2 \"daily/algorithm/ImageGroupMedianPrize.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/ImageGroupMedianPrize.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <optional>\n\
    #include <stdexcept>\n#include <vector>\n\nnamespace eez::daily {\ninline std::optional<std::int64_t>\
    \ image_group_median_prize(std::vector<std::int32_t>a,std::size_t m){\n    if(a.size()>1000000)throw\
    \ std::length_error(\"image count\");\n    if(!m)return a.empty()?std::optional<std::int64_t>(0):std::nullopt;\n\
    \    if(m>a.size())return std::nullopt;\n    std::sort(a.begin(),a.end());auto\
    \ n=a.size()-m+1;std::int64_t s=std::int64_t(a[(n-1)/2])+a[n/2];\n    for(auto\
    \ i=n;i<a.size();++i)s+=2*std::int64_t(a[i]);\n    return s;\n}\n} // namespace\
    \ eez::daily\n"
  code: "#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ImageGroupMedianPrize.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/ImageGroupMedianPrize.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <optional>\n\
    #include <stdexcept>\n#include <vector>\n\nnamespace eez::daily {\ninline std::optional<std::int64_t>\
    \ image_group_median_prize(std::vector<std::int32_t>a,std::size_t m){\n    if(a.size()>1000000)throw\
    \ std::length_error(\"image count\");\n    if(!m)return a.empty()?std::optional<std::int64_t>(0):std::nullopt;\n\
    \    if(m>a.size())return std::nullopt;\n    std::sort(a.begin(),a.end());auto\
    \ n=a.size()-m+1;std::int64_t s=std::int64_t(a[(n-1)/2])+a[n/2];\n    for(auto\
    \ i=n;i<a.size();++i)s+=2*std::int64_t(a[i]);\n    return s;\n}\n} // namespace\
    \ eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/ImageGroupMedianPrize.hpp
  requiredBy:
  - tests/multiset_expansion_17_samples.cpp
  - tests/multiset_expansion_17.cpp
  timestamp: '2026-12-27 17:38:39+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/ImageGroupMedianPrize.hpp
layout: document
title: "\u5168\u54C1\u3092\u975E\u7A7A\u306E\u6307\u5B9A\u7FA4\u6570\u306B\u5206\u3051\
  \u3001\u5404\u7FA4\u306E\u4E2D\u592E\u5024\u306E\u548C\u3092\u6700\u5927\u5316\u3059\
  \u308B"
---

整数評価の列を $M$ 個の空でないグループに分ける。偶数個の中央値は中央二項の算術平均とする。 最大の中央値和の2倍を、半整数の丸めなしで返す。

## API

`image_group_median_prize(a,m)`。32ビット符号付き評価100万個まで。空列を0群に分けるときのみ0、その他の不可能な群数は `nullopt`。

~~~cpp
#include "daily/algorithm/ImageGroupMedianPrize.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    assert(image_group_median_prize({11,24,10},2)==69);
}
~~~

## 正当性と計算量

二群の最大要素を単独群にして残りを合併しても中央値和は減らない。任意のしきい値について、群内の半数超・ちょうど半数・半数未満がしきい値以上なら中央値の寄与を1・半分・0と見なす。元の二群の寄与和が1以下なら最大要素が補う。1.5なら最大を外した残りの半数以上、2なら過半数がまだしきい値以上である。全しきい値で積み上げると主張を得る。この操作で上位 $M-1$ 個を単独群にできる。

時間 $O(N\log N)$、空間 $O(N)$。
