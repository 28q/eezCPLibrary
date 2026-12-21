---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/daily_exact_walk_and_ring.cpp
    title: tests/daily_exact_walk_and_ring.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/math/IntervalWalkCount.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/math/IntervalWalkCount.hpp
  bundledCode: "#line 2 \"daily/math/IntervalWalkCount.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/math/IntervalWalkCount.hpp.html\n\
    #include <cstdint>\n#include <limits>\n#include <stdexcept>\n\nnamespace eez::daily\
    \ {\n// Number of +/-1 walks from a to b in [0,h]. choose receives only in-range\
    \ arguments.\ntemplate<class T,class Choose>\nT interval_walk_count(std::int64_t\
    \ n,std::int64_t h,std::int64_t a,std::int64_t b,Choose choose) {\n    constexpr\
    \ auto limit=std::numeric_limits<std::int64_t>::max()/4;\n    if(n<0 || n>limit\
    \ || h<0 || h>limit || a<0 || a>h || b<0 || b>h)\n        throw std::invalid_argument(\"\
    invalid interval walk dimensions\");\n    if(h==0) return n==0?T{1}:T{0};\n  \
    \  if(b-a>n || a-b>n || (n+b-a)%2!=0) return T{0};\n    const auto period=h+2;\n\
    \    const auto sum=[&](std::int64_t u) {\n        T ans{0};\n        u%=period;\n\
    \        if(u<0) u+=period;\n        for(;u<=n;u+=period) ans=ans+choose(n,u);\n\
    \        return ans;\n    };\n    return sum((n+b-a)/2)-sum((n+b+a+2)/2);\n}\n\
    }  // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/math/IntervalWalkCount.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/math/IntervalWalkCount.hpp.html\n\
    #include <cstdint>\n#include <limits>\n#include <stdexcept>\n\nnamespace eez::daily\
    \ {\n// Number of +/-1 walks from a to b in [0,h]. choose receives only in-range\
    \ arguments.\ntemplate<class T,class Choose>\nT interval_walk_count(std::int64_t\
    \ n,std::int64_t h,std::int64_t a,std::int64_t b,Choose choose) {\n    constexpr\
    \ auto limit=std::numeric_limits<std::int64_t>::max()/4;\n    if(n<0 || n>limit\
    \ || h<0 || h>limit || a<0 || a>h || b<0 || b>h)\n        throw std::invalid_argument(\"\
    invalid interval walk dimensions\");\n    if(h==0) return n==0?T{1}:T{0};\n  \
    \  if(b-a>n || a-b>n || (n+b-a)%2!=0) return T{0};\n    const auto period=h+2;\n\
    \    const auto sum=[&](std::int64_t u) {\n        T ans{0};\n        u%=period;\n\
    \        if(u<0) u+=period;\n        for(;u<=n;u+=period) ans=ans+choose(n,u);\n\
    \        return ans;\n    };\n    return sum((n+b-a)/2)-sum((n+b+a+2)/2);\n}\n\
    }  // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/math/IntervalWalkCount.hpp
  requiredBy:
  - tests/daily_exact_walk_and_ring.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/math/IntervalWalkCount.hpp
layout: document
title: "\u4E0A\u4E0B\u9650\u3092\u8D8A\u3048\u306A\u3044\u6B69\u6570\u56FA\u5B9A\u306E\
  \u6B69\u9053\u6570"
---

## 問題

歩数 \(n\)、区間 \([0,H]\)、始点 \(a\) と終点 \(b\) が与えられる。各歩が \(+1\) または \(-1\) で全点が区間内にある歩道を数える。

## API

`interval_walk_count<T>(n,H,a,b,choose)`

4つの整数引数は `int64_t`。$n,H$ は0以上 `INT64_MAX/4` 以下、始点・終点は $[0,H]$ 内。違反すると `std::invalid_argument`。
`choose(n,k)` に $0\le k\le n$ の二項係数だけを問い合わせる。答えはコールバックに合わせて整数または剰余で計算できる。
係数型は0と1、加減算が必要。検査はコールバックの呼び出しより先。
距離や偶奇が合わない場合は0、高さ0では長さ0の歩道だけ1通り。これらの片付く場合は `choose` を呼ばない。
狭い区間で \(n\) が大きいと照会が増える。

## 計算量

二項係数照会 \(O(1+n/(H+2))\) 回、補助領域 \(O(1)\)

## 使用例

~~~cpp
#include "daily/math/IntervalWalkCount.hpp"
#include <cassert>
int main() {
    const auto c=[](long long n,long long k) {
        long long x=1;
        for(long long i=1;i<=k;++i) x=x*(n-i+1)/i;
        return x;
    };
    assert(eez::daily::interval_walk_count<long long>(4,2,0,0,c)==2);
}
~~~
