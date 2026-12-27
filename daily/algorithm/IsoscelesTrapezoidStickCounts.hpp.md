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
    - https://28q.github.io/eezCPLibrary/daily/algorithm/IsoscelesTrapezoidStickCounts.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/IsoscelesTrapezoidStickCounts.hpp
  bundledCode: "#line 2 \"daily/algorithm/IsoscelesTrapezoidStickCounts.hpp\"\n//\
    \ https://28q.github.io/eezCPLibrary/daily/algorithm/IsoscelesTrapezoidStickCounts.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <map>\n\
    #include <span>\n#include <stdexcept>\n#include <vector>\n\nnamespace eez::daily\
    \ {\ninline std::uint64_t isosceles_trapezoid_stick_count(std::span<const std::uint32_t>\
    \ sticks){\n    if(sticks.size()>100000)throw std::length_error(\"at most 100000\
    \ sticks\");\n    using U=std::uint64_t;std::map<U,U> freq;for(auto s:sticks){if(!s)throw\
    \ std::invalid_argument(\"positive lengths\");++freq[s];}\n    std::vector<U>\
    \ x,f,p{0};for(auto [s,n]:freq){x.push_back(s);f.push_back(n);p.push_back(p.back()+n);}U\
    \ out=0;\n    for(std::size_t h=0;h<x.size();++h)if(f[h]>=2){U pp=0;std::size_t\
    \ r=0;for(std::size_t i=0;i<x.size();++i){while(r<x.size()&&x[r]<x[i]+2*x[h])++r;\n\
    \            if(i==h)continue;\n            auto cnt=p[r]-p[i+1];if(i<h&&h<r)cnt-=f[h];pp+=f[i]*cnt;}\n\
    \        auto n=f[h];out+=n*(n-1)/2*pp;if(n>=3){auto t=std::size_t(std::lower_bound(x.begin(),x.end(),3*x[h])-x.begin());out+=n*(n-1)*(n-2)/6*(p[t]-n);}}\n\
    \    return out;\n}\n} // namespace eez::daily\n"
  code: "#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/IsoscelesTrapezoidStickCounts.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/IsoscelesTrapezoidStickCounts.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <map>\n\
    #include <span>\n#include <stdexcept>\n#include <vector>\n\nnamespace eez::daily\
    \ {\ninline std::uint64_t isosceles_trapezoid_stick_count(std::span<const std::uint32_t>\
    \ sticks){\n    if(sticks.size()>100000)throw std::length_error(\"at most 100000\
    \ sticks\");\n    using U=std::uint64_t;std::map<U,U> freq;for(auto s:sticks){if(!s)throw\
    \ std::invalid_argument(\"positive lengths\");++freq[s];}\n    std::vector<U>\
    \ x,f,p{0};for(auto [s,n]:freq){x.push_back(s);f.push_back(n);p.push_back(p.back()+n);}U\
    \ out=0;\n    for(std::size_t h=0;h<x.size();++h)if(f[h]>=2){U pp=0;std::size_t\
    \ r=0;for(std::size_t i=0;i<x.size();++i){while(r<x.size()&&x[r]<x[i]+2*x[h])++r;\n\
    \            if(i==h)continue;\n            auto cnt=p[r]-p[i+1];if(i<h&&h<r)cnt-=f[h];pp+=f[i]*cnt;}\n\
    \        auto n=f[h];out+=n*(n-1)/2*pp;if(n>=3){auto t=std::size_t(std::lower_bound(x.begin(),x.end(),3*x[h])-x.begin());out+=n*(n-1)*(n-2)/6*(p[t]-n);}}\n\
    \    return out;\n}\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/IsoscelesTrapezoidStickCounts.hpp
  requiredBy:
  - tests/multiset_expansion_17_samples.cpp
  - tests/multiset_expansion_17.cpp
  timestamp: '2026-12-27 17:38:39+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/IsoscelesTrapezoidStickCounts.hpp
layout: document
title: "\u5E73\u884C\u56DB\u8FBA\u5F62\u3067\u306A\u3044\u6B63\u9762\u7A4D\u306E\u4E8C\
  \u7B49\u8FBA\u53F0\u5F62\u3092\u4F5C\u308C\u308B\u56DB\u672C\u306E\u68D2\u306E\u9078\
  \u629E\u6570\u3092\u6C42\u3081\u308B"
---

正の長さを持つ棒が与えられる。四本を選んで、二本の脚は等長で二本の平行底辺は異長である正面積の台形を作る。 同一の四本は配置によらず一回として選び方を数える。

## API

`isosceles_trapezoid_stick_count(sticks)`。正32ビット長、10万本以下、答えは符号なし64ビット。種類数 $D$ に二乗時間を使う。

~~~cpp
#include "daily/algorithm/IsoscelesTrapezoidStickCounts.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<std::uint32_t>x{2,3,3,4,3}; assert(isosceles_trapezoid_stick_count(x)==5);
}
~~~

## 正当性と計算量

脚長 $L$、底辺 $a<b$ に対して非退化の条件は $b-a<2L$。脚長の棒がちょうど2本なら、この長さを除く異長の底辺対を累積度数と二本指で数え、脚を二本選ぶ数を掛ける。脚長が3本なら別の一本の長さが $3L$ 未満であればよく、同じ四本を三重に数えないように三本まとめて選ぶ。4本全て同長では不可。

時間 $O(N\log(N+2)+D^2)$、空間 $O(D)$（値別の度数を保持）。
