---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/multiset_expansion_02.cpp
    title: tests/multiset_expansion_02.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/GiftExtremaAllocation.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/GiftExtremaAllocation.hpp
  bundledCode: "#line 2 \"daily/algorithm/GiftExtremaAllocation.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/GiftExtremaAllocation.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <numeric>\n\
    #include <span>\n#include <stdexcept>\n#include <vector>\n\nnamespace eez::daily\
    \ {\ninline std::vector<std::vector<std::size_t>> allocate_gift_extrema(std::span<const\
    \ std::uint32_t> values,std::span<const std::uint32_t> counts){\n    const auto\
    \ n=values.size(),k=counts.size();std::size_t total=0;\n    for(auto t:counts){if(!t||t>n-total)throw\
    \ std::invalid_argument(\"gift counts\");total+=t;}\n    if(total!=n)throw std::invalid_argument(\"\
    gift total\");\n    std::vector<std::size_t> ids(n),rec(k);\n    std::iota(ids.begin(),ids.end(),std::size_t{0});std::iota(rec.begin(),rec.end(),std::size_t{0});\n\
    \    std::sort(ids.begin(),ids.end(),[&](auto i,auto j){return values[i]<values[j];});\n\
    \    std::sort(rec.begin(),rec.end(),[&](auto i,auto j){return counts[i]<counts[j];});\n\
    \    std::vector<std::vector<std::size_t>> out(k);std::size_t right=n,low=0;\n\
    \    for(auto i:rec)out[i].push_back(ids[--right]);\n    for(std::size_t p=k;p-->0;){auto\
    \ i=rec[p];for(std::uint32_t j=1;j<counts[i];++j)out[i].push_back(ids[low++]);}\n\
    \    return out;\n}\n} // namespace eez::daily\n"
  code: "#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/GiftExtremaAllocation.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/GiftExtremaAllocation.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <numeric>\n\
    #include <span>\n#include <stdexcept>\n#include <vector>\n\nnamespace eez::daily\
    \ {\ninline std::vector<std::vector<std::size_t>> allocate_gift_extrema(std::span<const\
    \ std::uint32_t> values,std::span<const std::uint32_t> counts){\n    const auto\
    \ n=values.size(),k=counts.size();std::size_t total=0;\n    for(auto t:counts){if(!t||t>n-total)throw\
    \ std::invalid_argument(\"gift counts\");total+=t;}\n    if(total!=n)throw std::invalid_argument(\"\
    gift total\");\n    std::vector<std::size_t> ids(n),rec(k);\n    std::iota(ids.begin(),ids.end(),std::size_t{0});std::iota(rec.begin(),rec.end(),std::size_t{0});\n\
    \    std::sort(ids.begin(),ids.end(),[&](auto i,auto j){return values[i]<values[j];});\n\
    \    std::sort(rec.begin(),rec.end(),[&](auto i,auto j){return counts[i]<counts[j];});\n\
    \    std::vector<std::vector<std::size_t>> out(k);std::size_t right=n,low=0;\n\
    \    for(auto i:rec)out[i].push_back(ids[--right]);\n    for(std::size_t p=k;p-->0;){auto\
    \ i=rec[p];for(std::uint32_t j=1;j<counts[i];++j)out[i].push_back(ids[low++]);}\n\
    \    return out;\n}\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/GiftExtremaAllocation.hpp
  requiredBy:
  - tests/multiset_expansion_02.cpp
  timestamp: '2026-12-27 02:22:33+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/GiftExtremaAllocation.hpp
layout: document
title: "\u6307\u5B9A\u500B\u6570\u305A\u3064\u8D08\u308A\u7269\u3092\u914D\u3063\u3066\
  \u6700\u5C0F\u4FA1\u5024\u3068\u6700\u5927\u4FA1\u5024\u306E\u5408\u8A08\u3092\u6700\
  \u5927\u306B\u3059\u308B"
---

各人の受取個数が正整数で指定される。全品を使い切り、各人に最小価値と最大価値の和（1 品ならその 2 倍）を与える。 評価総和が最大の元添字による贈り分けを返す。

## API

`allocate_gift_extrema(values,counts)` は元の受取人順の品添字リスト。不正な個数・総数不一致は `invalid_argument`。非負32ビット値、同額の割当は任意。

~~~cpp
#include "daily/algorithm/GiftExtremaAllocation.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<std::uint32_t> v{1,2,7,9}, c{1,3};
    auto a=allocate_gift_extrema(v,c);
    assert(v[a[0][0]]==9 && a[1].size()==3);
}
~~~

## 正当性と計算量

最大値の枠には上位 $K$ 品を置いてよい。1 品だけの人は同じ値を 2 回加えるため、それらに最上位品を渡す。残り各人には最大品に加えて受取数から 1 を引いた個数の品が要る。余りを価値昇順に並べ、大人数の人から連続ブロックを取る。同じ開始点で長短のブロックを入れ替えると、長い方を先にしたとき次のブロックの最小値は下がらない。任意の割当も最小値順でブロックに詰め直せば各最小値を下げずに済む。

品数 $N$ として時間 $O(N\log N)$、追加空間 $O(N)$。
