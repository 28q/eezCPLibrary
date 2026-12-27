---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/multiset_expansion_16.cpp
    title: tests/multiset_expansion_16.cpp
  - icon: ':warning:'
    path: tests/multiset_expansion_16_samples.cpp
    title: tests/multiset_expansion_16_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/RepeatedMinimumMultipliers.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/RepeatedMinimumMultipliers.hpp
  bundledCode: "#line 2 \"daily/algorithm/RepeatedMinimumMultipliers.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/RepeatedMinimumMultipliers.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <functional>\n\
    #include <queue>\n#include <span>\n#include <stdexcept>\n#include <utility>\n\
    #include <vector>\n\nnamespace eez::daily {\ninline std::vector<std::uint32_t>\
    \ repeated_minimum_multipliers(std::span<const std::uint32_t>a,std::uint64_t k,std::uint32_t\
    \ m){\n    using U=std::uint64_t;using P=std::pair<U,std::size_t>;constexpr U\
    \ p=1000000007;if(a.empty()){if(k)throw std::invalid_argument(\"nonempty sequence\"\
    );return {};}\n    std::vector<std::uint32_t> out(a.begin(),a.end());for(auto&x:out)x%=p;auto\
    \ it=std::min_element(a.begin(),a.end());\n    if(!k||m==1||!*it)return out;\n\
    \    if(!m){out[std::size_t(it-a.begin())]=0;return out;}\n    auto top=*std::max_element(a.begin(),a.end());std::priority_queue<P,std::vector<P>,std::greater<P>>\
    \ h;for(std::size_t i=0;i<a.size();++i)h.emplace(a[i],i);\n    while(k&&h.top().first*m<=top){auto\
    \ [v,i]=h.top();h.pop();h.emplace(v*m,i);--k;}\n    U scale=1;for(U exp=k/a.size(),b=m%p;exp;exp>>=1,b=b*b%p)if(exp&1)scale=scale*b%p;\n\
    \    auto extra=k%a.size();while(!h.empty()){auto [v,i]=h.top();h.pop();auto s=scale;if(extra){s=s*(m%p)%p;--extra;}out[i]=std::uint32_t((v%p)*s%p);}return\
    \ out;\n}\n} // namespace eez::daily\n"
  code: "#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/RepeatedMinimumMultipliers.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/RepeatedMinimumMultipliers.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <functional>\n\
    #include <queue>\n#include <span>\n#include <stdexcept>\n#include <utility>\n\
    #include <vector>\n\nnamespace eez::daily {\ninline std::vector<std::uint32_t>\
    \ repeated_minimum_multipliers(std::span<const std::uint32_t>a,std::uint64_t k,std::uint32_t\
    \ m){\n    using U=std::uint64_t;using P=std::pair<U,std::size_t>;constexpr U\
    \ p=1000000007;if(a.empty()){if(k)throw std::invalid_argument(\"nonempty sequence\"\
    );return {};}\n    std::vector<std::uint32_t> out(a.begin(),a.end());for(auto&x:out)x%=p;auto\
    \ it=std::min_element(a.begin(),a.end());\n    if(!k||m==1||!*it)return out;\n\
    \    if(!m){out[std::size_t(it-a.begin())]=0;return out;}\n    auto top=*std::max_element(a.begin(),a.end());std::priority_queue<P,std::vector<P>,std::greater<P>>\
    \ h;for(std::size_t i=0;i<a.size();++i)h.emplace(a[i],i);\n    while(k&&h.top().first*m<=top){auto\
    \ [v,i]=h.top();h.pop();h.emplace(v*m,i);--k;}\n    U scale=1;for(U exp=k/a.size(),b=m%p;exp;exp>>=1,b=b*b%p)if(exp&1)scale=scale*b%p;\n\
    \    auto extra=k%a.size();while(!h.empty()){auto [v,i]=h.top();h.pop();auto s=scale;if(extra){s=s*(m%p)%p;--extra;}out[i]=std::uint32_t((v%p)*s%p);}return\
    \ out;\n}\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/RepeatedMinimumMultipliers.hpp
  requiredBy:
  - tests/multiset_expansion_16.cpp
  - tests/multiset_expansion_16_samples.cpp
  timestamp: '2026-12-27 17:15:56+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/RepeatedMinimumMultipliers.hpp
layout: document
title: "\u6700\u5C0F\u8981\u7D20\u3078\u306E\u4E57\u7B97\u3092\u591A\u6570\u56DE\u7E70\
  \u308A\u8FD4\u3057\u305F\u5F8C\u306E\u5404\u6DFB\u5B57\u306E\u5024\u3092\u6C42\u3081\
  \u308B"
---

非負整数の列に対し、最小値（同点なら最小添字）を一つ選び共通の非負倍率を掛ける操作を、指定回数ちょうど行う。 選択の比較は真の整数値で行い、最後の各値を法1,000,000,007で返す。

## API

`repeated_minimum_multipliers(a,k,m)`。値と倍率は非負32ビット、手数は非負64ビット。空列に正回の操作は不可。

~~~cpp
#include "daily/algorithm/RepeatedMinimumMultipliers.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<std::uint32_t> a{2,1,3,5,6}; assert((repeated_minimum_multipliers(a,5,2)==std::vector<std::uint32_t>{8,4,6,5,6}));
}
~~~

## 正当性と計算量

倍率0・1、最小値0を個別に処理する。倍率2以上では、次の乗算が現在の最大値を超えない間だけ (値,番号) のヒープで実行する。その後は最小値を掛けると常に末尾へ回り、一巡した全体は元の共通倍率倍となる。残りの一巡分はまとめて累乗し、余りだけ現在順の先頭に割り当てる。

値の最大 $V$ に対し時間 $O(N\log(V+2)\log(N+2)+\log(K+2))$、空間 $O(N)$。
