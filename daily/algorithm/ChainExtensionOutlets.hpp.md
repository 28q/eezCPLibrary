---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/multiset_expansion_01.cpp
    title: tests/multiset_expansion_01.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/ChainExtensionOutlets.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ChainExtensionOutlets.hpp
  bundledCode: "#line 2 \"daily/algorithm/ChainExtensionOutlets.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/ChainExtensionOutlets.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <functional>\n\
    #include <optional>\n#include <span>\n#include <vector>\n\nnamespace eez::daily\
    \ {\ninline std::optional<std::size_t> minimum_extension_strips(std::span<const\
    \ std::uint32_t> sockets,std::uint32_t initial,std::uint64_t need){\n    if(need<=initial)\
    \ return 0;\n    if(!initial) return std::nullopt;\n    std::vector<std::uint32_t>\
    \ a(sockets.begin(),sockets.end());\n    std::sort(a.begin(),a.end(),std::greater<>{});\n\
    \    need-=initial;\n    for(std::size_t i=0;i<a.size()&&a[i]>1;++i){\n      \
    \  const auto gain=a[i]-1;\n        if(need<=gain) return i+1;\n        need-=gain;\n\
    \    }\n    return std::nullopt;\n}\n} // namespace eez::daily\n"
  code: "#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ChainExtensionOutlets.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/ChainExtensionOutlets.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <functional>\n\
    #include <optional>\n#include <span>\n#include <vector>\n\nnamespace eez::daily\
    \ {\ninline std::optional<std::size_t> minimum_extension_strips(std::span<const\
    \ std::uint32_t> sockets,std::uint32_t initial,std::uint64_t need){\n    if(need<=initial)\
    \ return 0;\n    if(!initial) return std::nullopt;\n    std::vector<std::uint32_t>\
    \ a(sockets.begin(),sockets.end());\n    std::sort(a.begin(),a.end(),std::greater<>{});\n\
    \    need-=initial;\n    for(std::size_t i=0;i<a.size()&&a[i]>1;++i){\n      \
    \  const auto gain=a[i]-1;\n        if(need<=gain) return i+1;\n        need-=gain;\n\
    \    }\n    return std::nullopt;\n}\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/ChainExtensionOutlets.hpp
  requiredBy:
  - tests/multiset_expansion_01.cpp
  timestamp: '2026-12-27 02:01:43+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/ChainExtensionOutlets.hpp
layout: document
title: "\u5404\u8981\u7D20\u3092\u4E00\u5EA6\u3060\u3051 a_i\u22121 \u306E\u5897\u5206\
  \u3068\u3057\u3066\u52A0\u3048\u308B\u6700\u5C0F\u56DE\u6570"
---

初期値が与えられ、未選択の正整数 $a_i$ を一つ選ぶ操作で現在値に $a_i-1$ を加える。 現在値を指定値以上にする最小操作回数を求める。

## API

`minimum_extension_strips(sockets,initial,need)` は最小個数か `nullopt`。すでに達成なら 0、初期口が 0 なら新たにはつなげない。口数は32ビット、目標は64ビット。

~~~cpp
#include "daily/algorithm/ChainExtensionOutlets.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<std::uint32_t> a{2,5,3};
    assert(minimum_extension_strips(a,1,7)==2);
}
~~~

## 正当性と計算量

口数 $x$ のタップによる純増は $x-1$。正の純増のみを大きい順に選ぶと、どの個数でも最大の空き口数を得る。最初に目標に達した個数が最少。

タップ数 $N$ に対して時間 $O(N\log N)$、追加空間 $O(N)$。
