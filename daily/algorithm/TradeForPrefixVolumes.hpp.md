---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/multiset_expansion_02.cpp
    title: tests/multiset_expansion_02.cpp
  - icon: ':warning:'
    path: tests/multiset_expansion_02_samples.cpp
    title: tests/multiset_expansion_02_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/TradeForPrefixVolumes.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/TradeForPrefixVolumes.hpp
  bundledCode: "#line 2 \"daily/algorithm/TradeForPrefixVolumes.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/TradeForPrefixVolumes.hpp.html\n\
    #include <cstddef>\n#include <cstdint>\n#include <limits>\n#include <span>\n#include\
    \ <stdexcept>\n#include <vector>\n\nnamespace eez::daily {\ninline std::uint32_t\
    \ longest_tradable_book_prefix(std::span<const std::uint32_t> volumes,std::uint32_t\
    \ rate=2){\n    if(!rate) throw std::invalid_argument(\"positive exchange rate\"\
    );\n    const auto n=volumes.size();if(n>=UINT32_MAX)throw std::length_error(\"\
    too many books\");\n    std::vector<bool> have(n+1);for(auto v:volumes)if(v<=n)have[v]=true;\n\
    \    std::uint32_t s=0,k=0;\n    for(std::uint32_t t=1;t<=n;++t){s+=have[t];if(t-s>(n-s)/rate)break;k=t;}\n\
    \    return k;\n}\n} // namespace eez::daily\n"
  code: "#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/TradeForPrefixVolumes.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/TradeForPrefixVolumes.hpp.html\n\
    #include <cstddef>\n#include <cstdint>\n#include <limits>\n#include <span>\n#include\
    \ <stdexcept>\n#include <vector>\n\nnamespace eez::daily {\ninline std::uint32_t\
    \ longest_tradable_book_prefix(std::span<const std::uint32_t> volumes,std::uint32_t\
    \ rate=2){\n    if(!rate) throw std::invalid_argument(\"positive exchange rate\"\
    );\n    const auto n=volumes.size();if(n>=UINT32_MAX)throw std::length_error(\"\
    too many books\");\n    std::vector<bool> have(n+1);for(auto v:volumes)if(v<=n)have[v]=true;\n\
    \    std::uint32_t s=0,k=0;\n    for(std::uint32_t t=1;t<=n;++t){s+=have[t];if(t-s>(n-s)/rate)break;k=t;}\n\
    \    return k;\n}\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/TradeForPrefixVolumes.hpp
  requiredBy:
  - tests/multiset_expansion_02_samples.cpp
  - tests/multiset_expansion_02.cpp
  timestamp: '2026-12-27 02:22:33+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/TradeForPrefixVolumes.hpp
layout: document
title: "\u4EFB\u610F\u306E R \u8981\u7D20\u3092\u4E00\u8981\u7D20\u306B\u4EA4\u63DB\
  \u3057\u3066\u6B63\u6574\u6570\u306E\u521D\u671F\u533A\u9593\u3092\u6700\u5927\u5316"
---

正整数の多重集合が与えられる。任意の $R$ 個を削除して任意の正整数を 1 個追加できる。 集合が $1,2,\ldots,K$ をすべて含むようにできる最大 $K$ を求める。

## API

`longest_tradable_book_prefix(volumes,rate=2)`。$R$ は正整数。巻 0 は通読に使えないが交換材料にはできる。巻番号は32ビット、冊数は32ビット未満。

~~~cpp
#include "daily/algorithm/TradeForPrefixVolumes.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<std::uint32_t> v{1,1,2,9,9};
    assert(longest_tradable_book_prefix(v)==3);
}
~~~

## 正当性と計算量

目標 $K$ について $1$ から $K$ の所持済み種類数が $s$ なら、残り $K-s$ 巻は交換で作る必要がある。元の $s$ 冊を確保し、他の $N-s$ 冊で買える数は $\lfloor(N-s)/R\rfloor$。この上限は実現可能で、達成可能な $K$ は接頭区間。各目標は前計算した存在表の累積で調べられる。

冊数 $N$ に対して時間・追加空間とも $O(N)$。
