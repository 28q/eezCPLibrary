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
    - https://28q.github.io/eezCPLibrary/daily/math/DescentSetPermutationCount.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/math/DescentSetPermutationCount.hpp
  bundledCode: "#line 2 \"daily/math/DescentSetPermutationCount.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/math/DescentSetPermutationCount.hpp.html\n\
    #include <cstddef>\n#include <limits>\n#include <span>\n#include <stdexcept>\n\
    #include <vector>\n\nnamespace eez::daily {\n// Descent i means permutation[i-1]\
    \ > permutation[i], 1 <= i < n.\ntemplate<class T,class Choose>\nT descent_set_permutation_count(std::size_t\
    \ n,std::span<const std::size_t> descents,Choose choose) {\n    if(!n && descents.empty())\
    \ return T{1};\n    std::vector<std::size_t> ends{0};\n    for(const auto i:descents)\
    \ {\n        if(i<=ends.back() || i>=n) throw std::invalid_argument(\"invalid\
    \ descent set\");\n        ends.push_back(i);\n    }\n    ends.push_back(n);\n\
    \    std::vector<T> exact(ends.size(),T{0});\n    exact[0]=T{1};\n    for(std::size_t\
    \ j=1;j<ends.size();++j) {\n        for(std::size_t i=0;i<j;++i) {\n         \
    \   const auto term=exact[i]*choose(ends[j],ends[i]);\n            if((j-i)&1)\
    \ exact[j]=exact[j]+term;\n            else exact[j]=exact[j]-term;\n        }\n\
    \    }\n    return exact.back();\n}\n\ntemplate<class T>\nT descent_set_permutation_count(std::size_t\
    \ n,std::span<const std::size_t> descents) {\n    if(n==std::numeric_limits<std::size_t>::max())\
    \ throw std::length_error(\"Pascal row too large\");\n    if(descents.empty())\
    \ return T{1};\n    std::vector<T> row(n+1,T{0});\n    row[0]=T{1};\n    std::size_t\
    \ last=0;\n    return descent_set_permutation_count<T>(n,descents,[&](std::size_t\
    \ a,std::size_t b) {\n        while(last<a) {\n            ++last;\n         \
    \   for(auto j=last;j>0;--j) row[j]=row[j]+row[j-1];\n        }\n        return\
    \ row[b];\n    });\n}\n}  // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/math/DescentSetPermutationCount.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/math/DescentSetPermutationCount.hpp.html\n\
    #include <cstddef>\n#include <limits>\n#include <span>\n#include <stdexcept>\n\
    #include <vector>\n\nnamespace eez::daily {\n// Descent i means permutation[i-1]\
    \ > permutation[i], 1 <= i < n.\ntemplate<class T,class Choose>\nT descent_set_permutation_count(std::size_t\
    \ n,std::span<const std::size_t> descents,Choose choose) {\n    if(!n && descents.empty())\
    \ return T{1};\n    std::vector<std::size_t> ends{0};\n    for(const auto i:descents)\
    \ {\n        if(i<=ends.back() || i>=n) throw std::invalid_argument(\"invalid\
    \ descent set\");\n        ends.push_back(i);\n    }\n    ends.push_back(n);\n\
    \    std::vector<T> exact(ends.size(),T{0});\n    exact[0]=T{1};\n    for(std::size_t\
    \ j=1;j<ends.size();++j) {\n        for(std::size_t i=0;i<j;++i) {\n         \
    \   const auto term=exact[i]*choose(ends[j],ends[i]);\n            if((j-i)&1)\
    \ exact[j]=exact[j]+term;\n            else exact[j]=exact[j]-term;\n        }\n\
    \    }\n    return exact.back();\n}\n\ntemplate<class T>\nT descent_set_permutation_count(std::size_t\
    \ n,std::span<const std::size_t> descents) {\n    if(n==std::numeric_limits<std::size_t>::max())\
    \ throw std::length_error(\"Pascal row too large\");\n    if(descents.empty())\
    \ return T{1};\n    std::vector<T> row(n+1,T{0});\n    row[0]=T{1};\n    std::size_t\
    \ last=0;\n    return descent_set_permutation_count<T>(n,descents,[&](std::size_t\
    \ a,std::size_t b) {\n        while(last<a) {\n            ++last;\n         \
    \   for(auto j=last;j>0;--j) row[j]=row[j]+row[j-1];\n        }\n        return\
    \ row[b];\n    });\n}\n}  // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/math/DescentSetPermutationCount.hpp
  requiredBy:
  - tests/daily_exact_walk_and_ring.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/math/DescentSetPermutationCount.hpp
layout: document
title: "\u4E0B\u964D\u4F4D\u7F6E\u3092\u3061\u3087\u3046\u3069\u6307\u5B9A\u3057\u305F\
  \u9806\u5217\u6570"
---

## 問題

順列の長さ $n$ と下降位置の集合に対して、その位置でのみ下降する順列の個数を求める。

## API

`eez::daily::descent_set_permutation_count<T>(n,descents[,choose])`

下降位置は $1\le i<n$ で $p_{i-1}>p_i$ を表す。昇順で重複のない添字列を渡す。範囲外・非昇順・重複のある入力には `invalid_argument`。
デフォルトは Pascal の加法で二項係数を作り、包除で数える。結果型 `T` には加算・減算・乗算が必要で、除算はしないため合成数法でも使える。
`choose` を渡す場合は、同じ係数域で $\binom ab$ を返す `choose(a,b)` を用意する。
下降位置が空なら、長さ0を含めて答えは1。

## 計算量

下降位置の個数を $d$ とする。

- `choose` 付き：$d>0$ で二項係数を $O(d^2)$ 回照会し、ほかに時間 $O(d^2)$、追加領域 $O(d)$。$d=0$ の照会は長さが正なら1回、空順列なら0回。
- デフォルト版：時間 $O(n^2)$、追加領域 $O(n)$。$d=0$ なら定数時間・空間。

## 使用例

~~~cpp
#include "daily/math/DescentSetPermutationCount.hpp"
#include <cassert>
int main() {
    const std::vector<std::size_t> d{1};
    assert(eez::daily::descent_set_permutation_count<long long>(3,d)==2);
}
~~~
