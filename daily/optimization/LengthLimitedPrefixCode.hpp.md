---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/daily_poset_codes_and_cholesky.cpp
    title: tests/daily_poset_codes_and_cholesky.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/optimization/LengthLimitedPrefixCode.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/optimization/LengthLimitedPrefixCode.hpp
  bundledCode: "#line 2 \"daily/optimization/LengthLimitedPrefixCode.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/optimization/LengthLimitedPrefixCode.hpp.html\n\
    #include <algorithm>\n#include <bit>\n#include <cmath>\n#include <cstddef>\n#include\
    \ <iterator>\n#include <limits>\n#include <numeric>\n#include <optional>\n#include\
    \ <span>\n#include <stdexcept>\n#include <type_traits>\n#include <vector>\n\n\
    namespace eez::daily {\ntemplate<class T>\nstruct LengthLimitedPrefixCode { std::vector<std::size_t>\
    \ lengths;T weighted_length; };\n\n// Binary package-merge. Returns nullopt when\
    \ the maximum length is infeasible.\ntemplate<class T>\nstd::optional<LengthLimitedPrefixCode<T>>\
    \ length_limited_prefix_code(\n    std::span<const T> weights,std::size_t max_length)\
    \ {\n    using I=std::size_t;\n    const auto n=weights.size();\n    for(const\
    \ auto& w:weights) {\n        if(w<T{0}) throw std::invalid_argument(\"prefix\
    \ code weights must be nonnegative\");\n        if constexpr(std::is_floating_point_v<T>)\n\
    \            if(!std::isfinite(w)) throw std::invalid_argument(\"nonfinite prefix\
    \ code weight\");\n    }\n    LengthLimitedPrefixCode<T> out{std::vector<I>(n,0),T{0}};\n\
    \    if(n<=1) return out;\n    if(max_length<static_cast<I>(std::bit_width(n-1)))\
    \ return std::nullopt;\n    if(n>std::numeric_limits<I>::max()/2) throw std::length_error(\"\
    prefix code alphabet too large\");\n    const auto add=[](const T& a,const T&\
    \ b) {\n        if constexpr(std::is_integral_v<T>)\n            if(a>std::numeric_limits<T>::max()-b)\
    \ throw std::overflow_error(\"prefix code weight overflows\");\n        const\
    \ T x=a+b;\n        if constexpr(std::is_floating_point_v<T>)\n            if(!std::isfinite(x))\
    \ throw std::overflow_error(\"prefix code weight overflows\");\n        return\
    \ x;\n    };\n    struct Node { T weight;I left,right; };\n    std::vector<Node>\
    \ nodes;\n    for(const auto& w:weights) nodes.push_back({w,0,0});\n    std::vector<I>\
    \ leaves(n);\n    std::iota(leaves.begin(),leaves.end(),I{0});\n    const auto\
    \ less=[&](I a,I b) {\n        if(nodes[a].weight<nodes[b].weight) return true;\n\
    \        if(nodes[b].weight<nodes[a].weight) return false;\n        return a<b;\n\
    \    };\n    std::sort(leaves.begin(),leaves.end(),less);\n    auto list=leaves;\n\
    \    const auto depth=std::min(max_length,n-1);\n    for(I d=1;d<depth;++d) {\n\
    \        std::vector<I> packages;\n        packages.reserve(list.size()/2);\n\
    \        for(I i=0;i+1<list.size();i+=2) {\n            const auto a=list[i],b=list[i+1];\n\
    \            packages.push_back(nodes.size());\n            const auto w=add(nodes[a].weight,nodes[b].weight);\n\
    \            nodes.push_back({w,a,b});\n        }\n        list.clear();\n   \
    \     std::merge(leaves.begin(),leaves.end(),packages.begin(),packages.end(),\n\
    \                   std::back_inserter(list),less);\n    }\n    if(list.size()<2*n-2)\
    \ throw std::logic_error(\"incomplete prefix-code package list\");\n    list.resize(2*n-2);\n\
    \    while(!list.empty()) {\n        const auto x=list.back();list.pop_back();\n\
    \        if(x<n) {\n            ++out.lengths[x];\n            out.weighted_length=add(out.weighted_length,weights[x]);\n\
    \        } else {\n            list.push_back(nodes[x].left);list.push_back(nodes[x].right);\n\
    \        }\n    }\n    return out;\n}\n}  // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/optimization/LengthLimitedPrefixCode.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/optimization/LengthLimitedPrefixCode.hpp.html\n\
    #include <algorithm>\n#include <bit>\n#include <cmath>\n#include <cstddef>\n#include\
    \ <iterator>\n#include <limits>\n#include <numeric>\n#include <optional>\n#include\
    \ <span>\n#include <stdexcept>\n#include <type_traits>\n#include <vector>\n\n\
    namespace eez::daily {\ntemplate<class T>\nstruct LengthLimitedPrefixCode { std::vector<std::size_t>\
    \ lengths;T weighted_length; };\n\n// Binary package-merge. Returns nullopt when\
    \ the maximum length is infeasible.\ntemplate<class T>\nstd::optional<LengthLimitedPrefixCode<T>>\
    \ length_limited_prefix_code(\n    std::span<const T> weights,std::size_t max_length)\
    \ {\n    using I=std::size_t;\n    const auto n=weights.size();\n    for(const\
    \ auto& w:weights) {\n        if(w<T{0}) throw std::invalid_argument(\"prefix\
    \ code weights must be nonnegative\");\n        if constexpr(std::is_floating_point_v<T>)\n\
    \            if(!std::isfinite(w)) throw std::invalid_argument(\"nonfinite prefix\
    \ code weight\");\n    }\n    LengthLimitedPrefixCode<T> out{std::vector<I>(n,0),T{0}};\n\
    \    if(n<=1) return out;\n    if(max_length<static_cast<I>(std::bit_width(n-1)))\
    \ return std::nullopt;\n    if(n>std::numeric_limits<I>::max()/2) throw std::length_error(\"\
    prefix code alphabet too large\");\n    const auto add=[](const T& a,const T&\
    \ b) {\n        if constexpr(std::is_integral_v<T>)\n            if(a>std::numeric_limits<T>::max()-b)\
    \ throw std::overflow_error(\"prefix code weight overflows\");\n        const\
    \ T x=a+b;\n        if constexpr(std::is_floating_point_v<T>)\n            if(!std::isfinite(x))\
    \ throw std::overflow_error(\"prefix code weight overflows\");\n        return\
    \ x;\n    };\n    struct Node { T weight;I left,right; };\n    std::vector<Node>\
    \ nodes;\n    for(const auto& w:weights) nodes.push_back({w,0,0});\n    std::vector<I>\
    \ leaves(n);\n    std::iota(leaves.begin(),leaves.end(),I{0});\n    const auto\
    \ less=[&](I a,I b) {\n        if(nodes[a].weight<nodes[b].weight) return true;\n\
    \        if(nodes[b].weight<nodes[a].weight) return false;\n        return a<b;\n\
    \    };\n    std::sort(leaves.begin(),leaves.end(),less);\n    auto list=leaves;\n\
    \    const auto depth=std::min(max_length,n-1);\n    for(I d=1;d<depth;++d) {\n\
    \        std::vector<I> packages;\n        packages.reserve(list.size()/2);\n\
    \        for(I i=0;i+1<list.size();i+=2) {\n            const auto a=list[i],b=list[i+1];\n\
    \            packages.push_back(nodes.size());\n            const auto w=add(nodes[a].weight,nodes[b].weight);\n\
    \            nodes.push_back({w,a,b});\n        }\n        list.clear();\n   \
    \     std::merge(leaves.begin(),leaves.end(),packages.begin(),packages.end(),\n\
    \                   std::back_inserter(list),less);\n    }\n    if(list.size()<2*n-2)\
    \ throw std::logic_error(\"incomplete prefix-code package list\");\n    list.resize(2*n-2);\n\
    \    while(!list.empty()) {\n        const auto x=list.back();list.pop_back();\n\
    \        if(x<n) {\n            ++out.lengths[x];\n            out.weighted_length=add(out.weighted_length,weights[x]);\n\
    \        } else {\n            list.push_back(nodes[x].left);list.push_back(nodes[x].right);\n\
    \        }\n    }\n    return out;\n}\n}  // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/optimization/LengthLimitedPrefixCode.hpp
  requiredBy:
  - tests/daily_poset_codes_and_cholesky.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/optimization/LengthLimitedPrefixCode.hpp
