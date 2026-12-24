---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transforms/range_06.cpp
    title: tests/sequence_transforms/range_06.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/MenorahExceptOneFlips.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/MenorahExceptOneFlips.hpp
  bundledCode: "#line 2 \"daily/algorithm/MenorahExceptOneFlips.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/MenorahExceptOneFlips.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <optional>\n#include <span>\n\
    #include <vector>\n\nnamespace eez::daily {\n// Choose a lit bit and flip every\
    \ other bit. A shortest sequence of chosen IDs.\ninline std::optional<std::vector<std::size_t>>\
    \ menorah_except_one_flips(\n        std::span<const int> p,std::span<const int>\
    \ q){\n    if(p.size()!=q.size())return std::nullopt;\n    std::size_t a=0,b=0,d=0,common=p.size();\n\
    \    for(std::size_t i=0;i<p.size();++i){\n        if((p[i]!=0 && p[i]!=1)||(q[i]!=0\
    \ && q[i]!=1))return std::nullopt;\n        a+=std::size_t(p[i]);b+=std::size_t(q[i]);d+=p[i]!=q[i];\n\
    \        if(p[i] && q[i])common=i;\n    }\n    const bool even=a==b,odd=common<p.size()\
    \ && b-1==p.size()-a;\n    if(!even && !odd)return std::nullopt;\n    const bool\
    \ first=odd && (!even || p.size()-d<d);\n    std::vector<std::size_t> ans,off,on;if(first)ans.push_back(common);\n\
    \    for(std::size_t i=0;i<p.size();++i){\n        const int x=p[i]^int(first\
    \ && i!=common);\n        if(x!=q[i]){if(x)off.push_back(i);else on.push_back(i);}\n\
    \    }\n    for(std::size_t j=0;j<off.size();++j){ans.push_back(off[j]);ans.push_back(on[j]);}\n\
    \    return ans;\n}\n}  // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/MenorahExceptOneFlips.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/MenorahExceptOneFlips.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <optional>\n#include <span>\n\
    #include <vector>\n\nnamespace eez::daily {\n// Choose a lit bit and flip every\
    \ other bit. A shortest sequence of chosen IDs.\ninline std::optional<std::vector<std::size_t>>\
    \ menorah_except_one_flips(\n        std::span<const int> p,std::span<const int>\
    \ q){\n    if(p.size()!=q.size())return std::nullopt;\n    std::size_t a=0,b=0,d=0,common=p.size();\n\
    \    for(std::size_t i=0;i<p.size();++i){\n        if((p[i]!=0 && p[i]!=1)||(q[i]!=0\
    \ && q[i]!=1))return std::nullopt;\n        a+=std::size_t(p[i]);b+=std::size_t(q[i]);d+=p[i]!=q[i];\n\
    \        if(p[i] && q[i])common=i;\n    }\n    const bool even=a==b,odd=common<p.size()\
    \ && b-1==p.size()-a;\n    if(!even && !odd)return std::nullopt;\n    const bool\
    \ first=odd && (!even || p.size()-d<d);\n    std::vector<std::size_t> ans,off,on;if(first)ans.push_back(common);\n\
    \    for(std::size_t i=0;i<p.size();++i){\n        const int x=p[i]^int(first\
    \ && i!=common);\n        if(x!=q[i]){if(x)off.push_back(i);else on.push_back(i);}\n\
    \    }\n    for(std::size_t j=0;j<off.size();++j){ans.push_back(off[j]);ans.push_back(on[j]);}\n\
    \    return ans;\n}\n}  // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/MenorahExceptOneFlips.hpp
  requiredBy:
  - tests/sequence_transforms/range_06.cpp
  timestamp: '2026-12-25 02:30:54+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/MenorahExceptOneFlips.hpp
layout: document
title: "\u70B9\u706F\u3057\u305F\u4E00\u7B87\u6240\u3092\u6B8B\u3057\u3066\u4ED6\u306E\
  \u5168\u30D3\u30C3\u30C8\u3092\u53CD\u8EE2\u3059\u308B"
---

値が 1 の添字を選び、その添字以外の全ビットを反転して P を Q にする。 最小手数の添字列。

## API

`eez::daily::menorah_except_one_flips(p,q)`

二値列の長さが異なる、不正値を含む、または不能なら `std::nullopt`。

**計算量：** $O(N)$ 時間・空間。

## 使用例

~~~cpp
#include "daily/algorithm/MenorahExceptOneFlips.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<int> p{1,0,0},q{1,1,1};
    auto a=menorah_except_one_flips(p,q);
    assert(a && a->size()==1 && a->front()==0);
}
~~~

## 成立する理由

1 の個数 $a$ は一手で $N-a+1$ に変わり二手で元に戻る。偶数手では各不一致位置を奇数回選ぶ必要がある。一方 1→0 と 0→1 の点を対にしてこの順に選べば二手で両方だけを変えられる。奇数手では各一致位置を奇数回選ぶ必要がある。この場合、目標の 1 の数が $N-a+1$ なら共通の 1 があり、最初にそこを選ぶと残りは前述の対操作で下界に達する。
