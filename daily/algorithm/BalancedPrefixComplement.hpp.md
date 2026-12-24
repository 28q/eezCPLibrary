---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transforms/range_02.cpp
    title: tests/sequence_transforms/range_02.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/BalancedPrefixComplement.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/BalancedPrefixComplement.hpp
  bundledCode: "#line 2 \"daily/algorithm/BalancedPrefixComplement.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/BalancedPrefixComplement.hpp.html\n\
    #include <cstddef>\n#include <optional>\n#include <span>\n#include <vector>\n\n\
    namespace eez::daily {\n// Complement a prefix only when it currently has equally\
    \ many zeroes and ones.\ninline std::optional<std::vector<std::size_t>> balanced_prefix_complement(\n\
    \        std::span<const int> p, std::span<const int> q) {\n    if(p.size()!=q.size())\
    \ return std::nullopt;\n    std::size_t ones=0;\n    for(std::size_t i=0;i<p.size();++i){\n\
    \        if ((p[i]!=0 && p[i]!=1)||(q[i]!=0 && q[i]!=1)) return std::nullopt;\n\
    \        ones+=p[i];\n    }\n    int parity=0;std::vector<std::size_t> lengths;\n\
    \    for(std::size_t i=p.size();i--;){\n        if((p[i]^parity)!=q[i]){\n   \
    \         if(ones!=i+1-ones)return std::nullopt;\n            lengths.push_back(i+1);parity^=1;\n\
    \        }\n        ones-=p[i];\n    }\n    return lengths;\n}\n}  // namespace\
    \ eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/BalancedPrefixComplement.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/BalancedPrefixComplement.hpp.html\n\
    #include <cstddef>\n#include <optional>\n#include <span>\n#include <vector>\n\n\
    namespace eez::daily {\n// Complement a prefix only when it currently has equally\
    \ many zeroes and ones.\ninline std::optional<std::vector<std::size_t>> balanced_prefix_complement(\n\
    \        std::span<const int> p, std::span<const int> q) {\n    if(p.size()!=q.size())\
    \ return std::nullopt;\n    std::size_t ones=0;\n    for(std::size_t i=0;i<p.size();++i){\n\
    \        if ((p[i]!=0 && p[i]!=1)||(q[i]!=0 && q[i]!=1)) return std::nullopt;\n\
    \        ones+=p[i];\n    }\n    int parity=0;std::vector<std::size_t> lengths;\n\
    \    for(std::size_t i=p.size();i--;){\n        if((p[i]^parity)!=q[i]){\n   \
    \         if(ones!=i+1-ones)return std::nullopt;\n            lengths.push_back(i+1);parity^=1;\n\
    \        }\n        ones-=p[i];\n    }\n    return lengths;\n}\n}  // namespace\
    \ eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/BalancedPrefixComplement.hpp
  requiredBy:
  - tests/sequence_transforms/range_02.cpp
  timestamp: '2026-12-25 01:54:28+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/BalancedPrefixComplement.hpp
layout: document
title: "0 \u3068 1 \u304C\u540C\u6570\u306E\u63A5\u982D\u8F9E\u3060\u3051\u53CD\u8EE2\
  \u3059\u308B"
---

現在の 0 と 1 が同数の接頭辞を補数反転し、目標の二値列を作る。 最小回数の接頭辞長の列。

## API

`eez::daily::balanced_prefix_complement(p,q)`

先頭から長さ t の全ビットを一手で反転する。長さ違い・非二値・到達不能は `std::nullopt`。

**計算量：** $O(N)$ 時間、出力を除き $O(1)$ 空間。

## 使用例

~~~cpp
#include "daily/algorithm/BalancedPrefixComplement.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<int> p{0,1,1,0}, q{1,0,1,0};
    auto a=balanced_prefix_complement(p,q);
    assert(a && a->size()==1 && a->front()==2);
}
~~~

## 成立する理由

釣り合う接頭辞を反転しても、各接頭辞が釣り合うかどうかは不変である。選んだものより短ければ差の符号が変わるだけで、長ければ変わらない。右端から、現在値と目標が違う場所でだけその長さの接頭辞を使う。この長さの操作の偶奇は境界ごとに強制され、二回分は消せるので最短。

**関連問題：** [CF 1504B: Flip the Bits](https://codeforces.com/problemset/problem/1504/B)
