---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/daily_periodic_and_radial.cpp
    title: tests/daily_periodic_and_radial.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/convolution/KrawtchoukTransform.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/convolution/KrawtchoukTransform.hpp
  bundledCode: "#line 2 \"daily/convolution/KrawtchoukTransform.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/convolution/KrawtchoukTransform.hpp.html\n\
    #include <cstddef>\n#include <span>\n#include <vector>\n\nnamespace eez::daily\
    \ {\n\n// Walsh transform of f(mask)=by_weight[popcount(mask)] on d=size-1 bits.\n\
    // The result is indexed by the Hamming weight of the frequency.\ntemplate<class\
    \ T>\nstd::vector<T> krawtchouk_transform(std::span<const T> by_weight) {\n  \
    \  if(by_weight.empty()) return {};\n    const auto n=by_weight.size();\n    std::vector<T>\
    \ out(n,T{0}),row(n,T{0});\n    row[0]=T{1};\n    for(std::size_t i=1;i<n;++i)\n\
    \        for(auto j=i;j>0;--j) row[j]=row[j]+row[j-1]; // (1+z)^d\n    for(std::size_t\
    \ i=0;i<n;++i) {\n        for(std::size_t j=0;j<n;++j) out[i]=out[i]+row[j]*by_weight[j];\n\
    \        if(i+1==n) break;\n        // P_{i+1}*(1+z)=P_i*(1-z).\n        auto\
    \ old=row[0];\n        for(std::size_t j=1;j<n;++j) {\n            const auto\
    \ next=row[j];\n            row[j]=row[j]-old-row[j-1];\n            old=next;\n\
    \        }\n    }\n    return out;\n}\n}  // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/convolution/KrawtchoukTransform.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/convolution/KrawtchoukTransform.hpp.html\n\
    #include <cstddef>\n#include <span>\n#include <vector>\n\nnamespace eez::daily\
    \ {\n\n// Walsh transform of f(mask)=by_weight[popcount(mask)] on d=size-1 bits.\n\
    // The result is indexed by the Hamming weight of the frequency.\ntemplate<class\
    \ T>\nstd::vector<T> krawtchouk_transform(std::span<const T> by_weight) {\n  \
    \  if(by_weight.empty()) return {};\n    const auto n=by_weight.size();\n    std::vector<T>\
    \ out(n,T{0}),row(n,T{0});\n    row[0]=T{1};\n    for(std::size_t i=1;i<n;++i)\n\
    \        for(auto j=i;j>0;--j) row[j]=row[j]+row[j-1]; // (1+z)^d\n    for(std::size_t\
    \ i=0;i<n;++i) {\n        for(std::size_t j=0;j<n;++j) out[i]=out[i]+row[j]*by_weight[j];\n\
    \        if(i+1==n) break;\n        // P_{i+1}*(1+z)=P_i*(1-z).\n        auto\
    \ old=row[0];\n        for(std::size_t j=1;j<n;++j) {\n            const auto\
    \ next=row[j];\n            row[j]=row[j]-old-row[j-1];\n            old=next;\n\
    \        }\n    }\n    return out;\n}\n}  // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/convolution/KrawtchoukTransform.hpp
  requiredBy:
  - tests/daily_periodic_and_radial.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/convolution/KrawtchoukTransform.hpp
layout: document
title: "Hamming \u91CD\u307F\u3067\u5727\u7E2E\u3057\u305F Walsh \u5909\u63DB"
---

## 問題

ビット数 $$d$$ と、1 の個数だけに依存する関数の値が与えられる。Walsh 変換の値を周波数マスクの重みごとに求める。

## API

`krawtchouk_transform<T>(by_weight)`

入力の長さ $$d+1$$ からビット数を定める。添字 $$j$$ は 1 の個数 $$j$$。
結果の添字 $$k$$ は周波数マスクの 1 の個数 $$k$$。周波数マスクを $s$ とすると、$$\sum_{x\in\{0,1\}^d}(-1)^{|x\cap s|}f(|x|)$$ の値を返す（非正規化）。出力長は入力と同じ。
加算・減算・乗算を使い、法が偶数でも動く。固定幅整数の場合は係数と中間値を表せることを呼び出し側で確保する。逆変換に必要な $$2^d$$ での除算は行わない。空列は空列、長さ1（$d=0$）では元の値1個を返す。

## 計算量

入力長 $N=d+1$ に対して時間 $O(N^2)$、領域 $O(N)$。空列は定数時間・空間。

## 使用例

~~~cpp
#include "daily/convolution/KrawtchoukTransform.hpp"
#include <cassert>
#include <vector>
int main() {
    const std::vector<long long> a{0,1,0};
    assert(eez::daily::krawtchouk_transform<long long>(a)==std::vector<long long>({2,0,-2}));
}
~~~
