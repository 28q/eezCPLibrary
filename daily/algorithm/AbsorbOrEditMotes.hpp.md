---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/multiset_expansion_04.cpp
    title: tests/multiset_expansion_04.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/AbsorbOrEditMotes.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/AbsorbOrEditMotes.hpp
  bundledCode: "#line 2 \"daily/algorithm/AbsorbOrEditMotes.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/AbsorbOrEditMotes.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <span>\n\
    #include <stdexcept>\n#include <vector>\n\nnamespace eez::daily {\ninline std::size_t\
    \ mote_edit_count(std::uint32_t initial,std::span<const std::uint32_t> motes){\n\
    \    if(!initial)throw std::invalid_argument(\"positive initial mote\");\n   \
    \ std::vector<std::uint32_t> a(motes.begin(),motes.end());for(auto x:a)if(!x)throw\
    \ std::invalid_argument(\"positive mote\");\n    if(initial==1 || a.empty())return\
    \ a.size();\n    std::sort(a.begin(),a.end());const std::uint64_t cap=std::uint64_t(a.back())+1;std::uint64_t\
    \ size=initial;\n    std::size_t added=0,best=a.size();\n    for(std::size_t i=0;i<a.size();++i){\n\
    \        // Saturating comparison: avoid overflow when the input container is\
    \ very large.\n        if(a.size()-i<best && added<best-(a.size()-i))best=added+(a.size()-i);\n\
    \        while(size<=a[i]){size=std::min(cap,2*size-1);++added;}\n        size=std::min(cap,size+a[i]);\n\
    \    }return std::min(best,added);\n}\n} // namespace eez::daily\n"
  code: "#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/AbsorbOrEditMotes.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/AbsorbOrEditMotes.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <span>\n\
    #include <stdexcept>\n#include <vector>\n\nnamespace eez::daily {\ninline std::size_t\
    \ mote_edit_count(std::uint32_t initial,std::span<const std::uint32_t> motes){\n\
    \    if(!initial)throw std::invalid_argument(\"positive initial mote\");\n   \
    \ std::vector<std::uint32_t> a(motes.begin(),motes.end());for(auto x:a)if(!x)throw\
    \ std::invalid_argument(\"positive mote\");\n    if(initial==1 || a.empty())return\
    \ a.size();\n    std::sort(a.begin(),a.end());const std::uint64_t cap=std::uint64_t(a.back())+1;std::uint64_t\
    \ size=initial;\n    std::size_t added=0,best=a.size();\n    for(std::size_t i=0;i<a.size();++i){\n\
    \        // Saturating comparison: avoid overflow when the input container is\
    \ very large.\n        if(a.size()-i<best && added<best-(a.size()-i))best=added+(a.size()-i);\n\
    \        while(size<=a[i]){size=std::min(cap,2*size-1);++added;}\n        size=std::min(cap,size+a[i]);\n\
    \    }return std::min(best,added);\n}\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/AbsorbOrEditMotes.hpp
  requiredBy:
  - tests/multiset_expansion_04.cpp
  timestamp: '2026-12-27 02:22:33+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/AbsorbOrEditMotes.hpp
layout: document
title: "\u73FE\u5728\u5024\u3088\u308A\u5C0F\u3055\u3044\u6B63\u6574\u6570\u306E\u52A0\
  \u7B97\u3068\u633F\u5165\u30FB\u524A\u9664\u306B\u3088\u308B\u5168\u8981\u7D20\u6D88\
  \u53BB"
---

初期値が正整数で与えられる。現在値未満の要素を無料で取り除き、その値を現在値に加えられる。正整数の追加と既存要素の削除の費用は各 1。 元の全要素を加算による除去または単純削除する最小費用を求める。

## API

`mote_edit_count(initial,motes)` は最少費用。大きさは正の32ビット。

~~~cpp
#include "daily/algorithm/AbsorbOrEditMotes.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<std::uint32_t> a{2,1,1,6}; assert(mote_edit_count(2,a)==1);
}
~~~

## 正当性と計算量

小さい順に吸収して不利にならない。追加して吸うなら、今吸える最大の $s-1$ が最善。ある大きさの粒を消し後でより大きい粒を吸う解では、削除をその後まで遅らせ、最初の粒も一緒に無料で吸える。従って全削除を残りの接尾辞にまとめてよい。各接尾辞を削除した場合と、最大追加を繰り返す場合を比較する。初期 1 はどんな粒も無料で吸えない。

時間 $O(N\log N+\log(V+2))$、空間 $O(N)$。$V$ は最大粒サイズ。追加のたびに $s-1$ が倍増する。
