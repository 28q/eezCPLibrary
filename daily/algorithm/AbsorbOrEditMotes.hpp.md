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
title: "\u5C0F\u3055\u3044\u7C92\u3092\u5438\u53CE\u3057\u3001\u5168\u7C92\u3092\u51E6\
  \u7406\u3059\u308B\u6700\u5C0F\u7DE8\u96C6\u56DE\u6570\u3092\u6C42\u3081\u308B"
---

初期の正の大きさが与えられる。それより厳密に小さい粒は無料で吸収して自分に加えられる。正の大きさの新粒追加と既存粒削除は 1 回 1 費用。 既存粒をすべて吸収または削除するための最少費用を求める。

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
