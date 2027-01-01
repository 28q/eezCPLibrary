---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/daily_interval_counts_and_lattice.cpp
    title: tests/daily_interval_counts_and_lattice.cpp
  - icon: ':warning:'
    path: verify/custom/atcoder-abc362-e.cpp
    title: verify/custom/atcoder-abc362-e.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/dp/ArithmeticSubsequenceCounts.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/dp/ArithmeticSubsequenceCounts.hpp
  bundledCode: "#line 2 \"daily/dp/ArithmeticSubsequenceCounts.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/dp/ArithmeticSubsequenceCounts.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <span>\n#include <stdexcept>\n#include <tuple>\n#include <vector>\n\n\
    namespace eez::daily {\n\n// Entries are counts by length; subsequences at different\
    \ positions are distinct.\ntemplate<class T>\nstd::vector<T> arithmetic_subsequence_counts(std::span<const\
    \ std::int64_t> values) {\n    using I=std::size_t;\n    struct Edge { bool negative;std::uint64_t\
    \ magnitude;I to,from; };\n    const auto n=values.size();\n    if(n==std::numeric_limits<I>::max())\
    \ throw std::length_error(\"arithmetic sequence too long\");\n    std::vector<T>\
    \ out(n+1,T{0});\n    out[0]=T{1};\n    if(!n) return out;\n    std::vector<Edge>\
    \ edges;\n    for(I i=0;i<n;++i) {\n        out[1]=out[1]+T{1};\n        for(I\
    \ j=0;j<i;++j) {\n            const auto a=values[i],b=values[j];\n          \
    \  const auto x=static_cast<std::uint64_t>(a),y=static_cast<std::uint64_t>(b);\n\
    \            edges.push_back({a<b,a<b?y-x:x-y,i,j});\n        }\n    }\n    std::sort(edges.begin(),edges.end(),[](const\
    \ Edge& a,const Edge& b) {\n        return std::tie(a.negative,a.magnitude,a.to,a.from)<std::tie(b.negative,b.magnitude,b.to,b.from);\n\
    \    });\n    std::vector<std::vector<T>> ways(n);\n    std::vector<I> active;\n\
    \    for(I l=0;l<edges.size();) {\n        I r=l;\n        for(;r<edges.size()\
    \ && edges[r].negative==edges[l].negative &&\n             edges[r].magnitude==edges[l].magnitude;++r)\
    \ {\n            const auto i=edges[r].to,j=edges[r].from;\n            auto&\
    \ to=ways[i];\n            const auto& from=ways[j];\n            if(to.empty())\
    \ active.push_back(i);\n            const auto size=std::max<I>(3,from.size()+1);\n\
    \            if(to.size()<size) to.resize(size,T{0});\n            to[2]=to[2]+T{1};\n\
    \            out[2]=out[2]+T{1};\n            for(I k=2;k<from.size();++k) {\n\
    \                to[k+1]=to[k+1]+from[k];\n                out[k+1]=out[k+1]+from[k];\n\
    \            }\n        }\n        for(auto i:active) ways[i].clear();\n     \
    \   active.clear();l=r;\n    }\n    return out;\n}\n}  // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/dp/ArithmeticSubsequenceCounts.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/dp/ArithmeticSubsequenceCounts.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <span>\n#include <stdexcept>\n#include <tuple>\n#include <vector>\n\n\
    namespace eez::daily {\n\n// Entries are counts by length; subsequences at different\
    \ positions are distinct.\ntemplate<class T>\nstd::vector<T> arithmetic_subsequence_counts(std::span<const\
    \ std::int64_t> values) {\n    using I=std::size_t;\n    struct Edge { bool negative;std::uint64_t\
    \ magnitude;I to,from; };\n    const auto n=values.size();\n    if(n==std::numeric_limits<I>::max())\
    \ throw std::length_error(\"arithmetic sequence too long\");\n    std::vector<T>\
    \ out(n+1,T{0});\n    out[0]=T{1};\n    if(!n) return out;\n    std::vector<Edge>\
    \ edges;\n    for(I i=0;i<n;++i) {\n        out[1]=out[1]+T{1};\n        for(I\
    \ j=0;j<i;++j) {\n            const auto a=values[i],b=values[j];\n          \
    \  const auto x=static_cast<std::uint64_t>(a),y=static_cast<std::uint64_t>(b);\n\
    \            edges.push_back({a<b,a<b?y-x:x-y,i,j});\n        }\n    }\n    std::sort(edges.begin(),edges.end(),[](const\
    \ Edge& a,const Edge& b) {\n        return std::tie(a.negative,a.magnitude,a.to,a.from)<std::tie(b.negative,b.magnitude,b.to,b.from);\n\
    \    });\n    std::vector<std::vector<T>> ways(n);\n    std::vector<I> active;\n\
    \    for(I l=0;l<edges.size();) {\n        I r=l;\n        for(;r<edges.size()\
    \ && edges[r].negative==edges[l].negative &&\n             edges[r].magnitude==edges[l].magnitude;++r)\
    \ {\n            const auto i=edges[r].to,j=edges[r].from;\n            auto&\
    \ to=ways[i];\n            const auto& from=ways[j];\n            if(to.empty())\
    \ active.push_back(i);\n            const auto size=std::max<I>(3,from.size()+1);\n\
    \            if(to.size()<size) to.resize(size,T{0});\n            to[2]=to[2]+T{1};\n\
    \            out[2]=out[2]+T{1};\n            for(I k=2;k<from.size();++k) {\n\
    \                to[k+1]=to[k+1]+from[k];\n                out[k+1]=out[k+1]+from[k];\n\
    \            }\n        }\n        for(auto i:active) ways[i].clear();\n     \
    \   active.clear();l=r;\n    }\n    return out;\n}\n}  // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/dp/ArithmeticSubsequenceCounts.hpp
  requiredBy:
  - tests/daily_interval_counts_and_lattice.cpp
  - verify/custom/atcoder-abc362-e.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/dp/ArithmeticSubsequenceCounts.hpp
layout: document
title: "\u9577\u3055\u3054\u3068\u306E\u7B49\u5DEE\u90E8\u5206\u5217\u6570"
---

## 問題

符号付き整数列が与えられる。取り出す位置を区別し、各長さの等差部分列の個数を求める。

## API

`arithmetic_subsequence_counts<T>(values)`

入力は `span<const int64_t>`。部分列の添字は昇順で、連続である必要はない。公差のキーは符号と大きさを分けており、符号付き 64 ビットには収まらない差も比較できる。
戻り値の添字が長さで、長さ0は空列の1通り、長さ1・2ではすべての添字の選び方が等差部分列になる。公差 0 と負の公差も数える。
係数型 $T$ に加法と0・1が必要。中間値を含めてあふれない型または剰余型を使う。

[AtCoder ABC362 E: Count Arithmetic Subsequences](https://atcoder.jp/contests/abc362/tasks/abc362_e) は長さ 1 以上の出力を用いる例。

## 計算量

時間 $$O(n^3)$$、領域 $$O(n^2)$$

## 使用例

~~~cpp
#include "daily/dp/ArithmeticSubsequenceCounts.hpp"
#include <cassert>
#include <vector>
int main() {
    const std::vector<std::int64_t> a{1,2,3,2,3};
    const auto got=eez::daily::arithmetic_subsequence_counts<long long>(a);
    assert(got==std::vector<long long>({1,5,10,3,0,0}));
}
~~~
