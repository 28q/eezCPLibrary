---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/daily_counts_and_cg.cpp
    title: tests/daily_counts_and_cg.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/linear-algebra/SemiringPowerSums.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/linear-algebra/SemiringPowerSums.hpp
  bundledCode: "#line 2 \"daily/linear-algebra/SemiringPowerSums.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/linear-algebra/SemiringPowerSums.hpp.html\n\
    #include <cstdint>\n#include <utility>\n\nnamespace eez::daily {\n\ntemplate<class\
    \ T>\nstruct SemiringPowerSums {\n    T power,sum,index_sum;\n};\n\n// Computes\
    \ A^n, sum A^i and sum i*A^i for 0<=i<n. scale(x,k) means k-fold addition.\ntemplate<class\
    \ T,class Add,class Multiply,class Scale>\nSemiringPowerSums<T> semiring_power_sums(const\
    \ T& base,std::uint64_t n,const T& one,const T& zero,\n                      \
    \                  Add add,Multiply multiply,Scale scale) {\n    using S=SemiringPowerSums<T>;\n\
    \    const auto append=[&](const S& a,const S& b,std::uint64_t length_a) {\n \
    \       return S{multiply(a.power,b.power),\n                 add(a.sum,multiply(a.power,b.sum)),\n\
    \                 add(a.index_sum,multiply(a.power,add(b.index_sum,scale(b.sum,length_a))))};\n\
    \    };\n    S out{one,zero,zero},block{base,one,zero};\n    std::uint64_t done=0,width=1;\n\
    \    while(n) {\n        if(n&1) { out=append(out,block,done);done+=width; }\n\
    \        n>>=1;\n        if(n) { block=append(block,block,width);width*=2; }\n\
    \    }\n    return out;\n}\n\ntemplate<class T,class Add,class Multiply>\nSemiringPowerSums<T>\
    \ semiring_power_sums(const T& base,std::uint64_t n,const T& one,const T& zero,\n\
    \                                        Add add,Multiply multiply) {\n    auto\
    \ scale=[&](T x,std::uint64_t k) {\n        T result=zero;\n        while(k) {\n\
    \            if(k&1) result=add(result,x);\n            k>>=1;\n            if(k)\
    \ x=add(x,x);\n        }\n        return result;\n    };\n    return semiring_power_sums(base,n,one,zero,add,multiply,scale);\n\
    }\n}  // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/linear-algebra/SemiringPowerSums.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/linear-algebra/SemiringPowerSums.hpp.html\n\
    #include <cstdint>\n#include <utility>\n\nnamespace eez::daily {\n\ntemplate<class\
    \ T>\nstruct SemiringPowerSums {\n    T power,sum,index_sum;\n};\n\n// Computes\
    \ A^n, sum A^i and sum i*A^i for 0<=i<n. scale(x,k) means k-fold addition.\ntemplate<class\
    \ T,class Add,class Multiply,class Scale>\nSemiringPowerSums<T> semiring_power_sums(const\
    \ T& base,std::uint64_t n,const T& one,const T& zero,\n                      \
    \                  Add add,Multiply multiply,Scale scale) {\n    using S=SemiringPowerSums<T>;\n\
    \    const auto append=[&](const S& a,const S& b,std::uint64_t length_a) {\n \
    \       return S{multiply(a.power,b.power),\n                 add(a.sum,multiply(a.power,b.sum)),\n\
    \                 add(a.index_sum,multiply(a.power,add(b.index_sum,scale(b.sum,length_a))))};\n\
    \    };\n    S out{one,zero,zero},block{base,one,zero};\n    std::uint64_t done=0,width=1;\n\
    \    while(n) {\n        if(n&1) { out=append(out,block,done);done+=width; }\n\
    \        n>>=1;\n        if(n) { block=append(block,block,width);width*=2; }\n\
    \    }\n    return out;\n}\n\ntemplate<class T,class Add,class Multiply>\nSemiringPowerSums<T>\
    \ semiring_power_sums(const T& base,std::uint64_t n,const T& one,const T& zero,\n\
    \                                        Add add,Multiply multiply) {\n    auto\
    \ scale=[&](T x,std::uint64_t k) {\n        T result=zero;\n        while(k) {\n\
    \            if(k&1) result=add(result,x);\n            k>>=1;\n            if(k)\
    \ x=add(x,x);\n        }\n        return result;\n    };\n    return semiring_power_sums(base,n,one,zero,add,multiply,scale);\n\
    }\n}  // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/linear-algebra/SemiringPowerSums.hpp
  requiredBy:
  - tests/daily_counts_and_cg.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/linear-algebra/SemiringPowerSums.hpp
layout: document
title: "\u534A\u74B0\u4E0A\u306E\u51AA\u548C\u3068\u9577\u3055\u3067\u91CD\u307F\u4ED8\
  \u3051\u3057\u305F\u51AA\u548C"
---

## 問題

半環の要素 \(A\) と非負整数 \(n\) が与えられる。\(A^n\)、\(\sum_{i<n}A^i\)、\(\sum_{i<n}iA^i\) を求める。

## API

`semiring_power_sums(base,n,one,zero,add,multiply[,scale])`

指数 `n` は `uint64_t`。`one` は乗法単位元、`zero` は加法単位元。
`power` は $n$ 乗、`sum` と `index_sum` は指数 \(0,\ldots,n-1\) についての和と重み付き和。
`scale(x,k)` は半環の加法で $x$ を $k$ 回足す操作で、$k=0$ なら `zero`。半環の要素へ `k` を変換して掛ける操作とは限らない。省略時は二進加算で求める。
乗算の可換性や除算は不要。0項ではコールバックを呼ばず、乗法単位元・加法単位元・加法単位元を返す。

## 計算量

$n>0$ はビット長を $B$ として、半環の乗算は $O(B)$ 回。`scale` を指定する場合は加算と `scale` も各 $O(B)$ 回。省略した場合の加算は $O(B^2)$ 回。$n=0$ では定数回。
領域は半環要素の定数個。

## 使用例

~~~cpp
#include "daily/linear-algebra/SemiringPowerSums.hpp"
#include <cassert>
#include <cmath>
#include <vector>
int main() {
    const auto r=eez::daily::semiring_power_sums(2LL,4,1LL,0LL,
        [](auto a,auto b){return a+b;},[](auto a,auto b){return a*b;});
    assert(r.power==16 && r.sum==15 && r.index_sum==34);
}
~~~
