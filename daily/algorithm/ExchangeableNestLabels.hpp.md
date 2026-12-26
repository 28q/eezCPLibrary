---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/multiset_expansion_06.cpp
    title: tests/multiset_expansion_06.cpp
  - icon: ':warning:'
    path: tests/multiset_expansion_06_samples.cpp
    title: tests/multiset_expansion_06_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/ExchangeableNestLabels.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ExchangeableNestLabels.hpp
  bundledCode: "#line 2 \"daily/algorithm/ExchangeableNestLabels.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/ExchangeableNestLabels.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <numeric>\n#include <stdexcept>\n\
    #include <vector>\n\nnamespace eez::daily {\nclass ExchangeableNests{\n    std::vector<std::size_t>\
    \ group_of_bird_,group_of_label_,label_of_group_;\npublic:\n    explicit ExchangeableNests(std::size_t\
    \ n):group_of_bird_(n){std::iota(group_of_bird_.begin(),group_of_bird_.end(),std::size_t{0});group_of_label_=group_of_bird_;label_of_group_=group_of_bird_;}\n\
    \    std::size_t nest_of(std::size_t bird)const{return label_of_group_[group_of_bird_.at(bird)];}\n\
    \    void move(std::size_t bird,std::size_t nest){auto g=group_of_label_.at(nest);group_of_bird_.at(bird)=g;}\n\
    \    void swap_contents(std::size_t i,std::size_t j){auto& a=group_of_label_.at(i);auto&\
    \ b=group_of_label_.at(j);std::swap(a,b);label_of_group_[a]=i;label_of_group_[b]=j;}\n\
    };\n} // namespace eez::daily\n"
  code: "#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ExchangeableNestLabels.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/ExchangeableNestLabels.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <numeric>\n#include <stdexcept>\n\
    #include <vector>\n\nnamespace eez::daily {\nclass ExchangeableNests{\n    std::vector<std::size_t>\
    \ group_of_bird_,group_of_label_,label_of_group_;\npublic:\n    explicit ExchangeableNests(std::size_t\
    \ n):group_of_bird_(n){std::iota(group_of_bird_.begin(),group_of_bird_.end(),std::size_t{0});group_of_label_=group_of_bird_;label_of_group_=group_of_bird_;}\n\
    \    std::size_t nest_of(std::size_t bird)const{return label_of_group_[group_of_bird_.at(bird)];}\n\
    \    void move(std::size_t bird,std::size_t nest){auto g=group_of_label_.at(nest);group_of_bird_.at(bird)=g;}\n\
    \    void swap_contents(std::size_t i,std::size_t j){auto& a=group_of_label_.at(i);auto&\
    \ b=group_of_label_.at(j);std::swap(a,b);label_of_group_[a]=i;label_of_group_[b]=j;}\n\
    };\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/ExchangeableNestLabels.hpp
  requiredBy:
  - tests/multiset_expansion_06_samples.cpp
  - tests/multiset_expansion_06.cpp
  timestamp: '2026-12-27 02:49:47+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/ExchangeableNestLabels.hpp
layout: document
title: "\u5DE3\u306E\u4E2D\u8EAB\u3092\u4E38\u3054\u3068\u4EA4\u63DB\u3057\u306A\u304C\
  \u3089\u5404\u500B\u4F53\u306E\u5C45\u5834\u6240\u3092\u6C42\u3081\u308B"
---

初め、鳩 $i$ は巣 $i$ にいる。鳩一羽の移動と、二つの巣に属する全ての鳩の同時交換を繰り返す。 任意の鳩が今いる巣の番号を定数時間で返す。

## API

`ExchangeableNests(n)`。0始まりで `move(pigeon,nest)`、`swap_contents(a,b)`、`nest_of(pigeon)`。同じ巣同士の交換も可。不正番号は `out_of_range`。

~~~cpp
#include "daily/algorithm/ExchangeableNestLabels.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    ExchangeableNests x(3); x.move(0,1); x.swap_contents(1,2); assert(x.nest_of(0)==2 && x.nest_of(2)==1);
}
~~~

## 正当性と計算量

巣名と実際の集合に別のIDを与える。各鳩には属する集合IDだけを持たせ、巣名から集合IDとその逆の二つの置換を持つ。巣の入れ替えは名前対応の二か所を変えるだけで、所属する全ての鳩を走査する必要がない。

初期化時間・空間 $O(N)$、移動・交換・照会は各 $O(1)$。
