---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/daily_banded_and_counting.cpp
    title: tests/daily_banded_and_counting.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/math/JosephusSurvivor.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/math/JosephusSurvivor.hpp
  bundledCode: "#line 2 \"daily/math/JosephusSurvivor.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/math/JosephusSurvivor.hpp.html\n\
    #include <cstdint>\n#include <stdexcept>\n#include <vector>\n\nnamespace eez::daily\
    \ {\n\n// Zero-based survivor, first removal is at index (k-1) % n.\ninline std::uint64_t\
    \ josephus_survivor(std::uint64_t n, std::uint64_t k) {\n    using U=std::uint64_t;\n\
    \    if(!n || !k) throw std::invalid_argument(\"Josephus size and step must be\
    \ positive\");\n    if(k==1) return n-1;\n    std::vector<U> levels;\n    while(n/k>=2)\
    \ {\n        levels.push_back(n);\n        n-=n/k;\n    }\n    U r=0;\n    for(U\
    \ m=2;m<=n;++m) {\n        const auto t=k%m;\n        r=r>=m-t?r-(m-t):r+t;\n\
    \    }\n    for(auto it=levels.rbegin();it!=levels.rend();++it) {\n        const\
    \ auto m=*it, rem=m%k;\n        if(r<rem) r=m-(rem-r);\n        else {\n     \
    \       r-=rem;\n            r+=r/(k-1);\n        }\n    }\n    return r;\n}\n\
    }  // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/math/JosephusSurvivor.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/math/JosephusSurvivor.hpp.html\n#include\
    \ <cstdint>\n#include <stdexcept>\n#include <vector>\n\nnamespace eez::daily {\n\
    \n// Zero-based survivor, first removal is at index (k-1) % n.\ninline std::uint64_t\
    \ josephus_survivor(std::uint64_t n, std::uint64_t k) {\n    using U=std::uint64_t;\n\
    \    if(!n || !k) throw std::invalid_argument(\"Josephus size and step must be\
    \ positive\");\n    if(k==1) return n-1;\n    std::vector<U> levels;\n    while(n/k>=2)\
    \ {\n        levels.push_back(n);\n        n-=n/k;\n    }\n    U r=0;\n    for(U\
    \ m=2;m<=n;++m) {\n        const auto t=k%m;\n        r=r>=m-t?r-(m-t):r+t;\n\
    \    }\n    for(auto it=levels.rbegin();it!=levels.rend();++it) {\n        const\
    \ auto m=*it, rem=m%k;\n        if(r<rem) r=m-(rem-r);\n        else {\n     \
    \       r-=rem;\n            r+=r/(k-1);\n        }\n    }\n    return r;\n}\n\
    }  // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/math/JosephusSurvivor.hpp
  requiredBy:
  - tests/daily_banded_and_counting.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/math/JosephusSurvivor.hpp
layout: document
title: "\u30E8\u30BB\u30D5\u30B9\u554F\u984C\uFF08\u5186\u74B0\u4E0A\u306E k \u756A\
  \u76EE\u9664\u53BB\u5F8C\u306E\u6700\u5F8C\u306E\u6DFB\u5B57\uFF09"
---

## 問題

円環上に並ぶ $n$ 個の要素から、現在位置を含め $k$ 番目の要素を削除する操作を繰り返す。最後に残る要素の元の添字を求める。

## API

`josephus_survivor(n,k)`

番号は 0 始まり。最初に $$(k-1)\bmod n$$ を除去し、次の人から数え直す。
`n` と `k` は正の `uint64_t`。どちらかが0なら `std::invalid_argument`。
歩幅が 1 なら定数時間。歩幅が人数に近い場合や上回る場合、線形時間になり得る。
なお、`n == UINT64_MAX` かつ `k > n/2` の組は、縮約されず線形ループのカウンタが折り返すため扱わない。

## 計算量

時間 $O(n)$。$1<k<n$ では、縮約と残りの線形処理を合わせて $O(k\log(1+n/k))$。
追加領域は縮約した段数に比例し、最初から線形処理を行う場合は $O(1)$。

## 使用例

~~~cpp
#include "daily/math/JosephusSurvivor.hpp"
#include <cassert>
int main() {
    assert(eez::daily::josephus_survivor(7,3)==3);
}
~~~