layout: document
title: "\u9577\u3055\u5236\u9650\u4ED8\u304D\u6700\u9069\u4E8C\u9032\u63A5\u982D\u7B26\
  \u53F7"
---

## 問題

記号の重みと符号語の長さ上限が与えられる。上限を守る接頭符号のうち、重み付き符号長を最小にする長さを求める。

## API

`length_limited_prefix_code<T>(weights,max_length)`

入力は `span<const T>`。負の重み、および浮動小数点の非有限値は `std::invalid_argument`。
記号数 $N\ge2$ で $$\mathrm{max\_length}<\lceil\log_2 N\rceil$$ なら `nullopt`。
記号数0なら長さ配列は空、記号数1なら長さ0を返し、どちらも重み付き合計は0。
`lengths` は元の記号順の長さ、`weighted_length` は重み付き合計。符号語自体は生成しない。
組み合わせた中間の重みや最終費用が固定幅整数に収まらない場合は `std::overflow_error`。
浮動小数点で計算途中が非有限になる場合も同じ例外。最適性を厳密に扱う用途では丸めのない係数型を使う。
$$L=\min(\mathrm{max\_length},N-1)$$ とする（$N\ge2$）。

参考: [Larmore and Hirschberg, A Fast Algorithm for Optimal Length-Limited Huffman Codes](https://ics.uci.edu/~dhirschb/pubs/LenLimHuff.pdf)。

## 計算量

可行な $N\ge2$ では時間・領域ともに $O(NL)$。$L\ge\lceil\log_2 N\rceil$ なので、最初の整列時間もこの上界に含まれる。
長さ上限が不足するときは重み検査と結果配列の初期化だけで時間・領域 $O(N)$。$N\le1$ は定数。

## 使用例

~~~cpp
#include "daily/optimization/LengthLimitedPrefixCode.hpp"
#include <cassert>
#include <cmath>
#include <vector>
int main() {
    const std::vector<long long> w{1,1,1,100};
    const auto p=eez::daily::length_limited_prefix_code<long long>(w,2).value();
    assert(p.weighted_length==206 && p.lengths==std::vector<std::size_t>({2,2,2,2}));
}
~~~
