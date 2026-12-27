---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/multiset_expansion_13.cpp
    title: tests/multiset_expansion_13.cpp
  - icon: ':warning:'
    path: tests/multiset_expansion_13_samples.cpp
    title: tests/multiset_expansion_13_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/DestructiveColorBoxUnions.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/DestructiveColorBoxUnions.hpp
  bundledCode: "#line 2 \"daily/algorithm/DestructiveColorBoxUnions.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/DestructiveColorBoxUnions.hpp.html\n\
    #include <cstddef>\n#include <cstdint>\n#include <set>\n#include <span>\n#include\
    \ <stdexcept>\n#include <utility>\n#include <vector>\n\nnamespace eez::daily {\n\
    class DestructiveColorBoxes{\n    std::vector<std::set<std::int64_t>> sets_;std::vector<std::size_t>\
    \ mass_;\npublic:\n    explicit DestructiveColorBoxes(std::span<const std::int64_t>\
    \ colors):sets_(colors.size()),mass_(colors.size(),1){for(std::size_t i=0;i<colors.size();++i)sets_[i].insert(colors[i]);}\n\
    \    std::size_t distinct(std::size_t box) const{return sets_.at(box).size();}\n\
    \    std::size_t move_all(std::size_t from,std::size_t to){if(from>=sets_.size()||to>=sets_.size())throw\
    \ std::out_of_range(\"box\");\n        if(from!=to){if(mass_[from]>mass_[to]){sets_[from].swap(sets_[to]);std::swap(mass_[from],mass_[to]);}\n\
    \            sets_[to].insert(sets_[from].begin(),sets_[from].end());sets_[from].clear();mass_[to]+=mass_[from];mass_[from]=0;}return\
    \ distinct(to);}\n};\n} // namespace eez::daily\n"
  code: "#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/DestructiveColorBoxUnions.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/DestructiveColorBoxUnions.hpp.html\n\
    #include <cstddef>\n#include <cstdint>\n#include <set>\n#include <span>\n#include\
    \ <stdexcept>\n#include <utility>\n#include <vector>\n\nnamespace eez::daily {\n\
    class DestructiveColorBoxes{\n    std::vector<std::set<std::int64_t>> sets_;std::vector<std::size_t>\
    \ mass_;\npublic:\n    explicit DestructiveColorBoxes(std::span<const std::int64_t>\
    \ colors):sets_(colors.size()),mass_(colors.size(),1){for(std::size_t i=0;i<colors.size();++i)sets_[i].insert(colors[i]);}\n\
    \    std::size_t distinct(std::size_t box) const{return sets_.at(box).size();}\n\
    \    std::size_t move_all(std::size_t from,std::size_t to){if(from>=sets_.size()||to>=sets_.size())throw\
    \ std::out_of_range(\"box\");\n        if(from!=to){if(mass_[from]>mass_[to]){sets_[from].swap(sets_[to]);std::swap(mass_[from],mass_[to]);}\n\
    \            sets_[to].insert(sets_[from].begin(),sets_[from].end());sets_[from].clear();mass_[to]+=mass_[from];mass_[from]=0;}return\
    \ distinct(to);}\n};\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/DestructiveColorBoxUnions.hpp
  requiredBy:
  - tests/multiset_expansion_13.cpp
  - tests/multiset_expansion_13_samples.cpp
  timestamp: '2026-12-27 17:15:56+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/DestructiveColorBoxUnions.hpp
layout: document
title: "\u7BB1\u306E\u5168\u54C1\u3092\u5225\u7BB1\u306B\u79FB\u3057\u3066\u79FB\u52D5\
  \u5148\u306E\u8272\u6570\u3092\u7B54\u3048\u308B"
---

各箱には初め一個ずつ色付きの品がある。操作は箱 $a$ の全商品を箱 $b$ に移し、元の箱を空にする。 各移動直後の移動先の異なる色数を求める。

## API

`DestructiveColorBoxes(colors)`、`move_all(from,to)`、`distinct(box)`。添字0始まり。同じ箱への移動は何もせず現在の色数を返す。

~~~cpp
#include "daily/algorithm/DestructiveColorBoxUnions.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<std::int64_t> a{4,7,4}; DestructiveColorBoxes b(a); assert(b.move_all(0,1)==2 && b.move_all(1,2)==2 && b.distinct(1)==0);
}
~~~

## 正当性と計算量

色を平衡木で持ち、実物個数が小さい側の集合からもう一方へ挿入する。必要なら入れ物自体を交換して最終結果を移動先へ置く。移される側にいた品は所属する箱の実物個数が少なくとも倍になる。色が重複して消えた節点も含め、挿入は全体で $O(N\log N)$ 回以下。

初期品数 $N$、移動回数 $Q$ に対し全体で $O(N\log^2(N+2)+Q)$ 時間、$O(N)$ 空間。色数の照会は $O(1)$。
